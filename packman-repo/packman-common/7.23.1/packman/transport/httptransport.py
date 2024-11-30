# Copyright 2019-2023 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import string
import logging
import urllib.parse
import time
import os
import json
import socket
import datetime
from typing import Optional, Tuple, Union, Any, Dict

from packman import utils
from packman import errors
from packman import transport
from packman import config
from packman import progress
from packman.transport import basetransport

from packman._vendor import urllib3
from packman._vendor import requests


logger = logging.getLogger("packman.transport.httptransport")
ENVIRONMENT_VARIABLE_FOR_PROXY = "PM_HTTP_PROXY"


def get_pm_proxy(url_pattern: str) -> Optional[str]:
    # urlparse doesn't work correctly if schema is missing, so we make sure there is one:
    if "://" not in url_pattern:
        url_pattern = "http://" + url_pattern
    components = urllib.parse.urlparse(url_pattern)
    # create env vars to look for, from most specific to least specific
    env_base = utils.create_valid_shell_variable_name(components.netloc)
    env_base = env_base.upper()
    env_prefix = ENVIRONMENT_VARIABLE_FOR_PROXY
    proxy_address = None
    while env_base:
        env = env_prefix + "_" + env_base
        proxy_address = os.getenv(env)
        if proxy_address:
            break
        ix = env_base.find("_")
        if ix != -1:
            env_base = env_base[ix + 1 :]
        else:
            env_base = None
    if not proxy_address:
        proxy_address = os.getenv(env_prefix)
    return proxy_address


