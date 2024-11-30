# Copyright 2019-2021 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# This file contains the interfaces that external Python scripts can use.
# Please see packmanapi.py file (one level above the packman package) for
# how to gain access to the API and use it.

from .main import pack

from .schemaparser import Remote, Label, Source

from .main import list_files

from .main import push
from .main import push_to_remote

from .main import publish
from .main import publish_to_remote

from .main import pull

from .resolve import resolve, resolve_dependency, resolve_dependency_on_remote

from .main import install

from .get import get_file

from .main import hash

from .main import link
from .main import unlink

from .main import VERBOSITY_LOW
from .main import VERBOSITY_NORMAL
from .main import VERBOSITY_HIGH
from .main import set_verbosity_level

from .encoding import CONSOLE_ENCODING

from .main import verify

from .project import create_project
from .project import add_dependency
from .project import remove_dependency
from .project import add_package

from .packager import create_package
from .packager import get_package_zip_filename
from .packager import create_package_from_file_list
from .utils import create_file_list_from_pattern

from .utils import remove_directory_item

from .utils import get_platform

from .archive7z import call_7z_command
from .archive7z import get_path_to_7z_command
from .archive7z import make_archive_from_folder as create_archive7z_from_folder
from .archive7z import extract_archive_to_folder as extract_archive7z_to_folder

from .archivezip import make_archive_from_folder as create_archivezip_from_folder
from .archivezip import extract_archive_to_folder as extract_archivezip_to_folder

from .archivetar import make_archive_from_folder as create_archivetar_from_folder
from .archivetar import extract_archive_to_folder as extract_archivetar_to_folder

from .stats import read as read_stats

from .duplicate import copy, copy_on_remote

from .cache import report, prune, prune2  # Prefer prune2 since prune is deprecated

from .checksum import generate_sha256_for_file

from .main import tag_file, tag_package
from .tag import tag_file_on_remote, tag_package_on_remote

# Get the version to allow people to check what version of packman they are using.
from .version import PRODUCT_VERSION

# Expose the exception types via the packmanapi so that users of the above functions can catch them and take appropriate
# action
from .errors import *

from .config import read_configuration as _read_configuration

_read_configuration()
