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
import os


def get_license() -> str:
    """Returns license information for the software"""
    my_dir = os.path.dirname(os.path.abspath(__file__))
    licenses_dir = os.path.normpath(os.path.join(my_dir, "..", "licenses"))
    license_7z_path = os.path.join(licenses_dir, "7zip-license.txt")
    s = (
        f"This software is licensed under Apache License Version 2.0 - http://www.apache.org/licenses/LICENSE-2.0\n\n"
        f"It utilizes:\n"
        f"* Boto3 | Licensed under Apache License Version 2.0 - http://www.apache.org/licenses/LICENSE-2.0\n"
        f"* 7-zip | Used via subprocess and licensed under LGPL and BSD3 - {license_7z_path}\n"
        f"          Source code - https://github.com/NVIDIA-Omniverse/ext-7z"
    )
    return s
