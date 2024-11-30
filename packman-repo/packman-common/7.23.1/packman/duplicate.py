# Copyright 2021 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

from packman import schemaparser
from packman import main
from packman import errors


def copy_on_remote(remote_config: schemaparser.Remote, from_filename: str, to_filename: str):
    tp = main.create_transport_supporting_upload(remote_config)
    if not hasattr(tp, "copy_file"):
        raise errors.PackmanError(f"Remote '{remote_config.name}' does not support copy operation!")
    if tp.get_download_id_for_file(to_filename):
        raise errors.PackmanErrorFileExists(
            f"Target filename '{to_filename}' already exists on remote '{remote_config.name}'!"
        )
    tp.copy_file(from_filename, to_filename)


def copy(remote_name: str, from_filename: str, to_filename: str):
    remote_names, remote_configs = main.get_remote_names_and_configs([remote_name], None)
    main.raise_if_remote_names_empty(remote_names)
    remote_config = main.get_remote_config_from_name(remote_names[0], remote_configs)
    copy_on_remote(remote_config, from_filename, to_filename)
