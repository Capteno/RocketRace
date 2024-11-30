# Copyright 2023 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# With Python 3.2 a lot of resource warnings have been introduced. Most of these are just noise
# and don't improve the code. We have addressed most but some are in libraries and they are not
# actual problems so we are disabling the warnings here.

from typing import Mapping

from . import schemaparser
from . import packager
from . import errors
from . import transport


def tag_file_on_remote(
    filename: str,
    remote_config: schemaparser.Remote,
    tags: Mapping[str, str] = {},
    remove_existing: bool = False,
):
    """
    Tags the file `filename` on remote configured in `remote_config` (using transport supporting
    tag action) with the tags specified in `tags`. If `remove_existing` is True all previously
    existing tags are removed - otherwise we keep tags that are not updated by `tags`. Note that
    passing an empty `tags` mapping with `remove_existing` set to True is valid and removes all
    tags from the file.
    """
    tp = transport.create_transport_from_remote(remote_config, action="tag")
    if not hasattr(tp, "tag_file"):
        raise errors.PackmanError(f"Remote '{remote_config.name}' does not support tag operation!")
    try:
        tp.tag_file(filename, tags, remove_existing)
    except errors.PackmanErrorFileNotFound:
        raise errors.PackmanErrorFileNotFound(
            f"File '{filename}' not found for tagging on remote '{remote_config.name}'"
        )


def tag_package_on_remote(
    base_name: str,
    version: str,
    remote_config: schemaparser.Remote,
    tags: Mapping[str, str] = {},
    remove_existing: bool = False,
):
    """
    Tags the package with name `base_name` at version `version` on remote configured in `remote_config`,
    (using transport supporting tag action) with the tags specified in `tags`. If `remove_existing` is True all
    previously existing tags are removed - otherwise we keep tags that are not updated by `tags` .
    """
    filename_7z = packager.get_package_7z_filename(base_name, version)
    try:
        tag_file_on_remote(filename_7z, remote_config, tags, remove_existing)
    except errors.PackmanErrorFileNotFound:
        pass
    else:
        return  # success
    # try zip since 7z didn't work
    filename_z = packager.get_package_zip_filename(base_name, version)
    try:
        tag_file_on_remote(filename_z, remote_config, tags, remove_existing)
    except errors.PackmanErrorFileNotFound:
        raise errors.PackmanErrorFileNotFound(
            f"Neither '{filename_7z}' nor '{filename_z}' found for tagging on "
            f"remote '{remote_config.name}'!"
        )
