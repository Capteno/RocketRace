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

import xml.etree.ElementTree as ET
import os
import logging
import platform
from typing import Union, List, Iterable

from . import schemaparser
from . import errors


logger = logging.getLogger("packman.projectwriter")


def _format(elem: ET.Element, level: int = 0):
    i = "\n" + level * "  "
    if len(elem):
        if not elem.text or not elem.text.strip():
            elem.text = i + "  "
        if not elem.tail or not elem.tail.strip():
            elem.tail = i
        for elem in elem:
            _format(elem, level + 1)
        if not elem.tail or not elem.tail.strip():
            elem.tail = i
    else:
        if level and (not elem.tail or not elem.tail.strip()):
            elem.tail = i


def _simplify_remote_names(remote_names: Iterable[str]) -> List[str]:
    simplified_remotes = []
    for name in remote_names:
        simplified_remotes.append(_simplify_remote_name(name))
    return simplified_remotes


def _simplify_remote_name(name: str) -> str:
    parts = name.split(":")
    if len(parts) > 1 and parts[0] == "project":
        return parts[1]
    else:
        logger.warning("Unqualified remote reference or not qualified with 'project'; unexpected.")
        return name


def _get_windows_long_path(path: str) -> str:
    import ctypes

    GetLongPathName = ctypes.windll.kernel32.GetLongPathNameW
    buffer = ctypes.create_unicode_buffer(GetLongPathName(path, 0, 0))
    GetLongPathName(path, buffer, len(buffer))
    return buffer.value


class ProjectWriter:
    """Serializes schemaparser.Project to XML format.

    Attributes:
        write_relative_paths (bool): Controls whether all paths are made relative to the output path.
    """

    def __init__(self, write_relative_paths: bool = True):
        self.write_relative_paths = write_relative_paths
        self._path = None

    def write_project_to_path(self, project: schemaparser.Project, path: str):
        self._path = os.path.dirname(os.path.realpath(path))
        if platform.system() == "Windows":
            # The user may have provided a shortened path, we want long paths
            self._path = _get_windows_long_path(self._path)
        attribs = {schemaparser.ProjectElement.TOOLSVERSION: project.file_version}
        if project.chronicle_path:
            attribs[schemaparser.ProjectElement.CHRONICLE_PATH] = self._resolve_path(
                project.chronicle_path
            )
        if project.remotes:
            attribs[schemaparser.ProjectElement.REMOTES] = " ".join(
                _simplify_remote_names(project.remotes)
            )
        project_elem = ET.Element(schemaparser.ProjectElement.TAG, attribs)
        if project.comment:
            project_elem.append(ET.Comment(project.comment))
        for remote in project.remotes_map.values():
            project_elem.append(self._create_remote_elem(remote))
        for dep in project.dependency_map.values():
            project_elem.append(self._create_dependency_elem(dep))
        _format(project_elem)
        tree = ET.ElementTree(project_elem)
        tree.write(path, encoding="utf8")

    def _create_remote_elem(self, remote: schemaparser.Remote) -> ET.Element:
        attribs = {
            schemaparser.RemoteElement.NAME: _simplify_remote_name(remote.name),
            schemaparser.RemoteElement.TYPE: remote.type,
        }
        if remote.package_location:
            attribs[schemaparser.RemoteElement.LOCATION] = remote.package_location
        if remote.retry_count != remote.RETRY_COUNT_DEFAULT:
            attribs[schemaparser.RemoteElement.RETRY_COUNT] = str(remote.retry_count)
        if remote.retry_delay != remote.RETRY_DELAY_DEFAULT:
            attribs[schemaparser.RemoteElement.RETRY_DELAY] = str(remote.retry_delay)
        if remote.timeout != remote.TIMEOUT_DEFAULT:
            attribs[schemaparser.RemoteElement.TIMEOUT] = str(remote.timeout)
        remote_elem = ET.Element(schemaparser.RemoteElement.TAG, attribs)
        cred_attribs = {}
        if remote.id:
            cred_attribs[schemaparser.CredentialsElement.ATTRIBUTE_ID] = remote.id
        if remote.key:
            cred_attribs[schemaparser.CredentialsElement.ATTRIBUTE_KEY] = remote.key
        if remote.error_url:
            cred_attribs[schemaparser.CredentialsElement.ATTRIBUTE_URL] = remote.error_url
        if cred_attribs:
            cred = ET.Element(schemaparser.CredentialsElement.TAG, cred_attribs)
            remote_elem.append(cred)
        return remote_elem

    def _create_dependency_elem(self, dep: schemaparser.Dependency) -> ET.Element:
        attribs = {schemaparser.DependencyElement.NAME: dep.name}
        if dep.link_path:
            attribs[schemaparser.DependencyElement.LINKPATH] = self._resolve_path(dep.link_path)
        if dep.copy_path:
            attribs[schemaparser.DependencyElement.COPYPATH] = self._resolve_path(dep.copy_path)
        if dep.tags:
            attribs[schemaparser.DependencyElement.TAGS] = " ".join(dep.tags)
        dep_elem = ET.Element(schemaparser.DependencyElement.TAG, attribs)
        for child in dep.children:
            dep_elem.append(self._create_dependency_child(child))
        return dep_elem

    def _create_dependency_child(
        self, child: Union[schemaparser.Package, schemaparser.Label, schemaparser.Source]
    ):
        attribs = None
        tag = None

        if isinstance(child, schemaparser.Package):
            tag = schemaparser.PackageElement.TAG
            attribs = {
                schemaparser.PackageElement.NAME: child.name,
                schemaparser.PackageElement.VERSION: child.version,
            }
        elif isinstance(child, schemaparser.Label):
            tag = schemaparser.LabelElement.TAG
            attribs = {schemaparser.LabelElement.NAME: child.name}
            if child.cache_expiration != schemaparser.Label.CACHE_EXPIRATION_DEFAULT:
                attribs[schemaparser.LabelElement.CACHEEXPIRATION] = str(child.cache_expiration)
        elif isinstance(child, schemaparser.Source):
            tag = schemaparser.SourceElement.TAG
            attribs = {schemaparser.SourceElement.PATH: self._resolve_path(child.path)}
        if tag is None:
            raise errors.PackmanError(f"Unhandled child of dependency, type {type(child)}")
        if hasattr(child, "remotes"):
            if child.remotes:
                attribs[schemaparser.PackageElement.REMOTES] = " ".join(
                    _simplify_remote_names(child.remotes)
                )
        if child.platforms:
            attribs[schemaparser.PackageElement.PLATFORMS] = " ".join(child.platforms)
        return ET.Element(tag, attribs)

    def _resolve_path(self, path: str) -> str:
        if self.write_relative_paths:
            rel_path = os.path.relpath(path, self._path)
            rel_path = rel_path.replace(os.path.sep, "/")
            return rel_path
        else:
            return path
