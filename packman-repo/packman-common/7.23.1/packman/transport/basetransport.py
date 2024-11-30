# Copyright 2019 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

from abc import ABC, abstractmethod
from typing import Any, Dict, List, Optional, Tuple

from packman import packager
from packman import errors


class Transport(ABC):
    @abstractmethod
    def get_download_id_for_file(self, file_path: str) -> Optional[str]:
        """Returns the download ID for file at `file_path` for the remote associated with
        this Transport. For some remotes the `file_path` will be a filename while for others
        it can be a path (with forward slashes). The returned ID can be used to download 
        the file. For some types of remotes the ID
        will be GUID, some will use a full URL, but on others it will be a more
        traditional filename. If `file_path` is not found the function will return None.
        """
        raise NotImplementedError

    def get_download_info_for_package(
        self, package_name: str, package_version: str
    ) -> Tuple[Optional[str], Optional[str]]:
        """Returns the package filename (with extension) and the download ID. Will return
        None for both if the package is not found.
        """
        if not package_version:
            id = self.get_download_id_for_file(package_name)
            if id:
                return package_name, id
        package_filenames = (
            packager.get_package_7z_filename(package_name, package_version),
            # fall back to older zip container if 7z not found on remote server:
            packager.get_package_zip_filename(package_name, package_version),
        )
        for filename in package_filenames:
            id = self.get_download_id_for_file(filename)
            if id:
                return filename, id
        return None, None  # package doesn't exist on this server

    def get_download_id_for_package(self, package_name: str, package_version: str) -> Optional[str]:
        """Returns the download ID for package with name `package_name` and version 
        `package_version`. Returns None if the package isn't found.
        """
        _, id = self.get_download_info_for_package(package_name, package_version)
        return id

    @abstractmethod
    def convert_download_id_to_url(self, download_id: str) -> str:
        raise NotImplementedError

    def get_package_url(self, package_name, package_version) -> Optional[str]:
        id = self.get_download_id_for_package(package_name, package_version)
        if id:
            return self.convert_download_id_to_url(id)
        return None

    @abstractmethod
    def download_file_for_id(self, id: str, target_file_path: str):
        raise NotImplementedError

    def download_file(self, source_filename: str, target_file_path: str):
        key = self.get_download_id_for_file(source_filename)
        if not key:
            raise errors.PackmanErrorFileNotFound(f"File '{source_filename}' not found")
        self.download_file_for_id(key, target_file_path)

    ############################################################################
    # Optional methods
    ############################################################################

    # Implement if you want to support "upload"
    # def upload_file(self, source_path: str, target_name: str, make_public: bool = False) -> str:
    #     raise NotImplementedError

    # Implement if you want to support "list"
    # def list_files_starting_with(
    #     self,
    #     filename: str,
    #     list_labels: Optional[bool] = False,
    #     case_sensitive_search: Optional[bool] = True,
    # ) -> Optional[Dict[str, Dict[str, Any]]]:
    #     raise NotImplementedError
