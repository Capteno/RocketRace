# Copyright 2016-2023 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import socket
import os.path
import time
import string
import mimetypes
import random
import logging
import collections
import sys
import base64
import datetime
from urllib import parse as urlparse
from http import client as httplib
from xmlrpc import client as xmlrpclib
from urllib.request import urlopen, Request
from typing import Union, Dict, Optional, Any, Tuple

from .. import utils
from .. import version
from .. import config
from .. import warn
from .. import errors
from .. import progress

from .filetransport import FileTransport
from .httptransport import HttpTransport, get_pm_proxy
from .s3transport import S3Transport
from .. import errors
from .. import schemaparser
from . import basetransport
from . import downloader

from packman._vendor import requests

__author__ = "hfannar"
__all__ = ["GtlTransport", "GTL_API_DEFAULT"]

logger = logging.getLogger("packman.transport")
GTL_API_DEFAULT = "gtl-api.nvidia.com"
USER_AGENT = "packman/%s" % version.PRODUCT_VERSION

_BOUNDARY_CHARS = string.digits + string.ascii_letters


def create_transport(
    type_name,
    credentials=None,
    location=None,
    error_url=None,
    retry_count=2,
    retry_delay=20,
    timeout=120,
):
    """
    :param str type_name: Valid inputs are 'gtl', 's3', 'http', and 'https'.
    :param tuple credentials: A tuple containing transport credentials, can be two or three
        elements. The last element would be a session token, if included.
    :param str location: Some transport types require a location specifier, like bucket for S3.
    :return: Returns a new transport object, supporting download_file. Some transport types support
        upload_file and list as well, given proper credentials.
    """
    if type_name == "gtl":
        if credentials is None:
            credentials = (None, None)
        return GtlTransport(
            username=credentials[0],
            key=credentials[1],
            gtl_api=location,
            retry_count=retry_count,
            retry_delay=retry_delay,
            timeout=timeout,
        )
    elif type_name == "s3":
        if not location:
            raise errors.PackmanError("Bucket must be specified for S3 transport type")
        if len(credentials) > 2:
            token = credentials[2]
        else:
            token = None
        return S3Transport(
            access_key_pair=credentials,
            bucket_name=location,
            error_url=error_url,
            session_token=token,
        )
    elif type_name == "http":
        if not location:
            raise errors.PackmanError(
                "Package location URL must be specified for HTTP transport type"
            )
        return HttpTransport(
            location, retry_count=retry_count, retry_delay=retry_delay, timeout=timeout
        )
    elif type_name == "https":
        if not location:
            raise errors.PackmanError(
                "Package location URL must be specified for HTTPS transport type"
            )
        return HttpTransport(
            location,
            use_secure_http=True,
            retry_count=retry_count,
            retry_delay=retry_delay,
            timeout=timeout,
        )
    elif type_name == "file":
        if not location:
            raise errors.PackmanError(
                "Package location folder must be specified for file transport type"
            )
        return FileTransport(location)
    else:
        raise errors.PackmanError("Transport type %r not supported!" % type_name)


def create_transport_from_remote(remote: schemaparser.Remote, action: str = "download"):
    if not remote.transports_map:
        raise errors.PackmanError(
            "Only remotes with configured transports can be used with " "this function"
        )
    try:
        tp = remote.transports_map[action]
    except KeyError:
        raise errors.PackmanError(
            f"Remote '{remote.name}' doesn't have a transport configured for '{action}' action"
        )
    if tp.config_url:
        tp_from_url = schemaparser.create_transport_from_config_url(tp.config_url)
        tp_from_url.merge(tp)
        tp = tp_from_url
    return create_transport(
        tp.protocol,
        (tp.id, tp.key),
        tp.package_location,
        None,
        tp.retry_count,
        tp.retry_delay,
        tp.timeout,
    )


