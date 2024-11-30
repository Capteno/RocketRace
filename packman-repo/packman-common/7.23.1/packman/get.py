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

import os
import urllib

from packman.transport import httptransport
from packman import errors
from packman import sentry


def get_file(url, target_path):
    """
    Downloads the file at `url` to local file `target_path`. Note that `url` path does not need to be percent encoded.
    """
    target_dir = os.path.dirname(os.path.abspath(target_path))
    if not os.path.exists(target_dir):
        raise errors.PackmanError(f"Specified target directory path '{target_dir}' not found!")

    components = urllib.parse.urlparse(url)
    if components.scheme == "https":
        is_secure = True
    elif components.scheme == "http":
        is_secure = False
    else:
        raise errors.PackmanError(f"Scheme must be 'http' or 'https', not '{components.scheme}'")
    path_encoded = urllib.parse.quote(components.path, safe="/%?=")
    # We don't want query separate from path
    if components.query:
        path_encoded += "?" + components.query

    http = httptransport.HttpTransport(components.netloc + path_encoded, is_secure)
    url_encoded = components.scheme + "://" + components.netloc + path_encoded
    http.download_file_for_id(url_encoded, target_path)


@sentry.transaction
def get_cmd(url, target_path, **kwargs):
    get_file(url, target_path)
