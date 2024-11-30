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

import os
import logging
import webbrowser
from typing import Dict, Any, Union, Optional, Mapping

from . import basetransport
from .. import utils
from ..errors import PackmanError, PackmanErrorFileNotFound
from .. import progress

__author__ = "hfannar"
__all__ = ["S3Transport", "AWS_REGION", "AWS_BUCKET"]


logger = logging.getLogger("packman.transport.s3")
AWS_REGION = "us-east-1"
AWS_BUCKET = "packman"


from packman._vendor import boto3
from packman._vendor import botocore


def call_with_error_handling(func, filename):
    try:
        resp = func()
    except botocore.exceptions.ClientError as exc:
        if exc.response["Error"]["Code"] == "NoSuchKey":
            raise PackmanErrorFileNotFound(f"File '{filename}' not found on remote!")
        else:
            raise
    return resp


class S3Transport(basetransport.Transport):
    """
    :param access_key_pair: The AWS access key ID and secret access key pair as an iterable of 2
    """

    def __init__(
        self,
        access_key_pair,
        bucket_name=AWS_BUCKET,
        region=AWS_REGION,
        error_url=None,
        session_token=None,
    ):
        self.error_url = error_url
        self.bucket_name = bucket_name
        res = boto3.resource(
            "s3",
            region_name=region,
            aws_access_key_id=access_key_pair[0],
            aws_secret_access_key=access_key_pair[1],
            aws_session_token=session_token,
        )
        self.bucket = res.Bucket(self.bucket_name)
        self.client = res.meta.client

    def upload_file(
        self, source_file_path: str, target_name: str, make_public: bool = False
    ) -> str:
        try:
            msg = "Uploading to S3: " + target_name
            with progress.ProgressPercentage(
                msg, os.path.getsize(source_file_path), is_lock_required=True
            ) as bar:
                self.bucket.upload_file(
                    source_file_path,
                    target_name,
                    Callback=bar,
                    ExtraArgs={"ChecksumAlgorithm": "SHA256"},
                )
        except botocore.exceptions.EndpointConnectionError:
            logger.error("S3 is unreachable! Is the network connection down?")
            raise PackmanError("Failed to upload file '%s'" % target_name)
        except boto3.exceptions.S3UploadFailedError as exc:
            if self.error_url:
                print("Redirecting to credentials error handling page:", self.error_url)
                webbrowser.open_new_tab(self.error_url)
            raise PackmanError(str(exc))
        except botocore.exceptions.NoCredentialsError:
            raise PackmanError(
                "Unable to locate credentials in configuration files or environment variables for S3."
            )

        if make_public:
            try:
                acl = self.bucket.Object(target_name).Acl()
                acl.put(ACL="public-read")
            except (botocore.exceptions.BotoCoreError, botocore.exceptions.ClientError) as exc:
                raise PackmanError(
                    "Failed to make uploaded file '%s' public (%s)" % (target_name, exc)
                )

        return "s3:%s:%s" % (self.bucket_name, target_name)

    def download_file(self, source_name, target_file_path):
        try:
            size = self.bucket.Object(source_name).content_length
            utils.raise_if_less_space(target_file_path, size)
            with progress.ProgressPercentage(
                "Downloading from S3: " + source_name, size, is_lock_required=True
            ) as bar:
                self.bucket.download_file(source_name, target_file_path, Callback=bar)
        except (botocore.exceptions.BotoCoreError, botocore.exceptions.ClientError) as exc:
            if isinstance(exc, botocore.exceptions.ClientError):
                logger.error("Unable to access file on S3!")
            elif isinstance(exc, botocore.exceptions.EndpointConnectionError):
                logger.error("S3 is unreachable! Is the network connection down?")
            raise PackmanError("Failed to download file %s" % source_name)

    def download_file_for_id(self, id: str, target_file_path: str):
        return self.download_file(id, target_file_path)

    def list_files_starting_with(
        self,
        filename_part: str,
        list_labels: Optional[bool] = False,
        case_sensitive_search: Optional[bool] = True,
    ) -> Union[None, Dict[str, Dict[str, Any]]]:
        # We must do this ourselves because search needs to be case insensitive (it is for GTL):
        file_map = dict()

        try:
            if filename_part:
                if case_sensitive_search:
                    items = self.bucket.objects.filter(Prefix=filename_part)
                    logger.info(f"Search started for '{filename_part}' on remote ...")
                    for item in items:
                        name = item.key
                        if not list_labels and name.endswith(".txt"):
                            continue
                        else:
                            file_map[name] = {
                                "size": item.size,
                                "modification_time": item.last_modified,
                            }
                else:
                    # Optimized case-insensitive search
                    # we create a merged list of all items that start with
                    # the first letter in upper and lower case, this massively reduces the keys to work with
                    # and speeds up the query by order of magnitude
                    filename_part_lower = filename_part.lower()

                    def add_item_if_match(item):
                        name = item.key
                        if name.endswith(".txt") and list_labels is False:
                            return
                        if name.lower().startswith(filename_part_lower):
                            info = dict()
                            info["size"] = item.size
                            info["modification_time"] = item.last_modified
                            file_map[name] = info

                    prefix = filename_part_lower[0].upper()
                    items = self.bucket.objects.filter(Prefix=prefix)
                    logger.info(f"Search started for '{prefix}  on remote ...")
                    for item in items:
                        add_item_if_match(item)
                    prefix = filename_part_lower[0]
                    logger.info(f"Search started for '{prefix}' on remote ...")
                    items = self.bucket.objects.filter(Prefix=prefix)
                    for item in items:
                        add_item_if_match(item)
            else:
                # no prefix specified so we list everything
                items = self.bucket.objects.all()
                logging.info("Listing all files on remote ...")
                for item in items:
                    name = item.key
                    if not list_labels and name.endswith(".txt"):
                        continue
                    else:
                        file_map[name] = {
                            "size": item.size,
                            "modification_time": item.last_modified,
                        }
        except botocore.exceptions.EndpointConnectionError:
            raise PackmanError("S3 is unreachable! Is the network connection down?")

        if not file_map:
            logger.debug('File starting with "%s" not found on S3!', filename_part)
            return None

        return file_map

    def get_download_id_for_file(self, filename: str) -> Optional[str]:
        """
        Returns 'filename' if file with 'filename' is found on the remote server, otherwise `None`
        :param filename: The filename to search for
        """
        logger.info('Searching on S3 for files with filename: "%s"', filename)
        try:
            _ = self.bucket.Object(filename).content_length
            logger.info("File is found")
            return filename
        except (botocore.exceptions.BotoCoreError, botocore.exceptions.ClientError) as exc:
            if isinstance(exc, botocore.exceptions.EndpointConnectionError):
                logger.error("S3 is unreachable! Is network connection down?")
                raise PackmanError(f"Failed to check for presence of file '{filename}'")
            return None

    def convert_download_id_to_url(self, download_id: str) -> str:
        return f"aws:s3:{self.bucket_name}:{download_id}"

    def copy_file(self, from_filename, to_filename):
        try:
            self.bucket.Object(to_filename).copy_from(
                CopySource=f"{self.bucket_name}/{from_filename}"
            )
        except botocore.exceptions.ClientError as exc:
            if exc.response["Error"]["Code"] == "NoSuchKey":
                raise PackmanError(f"The file '{from_filename}' was not found!")
            else:
                raise

    def get_tags_for_file(self, filename: str):
        logger.info(f"Getting tags for '{filename}'")
        resp = call_with_error_handling(
            lambda: self.client.get_object_tagging(Bucket=self.bucket_name, Key=filename), filename
        )
        list_dkv = resp["TagSet"]
        # the format for the tags to Boto3 is extremely verbose
        # using it as our API would not be nice, so we convert to a dict
        ret = {}
        for d in list_dkv:
            ret[d["Key"]] = d["Value"]
        return ret

    def tag_file(self, filename: str, tags: Mapping[str, str], remove_existing: bool):
        # the format for the tags to Boto3 is extremely verbose - but we must comply
        list_dkv = []
        tagging = {"TagSet": list_dkv}
        for k, v in tags.items():
            list_dkv.append({"Key": k, "Value": v})
        if not remove_existing:
            resp = call_with_error_handling(
                lambda: self.client.get_object_tagging(Bucket=self.bucket_name, Key=filename),
                filename,
            )
            existing_list_dkv = resp["TagSet"]
            if existing_list_dkv:
                # AWS supports lowercase only for tags, so we make sure everything is in that format
                keys_low = [k.lower() for k in tags.keys()]
                # due to the datastructures that boto is using this is not as efficient as it could be:
                for d in existing_list_dkv:
                    if d["Key"].lower() not in keys_low:
                        list_dkv.append(d)
        call_with_error_handling(
            lambda: self.client.put_object_tagging(
                Bucket=self.bucket_name, Key=filename, Tagging=tagging
            ),
            filename,
        )
