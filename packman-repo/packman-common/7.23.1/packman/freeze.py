# Copyright 2020 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

from typing import Optional, Iterable
import os

from . import main
from . import schemaparser
from . import projectwriter


def is_filtered_in(
    name,
    include_names: Optional[Iterable[str]] = None,
    exclude_names: Optional[Iterable[str]] = None,
):
    """Returns `True` if and only if `name` is in `include_names` (if provided) and not in `exclude_names` (if provided).
    """
    add = True
    if include_names:
        if name not in include_names:
            add = False
    if exclude_names:
        if name in exclude_names:
            add = False
    return add


def freeze_labels_in_dependencies(deps, remote_names, remote_configs, project_platforms=None):
    if not project_platforms:
        project_platforms = (None,)  # create sentinel for unifying logic
    for dep in deps.values():
        new_dep = None
        for platform in project_platforms:
            resolved_dep = dep.as_resolved(platform)
            if resolved_dep:
                child = resolved_dep.children[0]
                if isinstance(child, schemaparser.Label):
                    label_remote_names = []
                    if child.remotes:
                        label_remote_names.extend(child.remotes)
                    if remote_names:
                        label_remote_names.extend(remote_names)
                    name, version = main.process_label(
                        child.name,
                        cache_expiration=0,
                        remotes=remote_configs,
                        remote_names=label_remote_names,
                    )
                    package = schemaparser.Package(name, version)
                    package.remotes = child.remotes
                    child = package
                if platform:
                    child.platforms = (platform,)
                if new_dep:
                    new_dep.children.append(child)
                else:
                    resolved_dep.children = [child]
                    new_dep = resolved_dep
        if new_dep:
            deps[new_dep.name].children = new_dep.children


def freeze_project(
    project: schemaparser.Project,
    include_names: Optional[Iterable[str]] = None,
    exclude_names: Optional[Iterable[str]] = None,
    platforms: Optional[Iterable[str]] = None,
):
    """Resolves all labels in `project` to packages. If `platforms` is provided the project
    is frozen for the platforms listed and all other platforms discarded.
    """
    remote_names, remote_configs = main.get_remote_names_and_configs_with_parsed_project(
        None, project
    )
    if platforms:
        platform_set = set()
        platform_set.update(platforms)
        project.platforms_referenced = platform_set

    deps = project.dependency_map

    # filter out dependencies that will not be frozen:
    frozen_deps = {}
    merged_deps = {}
    for k, v in deps.items():
        if is_filtered_in(v.name, include_names, exclude_names):
            frozen_deps[k] = v
        else:
            merged_deps[k] = v

    # we need to check for any labels and if found process them.
    # we must use a sorted list of platforms so that they don't change between platforms and different
    # implementations of Python (set is not ordered):
    platforms_sorted = sorted(project.platforms_referenced)
    freeze_labels_in_dependencies(
        frozen_deps, remote_names, remote_configs, project_platforms=platforms_sorted
    )

    merged_deps.update(frozen_deps)
    project.dependency_map = merged_deps


def freeze_file(
    project_file_path: str,
    frozen_file_path: str,
    include_names: Optional[Iterable[str]] = None,
    exclude_names: Optional[Iterable[str]] = None,
    platforms: Optional[Iterable[str]] = None,
    write_relative_paths: Optional[bool] = True,
):
    """Resolves all labels in `project_file_path` to packages. If `platform` is provided the project
    is frozen for that one platform and all other platforms discarded. The frozen project file is written
    to `frozen_file_path`. Note that it's valid to specify the same path for  `project_file_path` and
    `frozen_file_path`.
    """
    project = main.parse_project_file(project_file_path, None)
    # TODO: Freeze will not work properly with dependency import, because it requires platform
    # resolution
    freeze_project(
        project, include_names=include_names, exclude_names=exclude_names, platforms=platforms
    )
    rel_path = os.path.relpath(project_file_path, os.path.dirname(frozen_file_path))
    rel_path = rel_path.replace(os.path.sep, "/")

    project.comment = f"Automatically generated by freezing '{rel_path}'"
    writer = projectwriter.ProjectWriter(write_relative_paths=write_relative_paths)
    writer.write_project_to_path(project, frozen_file_path)
