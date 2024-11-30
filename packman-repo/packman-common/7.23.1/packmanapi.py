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

# This file contains the interfaces that external Python scripts can use.
# Import this file and use the APIs exposed below. The easiest way to
# set up the right environment is to use the included python.sh/python.bat
# script in packman to launch python. Then the following will just work:
#
# >> import packmanapi
#
# Another approach is to run packman prior (for example with "packman init")
# to launching your python interpreter (using source ./packman on Linux/macOS)
# and then doing the following:
#
# >> import sys
# >> import os
# >> sys.path.insert(0, os.environ['PM_MODULE_DIR'])
# >> import packmanapi
#
# A third way, which allows you to control the version of packman used by your script, is to do
# the following:
#
# packman install packman-common 6.36.1
#
# NOTE: prefix with "source ./" if on Linux/macOS. The version of 6.36.1 is just used as an example.
# Then launch your Python 3.6+ interpreter of choice and do the following:
#
# >> import sys
# >> import os
# >> sys.path.insert(0, os.environ['PM_packman_common_PATH'])
# >> import packmanapi

# To get documentation on this module and methods import this file into a Python interpreter and run dir & help, like this:
#
# >> dir(packmanapi)
# >> help(packmanapi.pack)

from packman.api import *