def encode_multipart(file_form, boundary=None):
    r"""Encode a file form as multipart/form-data. The file_form is a tuple of
    the field name and a dict that maps 'filename' to a full path to filename.
    The dict can optionally contain a 'mimetype' key (if not specified, tries
    to guess mime type or uses 'application/octet-stream').
    Returns a tuple of (headers, data_begin, data_end).

    >>> body, headers = encode_multipart(
    ...                                  ('FILE': {'filename': 'F.TXT'}),
    ...                                  boundary='BOUNDARY')
    >>> print('\n'.join(repr(l) for l in body.split('\r\n')))
    '--BOUNDARY'
    'Content-Disposition: form-data; name="FILE"; filename="F.TXT"'
    'Content-Type: text/plain'
    ''
    'CONTENT'
    '--BOUNDARY--'
    ''
    """

    def escape_quote(s):
        return s.replace('"', '\\"')

    if boundary is None:
        boundary = "".join(random.choice(_BOUNDARY_CHARS) for i in range(30))
    lines = []

    name, value = file_form
    filename = value["filename"]
    mimetype = mimetypes.guess_type(filename)[0] or "application/octet-stream"

    lines.extend(
        (
            "--{0}".format(boundary),
            'Content-Disposition: form-data; name="{0}"; filename="{1}"'.format(
                escape_quote(name), escape_quote(filename)
            ),
            "Content-Type: {0}".format(mimetype),
            "",
        )
    )

    data_end = "\r\n--{0}--\r\n".format(boundary).encode("utf-8")
    data_begin = "\r\n".join(lines).encode("utf-8")
    data_begin += "\r\n".encode("utf-8")

    headers = {
        "Content-Type": "multipart/form-data; boundary={0}".format(boundary),
        "Content-Length": str(len(data_begin) + os.path.getsize(filename) + len(data_end)),
    }

    return headers, data_begin, data_end


MIN_SIZE_FOR_MT_DOWNLOAD = 8 * 1024 * 1024


def get_xmlrpc_proxy(url: str) -> Optional[str]:
    # try packman-specific proxy config first
    proxy_url = get_pm_proxy(url)

    if proxy_url:
        return (
            None
        )  # disable PM specific proxy for GTL, this is a complicated issue and is failing on TeamCity

    # else try standard environment variables (same happens in HttpTransport)
    if url.startswith("https"):
        proxy_url = os.environ.get("https_proxy") or os.environ.get("HTTPS_PROXY")
    else:
        proxy_url = os.environ.get("http_proxy") or os.environ.get("HTTP_PROXY")
    return proxy_url


class XmlRpcProxiedTransport(xmlrpclib.SafeTransport):
    """
    HTTP/HTTPS proxy support for xmlrpc requests.
    """

    def __init__(self, proxy_url, url):
        xmlrpclib.SafeTransport.__init__(self)
        self.proxy = proxy_url
        self.proxy_url_scheme = proxy_url.split("://", 1)[0]
        self.url_scheme = url.split("://", 1)[0]

    def make_connection(self, host):
        host = self.proxy.split("://", 1)[-1]
        if self.proxy_url_scheme == "https":
            return xmlrpclib.SafeTransport.make_connection(self, host)
        else:
            return xmlrpclib.Transport.make_connection(self, host)

    def send_request(self, host, handler, request_body, debug):
        handler = "%s://%s%s" % (self.url_scheme, host, handler)
        return xmlrpclib.Transport.send_request(self, host, handler, request_body, debug)


