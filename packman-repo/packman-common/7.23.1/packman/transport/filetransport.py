# Copyright 2022 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.


import datetime
import logging
import os
import pathlib
import re
import shutil
from typing import Any, Callable, Dict, Optional, Union

from packman.transport import basetransport
from packman import errors
from packman import utils

__author__ = "pmolodowitch"
__all__ = ["FileTransport"]


logger = logging.getLogger("packman.transport.file")


class FileTransport(basetransport.Transport):
    """
    Transport that just provides a thin layer over local disk storage.

    Mostly intended for testing or temporary / personal package storage
    """

    ############################################################################
    # Helper methods
    ############################################################################

    def __init__(self, storage_folder: str):
        # storage_folder is in os-format (PosixPath / WindowsPath)
        self.storage_folder = pathlib.Path(storage_folder).resolve()

    def _get_storage_path(self, file_path: str) -> str:
        """Returns the local filesystem path for the given file, in the storage_folder
        """
        return str(self.storage_folder / os.path.basename(file_path))

    def _convert_storage_path_to_package(self, storage_path: str) -> str:
        return os.path.basename(storage_path)

    ############################################################################
    # Transport - Required methods
    ############################################################################
    def get_download_id_for_file(self, file_path: str) -> Optional[str]:
        """Returns the path in the storage_folder for the given file, if it exists, else None
        """
        storage_path = self._get_storage_path(file_path)
        if os.path.isfile(storage_path):
            return storage_path
        return None

    def convert_download_id_to_url(self, download_id: str) -> str:
        id_purepath = pathlib.PurePath(download_id)
        try:
            return id_purepath.as_uri()
        except ValueError:
            if type(id_purepath) == pathlib.PureWindowsPath:
                if "/" in download_id:
                    return pathlib.PurePosixPath(download_id).as_uri()
            elif type(id_purepath) == pathlib.PurePosixPath:
                if "\\" in download_id:
                    return pathlib.PureWindowsPath(download_id).as_uri()
            raise

    def download_file_for_id(self, id: str, target_file_path: str):
        size = os.path.getsize(id)
        utils.raise_if_less_space(target_file_path, size)
        shutil.copy2(id, target_file_path)

    ############################################################################
    # Transport - Optional methods
    ############################################################################

    def upload_file(self, source_path: str, target_name: str, make_public: bool = False) -> str:
        # This is on the local filesystem, so it's probably not accessible "publicly".  Plus we don't want to encourage
        # using this transport for anything we want to expose. Error if they try to make it public
        if make_public:
            raise errors.PackmanError("Files on local file system cannot be made public")
        storage_path = self._get_storage_path(target_name)
        storage_dir = os.path.dirname(storage_path)
        os.makedirs(storage_dir, exist_ok=True)
        shutil.copy2(source_path, storage_path)
        return storage_path

    def list_files_starting_with(
        self,
        filename: str,
        list_labels: Optional[bool] = False,
        case_sensitive_search: Optional[bool] = True,
    ) -> Optional[Dict[str, Dict[str, Any]]]:

        if not filename:

            def matches(found_filename):
                return True

        elif case_sensitive_search:

            def matches(found_filename):
                return found_filename.startswith(filename)

        else:
            filename_lower = filename.lower()

            def matches(found_filename):
                return found_filename.lower().startswith(filename_lower)

        if not self.storage_folder.is_dir():
            return {}

        results = {}

        for entry in os.scandir(str(self.storage_folder)):
            if entry.is_dir():
                continue
            if not matches(entry.name):
                continue
            if not list_labels and entry.name.lower().endswith(".txt"):
                continue
            entry_stat = entry.stat()
            mtime = datetime.datetime.fromtimestamp(entry_stat.st_mtime, tz=datetime.timezone.utc)
            package_name = self._convert_storage_path_to_package(entry.path)
            results[package_name] = {"size": entry_stat.st_size, "modification_time": mtime}
        return results