class HttpTransport(basetransport.Transport):
    URL_ENCODE_EXCEPTIONS = "/%?="

    def __init__(
        self, netloc_and_path, use_secure_http=False, retry_count=2, retry_delay=20, timeout=90
    ):
        # Need protocol so parsing works correctly, doesn't matter what we put in there
        components = urllib.parse.urlparse("http://" + netloc_and_path)
        self.netloc = components.netloc
        self.path = components.path
        # We don't want query separate from path
        if components.query:
            self.path += "?" + components.query
        self.protocol = "https://" if use_secure_http else "http://"
        self.retry_count = retry_count
        self.retry_delay = retry_delay
        self.timeout = timeout
        self.path_template = string.Template(self.path)
        proxy = get_pm_proxy(netloc_and_path)
        if proxy:
            self.proxies = {"http": proxy}
            logger.info(f"Using HTTP proxy '{proxy}'")
        else:
            self.proxies = {}

    def _call_with_retry(self, func):
        retries_left = self.retry_count
        ret = None
        while True:
            success = True
            try:
                ret = func()
            except (
                IOError,
                requests.exceptions.ConnectionError,
                ConnectionError,
                urllib3.exceptions.ReadTimeoutError,
                socket.timeout,
                urllib3.exceptions.ProtocolError,
            ) as exc:
                logger.warning(utils.exc_to_str(exc))
                success = False
            else:
                try:
                    if ret.status_code == 500:
                        logger.warning(f"Server responded with error code: {ret.status_code}")
                        success = False
                except AttributeError:
                    pass  # ret may be None or not have status_code, which is fine
            if success:
                return ret
            if retries_left:
                retry_str = "retry" if retries_left == 1 else "retries"
                logger.warning(
                    f"Retrying after {self.retry_delay} seconds"
                    f" ({retries_left} {retry_str} left) ..."
                )
                time.sleep(self.retry_delay)
            else:
                raise errors.PackmanError(
                    f"Connection failure. Retries exhausted. Is service or network down?"
                )
            retries_left -= 1

    def _call_with_retry_and_proxy_toggle(self, func) -> Any:
        retries_left = self.retry_count
        ret = None
        while True:
            success = True
            try:
                ret = func(self)
            except (
                requests.exceptions.ReadTimeout,
                requests.exceptions.ConnectionError,
                ConnectionError,
                urllib3.exceptions.ReadTimeoutError,
                socket.timeout,
                urllib3.exceptions.ProtocolError,
                errors.PackmanErrorProgressIncomplete,
            ) as exc:
                logger.warning(utils.exc_to_str(exc))
                success = False
            else:
                try:
                    if ret.status_code == 500:
                        logger.warning(f"Server responded with error code: {ret.status_code}")
                        success = False
                except AttributeError:
                    pass  # ret may be None or not have status_code, which is fine
            if success:
                return ret
            # see if a proxy was involved before trying again:
            proxy = self._get_proxy()
            if proxy:
                # issue a warning and try again, bypassing the proxy:
                logger.warning(f"Attempting to bypass proxy at {proxy} ...")
            self.proxies = {}  # disable proxies for this transport
            if retries_left:
                retry_str = "retry" if retries_left == 1 else "retries"
                logger.warning(
                    f"Retrying after {self.retry_delay} seconds"
                    f" ({retries_left} {retry_str} left) ..."
                )
                time.sleep(self.retry_delay)
            else:
                raise errors.PackmanError(
                    "Connection failure. Retries exhausted. Is service down or unreachable?"
                )
            retries_left -= 1

    def get_download_id_for_file(self, path: str) -> Optional[str]:
        path_encoded = urllib.parse.quote(path, safe=self.URL_ENCODE_EXCEPTIONS)
        if not path_encoded.startswith("/"):  # some code paths will not have preceding slash
            path_encoded = "/" + path_encoded
        url = self.protocol + self.netloc + path_encoded
        logger.info(f"Searching for file at: '{url}'")
        r = self._call_with_retry(lambda: requests.head(url))
        if "Location" in r.headers:
            url = r.headers["Location"]
            r = self._call_with_retry(lambda: requests.head(url))
        if r.status_code in (requests.codes.ok, requests.codes.found):
            logger.info(f"File is found, ID is {url}")
            return url
        return None

    def get_download_info_for_package(
        self, package_name: str, package_version: str
    ) -> Tuple[Optional[str], Optional[str]]:
        # the substitute function will convert None object to "None" string, we don't want that
        if package_version is None:
            package_version = ""
        base_path = self.path_template.substitute(name=package_name, version=package_version)
        if base_path.endswith("@"):  # bring back this hack since we have customers relying on it
            base_path = base_path[:-1]
        path_candidates = []
        # Only search for 7z and zip (in that order) if neither is already specified:
        if not base_path.endswith(".7z") and not base_path.endswith(".zip"):
            path_candidates.append(base_path + ".7z")
            path_candidates.append(base_path + ".zip")
        path_candidates.append(base_path)
        for path in path_candidates:
            id = self.get_download_id_for_file(path)
            if id:
                return os.path.basename(path), id
        return None, None

    def convert_download_id_to_url(self, download_id: str) -> str:
        return download_id

    def _get_proxy(self):
        if self.proxies:
            protocol = self.protocol.split(":")[0]
            if protocol in self.proxies:
                return self.proxies[protocol]
        return None

    def is_cache_hit(self, res):
        proxy = self._get_proxy()
        if proxy:
            proxy_netloc = urllib.parse.urlparse(proxy).netloc
            if not proxy_netloc:
                proxy_netloc = proxy
            if ":" in proxy_netloc:
                proxy_netloc = proxy_netloc.split(":")[0]
            if "X-Cache-Lookup" in res.headers:
                return f"HIT from {proxy_netloc}" in res.headers["X-Cache-Lookup"]
        return False

    def download_file_for_id(self, id, target_file_path):
        url = id

        def my_head(self):
            return requests.head(
                url, timeout=self.timeout, allow_redirects=True, proxies=self.proxies
            )

        h = self._call_with_retry_and_proxy_toggle(my_head)
        if not h:
            raise errors.PackmanErrorFileNotFound(f"Unable to download file from {url}")
        try:
            size = int(h.headers["Content-length"])
            utils.raise_if_less_space(target_file_path, size)
        except KeyError:
            pass
        self.download_from_url(url, target_file_path)

    def download_from_url(self, source_url, target_file_path):
        def my_download(self):
            response = requests.get(
                source_url, stream=True, timeout=self.timeout, proxies=self.proxies
            )
            proxy_cached = self.is_cache_hit(response)
            if proxy_cached:
                proxy_message = " via proxy"
            else:
                proxy_message = ""
            msg_head = f"Downloading{proxy_message} from {source_url}"

            # We must take the size again from this response. This may be
            # a different file then what we started with, since multiple
            # versions may exists on different (caching) servers. See
            # issue #333.
            try:
                source_size = int(response.headers["Content-length"])
                utils.raise_if_less_space(target_file_path, source_size)
            except KeyError:
                source_size = None
                logger.info("Chunked encoding")

            if source_size:
                chunk_size = 256 * 1024
                bar = progress.ProgressPercentage(msg_head, source_size)
            else:
                chunk_size = None
                bar = utils.ProgressSpeed(msg_head)

            with open(target_file_path, "wb") as out_file:
                with bar:
                    for chunk in response.iter_content(chunk_size=chunk_size):
                        if chunk:
                            out_file.write(chunk)
                            bar(len(chunk))

        self._call_with_retry_and_proxy_toggle(my_download)

    def _get_file_map(self, filename_part: str, url: str, list_labels: bool) -> Dict:
        filename_enc = urllib.parse.quote(filename_part)
        url += f"/{filename_enc}"

        if list_labels:
            url += "?list_labels=true"

        logger.info(f"Search started for '{filename_part}' on remote ...")

        res = self._call_with_retry(lambda: requests.get(url, timeout=self.timeout))
        if res.ok:
            return json.loads(res.text)
        else:
            raise errors.PackmanError(
                f"Unable to reach '{url}' - " f"returned {res.status_code}, {res.reason}"
            )

    def list_files_starting_with(
        self,
        filename_part: str,
        list_labels: Optional[bool] = False,
        case_sensitive_search: Optional[bool] = True,
    ) -> Union[None, Dict[str, Dict[str, Any]]]:
        # We currently only support search on http(s) using a specific web API. This may evolve
        # in the future but we expect packman 8 to solve this much better.
        # Also, this web API cannot handle search without prefix so we must fail in that case
        if not filename_part:
            raise errors.PackmanError("A search term must be provided with http(s) remotes")
        file_map = {}
        url = self.protocol + self.netloc + self.path
        if case_sensitive_search:
            file_map = self._get_file_map(filename_part, url, list_labels)
        else:
            # Optimized case-insensitive search
            # we create a merged list of all items that start with
            # the first letter in upper and lower case, this massively reduces the keys to work with
            # and speeds up the query by order of magnitude
            filename_part_lower = filename_part.lower()
            first_char_upper = filename_part.upper()[0]
            first_char_lower = filename_part_lower[0]
            # search upper and lower and add them if the full name matches in lower case
            map_lower = self._get_file_map(first_char_lower, url, list_labels)
            file_map = {}
            for key, value in map_lower.items():
                if key.lower().startswith(filename_part_lower):
                    file_map[key] = value
            if first_char_upper != first_char_lower:
                map_upper = self._get_file_map(first_char_upper, url, list_labels)
                for key, value in map_upper.items():
                    if key.lower().startswith(filename_part_lower):
                        file_map[key] = value

        # convert to datetime objects
        for key, value in file_map.items():
            value["modification_time"] = datetime.datetime.fromisoformat(value["modification_time"])

        if not file_map:
            logger.debug("File starting with '%s' not found on remote!", filename_part)
            return None

        return file_map

    def get_tags_for_file(self, filename: str):
        logger.info(f"Getting tags for '{filename}'")
        filename_enc = urllib.parse.quote(filename)
        url = self.protocol + self.netloc + self.path + f"/{filename_enc}"

        res = self._call_with_retry(lambda: requests.get(url, timeout=self.timeout))
        if res.ok:
            list_dkv = json.loads(res.text)
        else:
            raise errors.PackmanError(
                f"Unable to reach '{url}' - " f"returned {res.status_code}, {res.reason}"
            )
        # Convert verbose format to dict
        ret = {}
        for d in list_dkv:
            ret[d["Key"]] = d["Value"]
        return ret

    def get_passphrase_for_file(self, filename: str):
        logger.info(f"Getting passphrase for '{filename}'")
        filename_enc = urllib.parse.quote(filename)
        url = self.protocol + self.netloc + self.path + f"/{filename_enc}"
        res = self._call_with_retry(lambda: requests.get(url, timeout=self.timeout))
        if res.ok:
            ret = json.loads(res.text)
        elif res.status_code == 404:
            raise errors.PackmanError(f"No passphrase found for file '{filename}' at '{url}")
        else:
            raise errors.PackmanError(
                f"Failure while getting '{url}' - " f"returned {res.status_code}, {res.reason}"
            )
        return ret["pass"]

    def set_passphrase_for_file(self, filename: str, passphrase: str):
        logger.info(f"Setting passphrase for '{filename}'")
        data = {"filename": filename, "pass": passphrase}
        url = self.protocol + self.netloc + self.path
        res = self._call_with_retry(lambda: requests.post(url, json=data, timeout=self.timeout))
        if not res.ok:
            raise errors.PackmanError(
                f"Failure while posting to '{url}' - " f"returned {res.status_code}, {res.reason}"
            )
