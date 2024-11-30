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

import os
import csv
from typing import Dict, Union
import logging

from packman import errors

logger = logging.getLogger("packman.stats")

ENVIRONMENT_VARIABLE_FOR_STATS_PATH = "PM_STATS_FILE"
ENVIRONMENT_VARIABLE_FOR_STATS_STAGE = "PM_STATS_STAGE"


def get_file_path():
    return os.getenv(ENVIRONMENT_VARIABLE_FOR_STATS_PATH)


def init_file():
    path = get_file_path()
    if path and not os.path.exists(path):
        directory, _ = os.path.split(path)
        if directory and not os.path.exists(directory):
            os.makedirs(directory, exist_ok=True)  # To handle race condition exist_ok is set
        with open(path, "a", encoding="utf8", newline="") as csv_file:
            w = csv.writer(csv_file)
            w.writerow(("stage", "event", "mib", "seconds"))


def write(name: str, bytes: int, seconds: float):
    path = get_file_path()
    if not path:
        return
    stage = os.getenv(ENVIRONMENT_VARIABLE_FOR_STATS_STAGE, "Stage")
    with open(path, "a", encoding="utf8", newline="") as csv_file:
        w = csv.writer(csv_file)
        w.writerow((stage, name, bytes / (1024 * 1024), seconds))


def read() -> Dict[str, Dict[str, Union[int, float]]]:
    """Returns a dict with accumulated statistics for all events that have been recorded.

    Each event is identified by the first word in the event name in the stats file. The
    stats file is located at the path specified in "PM_STATS_FILE". If no file is present
    the returned Dict will be empty. If the environment variable is not set or the file
    is not found where specified by the environment variable a PackmanError will be raised.
    """
    path = get_file_path()
    if not path:
        raise errors.PackmanError(
            f"No statistics file specified via '{ENVIRONMENT_VARIABLE_FOR_STATS_PATH}'"
        )
    if not os.path.exists(path):
        raise errors.PackmanError(f"File not found at the specified path for statistics '{path}'")
    info = {}
    all = {}
    info["Combined"] = all
    with open(path, "r", encoding="utf8") as csv_file:
        reader = csv.DictReader(csv_file)
        stage = None
        stage_total = None
        for row in reader:
            event = None
            for k, v in row.items():
                if k == "stage":
                    stage_name = v
                    try:
                        stage = info[stage_name]
                    except KeyError:
                        stage = {}
                        info[stage_name] = stage
                        stage_total = {}
                        stage["Total"] = stage_total
                elif k == "event":
                    event_name = v.split()[0].strip(":.-")
                    try:
                        event = stage[event_name]
                    except KeyError:
                        event = {}
                        stage[event_name] = event
                else:
                    try:
                        scalar = int(v)
                    except ValueError:
                        scalar = float(v)
                    try:
                        event[k] += scalar
                    except KeyError:
                        event[k] = scalar
                    try:
                        stage_total[k] += scalar
                    except KeyError:
                        stage_total[k] = scalar
    for stage_name, stage in info.items():
        for event_name, event_values in stage.items():
            event = None
            try:
                event = all[event_name]
            except KeyError:
                event = {}
                all[event_name] = event
            for k, v in event_values.items():
                try:
                    event[k] += v
                except KeyError:
                    event[k] = v
    return info
