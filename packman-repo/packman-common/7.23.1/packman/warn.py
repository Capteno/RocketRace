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

# This module should have been named warnings but that name is taken by Python
# Unfortunately that module is ill suited for what we need :(
import logging
from enum import Enum

from packman import errors


logger = logging.getLogger("packman")


class Action(Enum):
    DEFAULT = 1
    IGNORE = 2
    FAIL = 3


ACTION_NAMES = [str(x.name).lower() for x in Action]


def is_enabled(action: Action) -> bool:
    if action == Action.IGNORE:
        return False
    else:
        return True


def handle_warning_action(action: Action, message: str):
    if action == Action.DEFAULT:
        logger.warning(message)
    elif action == Action.FAIL:
        raise errors.PackmanError(message)


def handle_warning(warn_code: str, message: str):
    handle_warning_action(registry.get(warn_code), message + f" ({warn_code})")


class Registry:
    def __init__(self):
        self._reg = {}

    def set(self, warn_code: str, action: Action):
        self._reg[warn_code] = action

    def get(self, warn_code: str):
        try:
            return self._reg[warn_code]
        except KeyError:
            return Action.DEFAULT


registry = Registry()
