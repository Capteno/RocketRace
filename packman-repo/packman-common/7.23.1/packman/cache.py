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


import sys
import os
import datetime
from enum import Enum
from typing import Dict, Tuple, Optional, Sequence

from . import packager
from . import utils
from . import schemaparser
from . import errors
import packman.config
from . import sentry


# TODO: Drop this function in the next major release (8)
def report() -> Dict[str, Tuple[str, str, Optional[float]]]:
    """
    Returns a dict where the key is the full path and the value is a tuple of (base_name, version, last_access)
        of packages installed in packman's cache. If last access time is not available the value for it will be 0.
    :return dict: A dict[key=file_path] = tuple(base_name, version, last_access)
    """
    repo_path = packman.config.get_repo_dir()
    packages_map = packager.get_packages_installed(repo_path)
    # for backwards compat we transform from new format to old format.
    ret = {}
    for path_to_package_folder, versions_and_time in packages_map.items():
        for version, time in versions_and_time:
            path_package_version = os.path.join(path_to_package_folder, version)
            _, base_name = os.path.split(path_to_package_folder)
            ret[path_package_version] = (base_name, version, time)
    return ret


@sentry.transaction
def report_cmd(**kwargs):
    packages_map = report()
    for key, value in packages_map.items():
        sys.stdout.write(key)
        last_accessed = value[2]
        if last_accessed == 0:
            sys.stdout.write(f" | corrupt")
        elif last_accessed is not None:
            duration = datetime.datetime.now().timestamp() - last_accessed
            duration_str = utils.get_pretty_duration(duration)
            sys.stdout.write(f" | accessed: {duration_str} ago")
        sys.stdout.write("\n")


def do_nothing(path):
    pass


class LimitType(Enum):
    COUNT = 1  # The limit is the number of versions of the same package
    AGE = 2  # The limit is the age of a package, measured in days since it was last accessed


def prune2(
    limit: float,
    limit_type: LimitType = LimitType.AGE,
    package_names: Optional[Sequence[str]] = None,
    dry_run: bool = False,
):
    """
    Removes packages that cross the `limit` specified. If the `limit_type` is set to `LimitType.COUNT` then the cache will have a maximum
    of `limit` instances of each package, choosing to prune first the oldest instances (longest time since they have been accessed). If
    the `limit_type` is set to `LimitType.AGE` the cache will not contain any packages that are older than `limit`, measured in days
    since they were last accessed (fractional numbers can be provided in `limit`). A list of package names can be provided in 
    `package_names` and this will restrict pruning to only the packages listed. If `dry_run` is set to True the function takes
    no action and only prints out what it would do.
    NOTE: This command requires exclusive access to the packman cache - no other packman commands should be
    running concurrently.
    """
    repo_path = packman.config.get_repo_dir()
    packages_map = packager.get_packages_installed(repo_path)
    packages_deleted = 0
    if dry_run:
        summary_msg = msg = "would be deleted"
        delete_func = do_nothing
    else:
        summary_msg = "deleted"
        msg = "deleting ..."
        delete_func = utils.remove_directory_item
    accessed_later_than_seconds = limit * 24 * 3600
    for key, versions_and_times in packages_map.items():
        if package_names:
            _, tail = os.path.split(key)
            if tail not in package_names:
                continue
        if limit_type == LimitType.AGE:
            for version, last_accessed in versions_and_times:
                version_path = os.path.join(key, version)
                duration = datetime.datetime.now().timestamp() - last_accessed
                # There is a precision issue that we handle by introducing a 1ms error margin:
                if duration + 0.001 > accessed_later_than_seconds:
                    utils.print_robust(f"{version_path} {msg}")
                    # kicking this off as a threaded job would probably speed things up when
                    # deleting lots of packages
                    delete_func(version_path)
                    packages_deleted += 1
        elif limit_type == LimitType.COUNT:
            count = len(versions_and_times)
            if count > limit:
                # sort based on LRU (access time is the second element of the tuple)
                versions_and_times.sort(key=lambda x: x[1])
                # remove from the end (the most dusty):
                for version, _ in versions_and_times:
                    version_path = os.path.join(key, version)
                    utils.print_robust(f"{version_path} {msg}")
                    # kicking this off as a threaded job would probably speed things up when
                    # deleting lots of packages
                    delete_func(version_path)
                    packages_deleted += 1
                    count -= 1
                    if count <= limit:
                        break
    utils.print_robust(f"A total of {packages_deleted} package(s) {summary_msg}.")


# TODO: Drop this function in the next major release (8)
def prune(accessed_later_than_days: float, dry_run: bool = False):
    """
    Removes all packages that have not been accessed within the window of `accessed_later_than_days` and now.
    If `dry_run` is set to True the command takes no action and only reports on the console what it would do.
    NOTE: This command requires exclusive access to the packman cache - no other packman commands should be
    running concurrently.
    """
    repo_path = packman.config.get_repo_dir()
    packages_map = packager.get_packages_installed(repo_path)
    accessed_later_than_seconds = accessed_later_than_days * 24 * 3600
    packages_deleted = 0
    if dry_run:
        summary_msg = msg = "would be deleted"
        delete_func = do_nothing
    else:
        summary_msg = "deleted"
        msg = "deleting ..."
        delete_func = utils.remove_directory_item
    for key, versions_and_times in packages_map.items():
        for version, last_accessed in versions_and_times:
            version_path = os.path.join(key, version)
            duration = datetime.datetime.now().timestamp() - last_accessed
            # There is a precision issue that we handle by introducing a 1ms error margin:
            if duration + 0.001 > accessed_later_than_seconds:
                utils.print_robust(f"{version_path} {msg}")
                # kicking this off as a threaded job would probably speed things up when deleting lots of packages
                delete_func(version_path)
                packages_deleted += 1
    utils.print_robust(f"A total of {packages_deleted} package(s) {summary_msg}.")


@sentry.transaction
def prune_cmd(
    limit: float,
    limit_type: str,
    project_path: str = None,
    platform: str = None,
    package_names: Optional[Sequence[str]] = None,
    dry_run: bool = False,
    **kwargs,
):
    limit_enum = LimitType[limit_type.upper()]
    if project_path:
        if not os.path.isfile(project_path):
            raise errors.PackmanError(f"Project file path '{project_path}' not found!")
        parser = schemaparser.ProjectParser()
        project = parser.parse_file(project_path)
        deps = project.get_dependencies(platform)
        if not package_names:
            package_names = []
        for d in deps.values():
            child = d.children[0]
            if isinstance(child, schemaparser.Package):
                package_names.append(child.name)
        if not package_names:
            raise errors.PackmanError(
                f"Project file '{project_path}' did not provide any " "package names for pruning!"
            )
    prune2(limit, limit_enum, package_names, dry_run)