class GtlTransport(basetransport.Transport):
    """
    A class to handle uploading and downloading of files to GTLFS.

    Note that any method, including instance construction can throw networking exceptions if problems arise during
    communication (no VPN connection, etc). It is the responsibility of the user to catch these exceptions, especially
    the socket.gaierror that indicates that the gtl_api is unreachable.
    """

    # The below is taken from http://gtl-idl:8080/doc/namespace_n_v_i_d_i_a_1_1_g_t_l_1_1_file.html
    FILE_TYPE_ZIP = 8
    FILE_TYPE_TEXT = 17
    FILE_TYPE_OTHER = 6

    def __init__(
        self, username=None, key=None, gtl_api=None, retry_count=2, retry_delay=20, timeout=120
    ):
        if gtl_api is None:
            gtl_api = GTL_API_DEFAULT
        self.token = None
        # TODO: remove old username/passwd path in next major release
        self.username = username
        if username:
            warn.handle_warning(
                "W004", "Using legacy user+pass auth for GTL, please use a token instead"
            )
            if key is None:
                raise errors.PackmanError(
                    "A key must be provided when username is specified for GTL (legacy auth)"
                )
            try:
                key_d = base64.b64decode(key).decode("utf8")
            except base64.binascii.Error as err:
                raise errors.PackmanError(f"Invalid key provided for GTL transport [{err}]")
            self.netloc = "https://%s:%s@%s/GTLAPI" % (username, key_d, gtl_api)
        else:
            # new code path
            self.netloc = f"https://{gtl_api}/GTLAPI"
            if key:
                self.token = key
            else:
                try:
                    self.token = os.environ[config.ENVIRONMENT_VARIABLE_FOR_GTL_TOKEN]
                except KeyError:
                    raise errors.PackmanError(
                        f"The environment variable '{config.ENVIRONMENT_VARIABLE_FOR_GTL_TOKEN}' "
                        "must be set to use NVGTL"
                    )
        self.debug = logger.isEnabledFor(logging.DEBUG)
        self.retry_count = retry_count
        self.retry_delay = retry_delay
        self.timeout = timeout
        thread_count = config.get_max_download_threads()
        if thread_count > 1:
            self.mt_downloader = downloader.ThreadedDownloader(thread_count, retry_count, timeout)
        else:
            self.mt_downloader = None

    def _call_with_retry(self, func, *args):
        tries_left = self.retry_count + 1
        while tries_left:
            try:
                return func(*args)
            except (xmlrpclib.Error, IOError) as exc:
                error_code = None
                try:
                    error_code = exc.errcode
                except AttributeError:
                    try:
                        error_code = exc.code
                    except AttributeError:
                        pass
                if error_code is None:
                    logger.warning(f"GTL is unreachable {utils.get_sanitized_message(exc)}")
                else:
                    if error_code == 401:  # unauthorized
                        raise errors.PackmanError("Provided credentials are not valid for GTL")
                    logger.warning(
                        f"GTL returned HTTP error '{error_code}' [{utils.get_sanitized_message(exc)}]"
                    )
            except errors.PackmanErrorProgressIncomplete as exc:
                logger.warning(f"GTL connection error: {utils.get_sanitized_message(exc)}")
            except Exception:
                raise
            tries_left -= 1
            if tries_left:
                retry_str = "retry" if tries_left == 1 else "retries"
                logger.warning(
                    f"Retrying after {self.retry_delay} seconds"
                    f" ({tries_left} {retry_str} left) ..."
                )
                time.sleep(self.retry_delay)
        raise errors.PackmanError(
            f"GTL API connection failure. Retries exhausted. Is VPN "
            f"disconnected or network down?"
        )

    def _get_xmlrpc_server_proxy(self, path):
        url = self.netloc + "/" + path
        # if there is an HTTP(S) proxy, then use it also for xmlrpc requests
        proxy_url = get_xmlrpc_proxy(url)
        if proxy_url:
            proxy_transport = XmlRpcProxiedTransport(proxy_url, url)
        else:
            proxy_transport = None  # use default transport
        if self.token:
            headers = [("Authorization", f"Bearer {self.token}")]
        else:
            headers = ()
        return xmlrpclib.ServerProxy(
            url, verbose=self.debug, transport=proxy_transport, headers=headers
        )

    def get_url_and_size_for_download_id(self, download_id) -> Tuple[str, int]:
        """
        Returns a URL for anonymous download of 'download_id' (valid for one hour)
        :param download_id: A unique ID returned by this transport (must be created by the user account associated with transport)
        :return: The URL for downloading the file associated with `download_id` and its size.
        """
        return self._call_with_retry(self._get_url_and_size_for_guid, download_id)

    def _get_url_and_size_for_guid(self, download_id):
        logger.info(f"Resolving GUID '{download_id}' to URL")
        # initialize user_id if needed
        with self._get_xmlrpc_server_proxy("File_cgi.pl") as server:
            link = server.GetFile(download_id)
        url = link["URL"]
        size = int(link["Size"])
        logger.info(
            f"Download ID '{download_id}' of size {size} bytes can be downloaded from {url}"
        )
        return url, size

    def get_download_id_for_file(self, filename: str) -> Optional[str]:
        """
        Returns a GUID if file with 'filename' is found on the remote server, otherwise None
        :param filename: The filename to search for (must be created by the user account associated with transport)
        :return: GUID string or None
        """
        return self._call_with_retry(self._get_file_guid, filename)

    def _get_file_guid(self, filename):
        logger.info("Searching on GTL for files with substring: '%s'", filename)
        logger.debug("Retrieving GUID for %s", filename)
        xml1 = """<Search type="file" top="1"><And><Equals><Field name="Title"/><Value>"""
        xml2 = """</Value></Equals><Equals><Field name="Description"/><Value>"""
        xml3 = """</Value></Equals></And></Search>"""
        command = xml1 + filename + xml2 + "Package for packman" + xml3

        with self._get_xmlrpc_server_proxy("File_cgi.pl") as server:
            guid_list = server.SearchFileIds(command)
        if guid_list:
            guid = guid_list[0]
            logger.info(f"File found, GUID is {guid}")
            return guid
        else:
            logger.debug(f"File '{filename}' not found")
            return None

    def convert_download_id_to_url(self, download_id: str) -> str:
        url, _ = self.get_url_and_size_for_download_id(download_id)
        return url

    def list_files_starting_with(
        self,
        filename: str,
        list_labels: Optional[bool] = False,
        case_sensitive_search: Optional[bool] = True,
    ) -> Union[None, Dict[str, Dict[str, Any]]]:
        """
        Returns a list of filenames that match the filename
        :param filename: The substring to search for (must be created by the user account associated with transport)
        :return: list of strings
        """
        return self._call_with_retry(
            self._list_files_starting_with, filename, list_labels, case_sensitive_search
        )

    def _list_files_starting_with(
        self,
        filename: str,
        list_labels: Optional[bool] = False,
        case_sensitive_search: Optional[bool] = True,
    ) -> Union[None, Dict[str, Dict[str, Any]]]:
        """
        Returns a list of filenames that match the filename
        :param filename: The substring to search for (must be created by the user account associated with transport)
        :return: list of strings
        """
        logger.info("Searching on GTL for files starting with: '%s'", filename)
        logger.debug("Retrieving GUID for %s", filename)
        limit = 500
        xml1 = f'<Search type="file" top="{limit}"><And><Like><Field name="Title"/><Value>'
        xml2 = """</Value></Like><Equals><Field name="Description"/><Value>"""
        xml3 = """</Value></Equals></And></Search>"""
        # Note: '%' is a wildcard in GTL search-speak
        command = xml1 + filename + "%" + xml2 + "Package for packman" + xml3

        with self._get_xmlrpc_server_proxy("File_cgi.pl") as server:
            guid_list = server.SearchFileIds(command)
            if not guid_list:
                logger.debug('File starting with "%s" not found on NVGTL!', filename)
                return None

            if len(guid_list) >= limit:
                message = (
                    f"Search returned the maximum allowed results of {limit}, "
                    f"there could be more"
                )
                warn.handle_warning("W002", message)

            file_map = {}
            filename_lower = filename.lower()
            for guid in guid_list:
                file_info = server.GetFile(guid)
                name = file_info["Title"]
                if filename:
                    if case_sensitive_search:
                        if not name.startswith(filename):
                            continue  # this was an case insensitive match (GTL search)
                    else:
                        # GTL's match is too loose so we need to make an extra check:
                        if not name.lower().startswith(filename_lower):
                            continue
                if name.endswith(".txt") and list_labels is False:
                    continue
                info = {}
                info["size"] = file_info["Size"]
                xml_datetime_string = file_info["DateCreated"].value
                dt = datetime.datetime.strptime(xml_datetime_string, "%Y-%m-%dT%H:%M:%Sz")
                # the times are all zulu time, which is UTC, so we need to inject that afterwards:
                dt = dt.replace(tzinfo=datetime.timezone.utc)
                info["modification_time"] = dt
                file_map[file_info["Title"]] = info

        return file_map

    def create_file(self, filename):
        return self._call_with_retry(self._create_file, filename)

    def _create_file(self, filename):
        logger.info("Creating upload URL and GUID for file '%s'", filename)
        if filename.endswith(".txt"):
            type = GtlTransport.FILE_TYPE_TEXT
        elif filename.endswith(".zip"):
            type = GtlTransport.FILE_TYPE_ZIP
        else:
            type = GtlTransport.FILE_TYPE_OTHER

        with self._get_xmlrpc_server_proxy("File_cgi.pl") as server:
            response = server.CreatePermanentFile(
                {
                    "Type": type,
                    "Title": filename,
                    "Description": "Package for packman",
                    "OriginalHost": socket.gethostname(),
                }
            )
        url = response["URL"]
        guid = response["Id"]
        logger.info('File "%s" can be uploaded to %s', filename, url)
        return url, guid

    def upload_to_url(self, source_file_path, target_url, block_size=8192):
        """
        :type source_file_path: str
        :type target_url: str
        :type block_size: int
        """
        self._call_with_retry(self._upload_to_url, source_file_path, target_url, block_size)

    def _upload_to_url(self, source_file_path, target_url, block_size):
        """
        :type source_file_path: str
        :type target_url: str
        :type block_size: int
        """
        logger.info(
            "Uploading '%s' in blocks of %d bytes to %s", source_file_path, block_size, target_url
        )
        res = urlparse.urlparse(target_url)
        conn = httplib.HTTPSConnection(res.netloc)
        conn.connect()
        conn.putrequest("POST", res.path + "?" + res.query)
        form = ("fname", {"filename": source_file_path})
        headers, data_begin, data_end = encode_multipart(form)
        if logger.isEnabledFor(logging.DEBUG):
            for k, v in list(headers.items()):
                logger.debug("%s : %s", k, v)
            logger.debug("Data begin section %s", data_begin)
            logger.debug("Data end section %s", data_end)
        conn.putheader("Connection", "close")
        for header, argument in list(headers.items()):
            conn.putheader(header, argument)
        conn.endheaders()
        conn.send(data_begin)
        file_size = os.path.getsize(source_file_path)
        msg_head = "Uploading to GTL: " + os.path.basename(source_file_path)
        with open(source_file_path, "rb") as source_file, progress.ProgressPercentage(
            msg_head, file_size
        ) as bar:
            while True:
                chunk = source_file.read(block_size)
                if not chunk:
                    break
                conn.send(chunk)
                bar(len(chunk))
            conn.send(data_end)
        response = conn.getresponse()
        if response.status != 200:
            raise Exception(
                "HTTP status %d (%s). Error occurred during upload of '%s'"
                % (response.status, response.msg, source_file_path)
            )

    def download_from_url(self, source_url, source_size, target_file, block_size=8192):
        """
        :type source_url: str
        :type source_size: int
        :type target_file: file
        :type block_size: int
        """
        self._call_with_retry(
            self._download_from_url, source_url, source_size, target_file, block_size
        )

    def _download_from_url(self, source_url, source_size, target_file, block_size):
        """
        :type source_url: str
        :type source_size: int
        :type target_file: file
        :type block_size: int
        """
        with urlopen(
            Request(source_url, headers={"User-Agent": USER_AGENT}), timeout=self.timeout
        ) as result:
            msg_head = "Downloading from " + source_url
            with progress.ProgressPercentage(msg_head, source_size) as bar:
                while True:
                    chunk = result.read(block_size)
                    if not chunk:
                        break
                    target_file.write(chunk)
                    bar(len(chunk))

    # Don't wrap high-level methods with retry
    def upload_file(self, source_path: str, target_name: str, make_public: bool = False) -> str:
        # GTL does not serve the public - it always requires authenticated access so we need to raise
        # if people try it:
        if make_public:
            raise errors.PackmanError(
                f"File '{source_path}` cannot be made public on GTL service - authenticated access "
                "is always required. Upload aborted."
            )
        url, guid = self.create_file(target_name)
        self.upload_to_url(source_path, url)
        return guid

    def download_file_for_id(self, download_id, target_path):
        url, size = self.get_url_and_size_for_download_id(download_id)
        if url:
            utils.raise_if_less_space(target_path, size)
            with open(target_path, "wb") as target_file:
                if size > MIN_SIZE_FOR_MT_DOWNLOAD and self.mt_downloader:
                    download_method = self.mt_downloader.download_file
                else:
                    download_method = self.download_from_url
                download_method(url, size, target_file)
        else:
            raise errors.PackmanError("File with GUID '%s' not found on GTL server!" % download_id)
