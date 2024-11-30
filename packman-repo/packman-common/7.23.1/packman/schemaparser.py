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

from __future__ import annotations  # so we can typehint inside our own class (silly)

import logging
import os
import re
import urllib
import copy
from enum import Enum
from typing import Set, Optional, Mapping

from packman.errors import PackmanError
from packman import xmlparser
from packman import version
from packman import utils
from packman import errors
from packman import warn

from packman._vendor import tomli as toml

logger = logging.getLogger("packman.schemaparser")


def _get_tools_version(product_version):
    ver = product_version
    # chop off any release candidate versioning
    pos = ver.find("-rc")
    if pos != -1:
        ver = ver[:pos]
    return ver


SUPPORTED_TOOLSVERSION = _get_tools_version(version.PRODUCT_VERSION)


def _resolve_keyword(pattern: str, platform: Optional[str]) -> str:
    platform_str = platform if platform else ""
    # We use a simplified substitution algorithm on purpose
    # We don't want to use string.template because it will cause
    # issues with $ signs in paths. The proper solution would be to
    # execute all replacements during parsing, not at this later stage.
    # That however is a much bigger change with ripple effects.
    # TODO: Change in packman 8
    resolved = pattern.replace("$platform", platform_str)
    resolved = resolved.replace("${platform}", platform_str)
    return resolved


class Transport:
    RETRY_COUNT_DEFAULT = 2
    RETRY_DELAY_DEFAULT = 20
    TIMEOUT_DEFAULT = 90

    def __init__(self):
        self.actions = []
        self.protocol = None
        self.package_location = None
        self.retry_count = self.RETRY_COUNT_DEFAULT
        self.retry_delay = self.RETRY_DELAY_DEFAULT
        self.timeout = self.TIMEOUT_DEFAULT
        self.id = None
        self.key = None
        self.token = None
        self.config_url = None

    def merge(self, other: "Transport"):
        logger.info(
            f"Merging in attributes from another <transport> element with actions '{other.actions}'"
        )
        for action in other.actions:
            if action not in self.actions:
                self.actions.append(action)
        if other.protocol:
            self.protocol = other.protocol
        if other.package_location:
            self.package_location = other.package_location
        if other.retry_count != self.RETRY_COUNT_DEFAULT:
            self.retry_count = other.retry_count
        if other.retry_delay != self.RETRY_DELAY_DEFAULT:
            self.retry_delay = other.retry_delay
        if other.timeout != self.TIMEOUT_DEFAULT:
            self.timeout = other.timeout
        if other.id:
            self.id = other.id
        if other.key:
            self.key = other.key
        if other.token:
            self.token = other.token
        if other.config_url:
            self.config_url = other.config_url


def create_transport_from_config_url(
    url: str, retry_count: int = 3, retry_delay: int = 20
) -> Transport:
    my_dir = os.path.dirname(__file__)
    cert_path = os.path.join(my_dir, "cacert.pem")
    try:
        response = utils.call_with_retry(
            f"download of '{url}'",
            lambda: urllib.request.urlopen(url, cafile=cert_path),
            retry_count=retry_count,
            retry_delay=retry_delay,
        )
    except IOError as exc:
        raise errors.PackmanError(f"Could not read '{url}' [{exc}]")
    else:
        toml_data = response.read()
        toml_doc = toml_data.decode("utf-8")
        try:
            return create_transport_from_config_string(toml_doc)
        except errors.PackmanError as exc:
            raise errors.PackmanError(str(exc) + f"{url}")


def create_transport_from_config_string(toml_doc: str) -> Transport:
    try:
        conf = toml.loads(toml_doc)
    except toml.TOMLDecodeError as exc:
        raise errors.PackmanError(f"TOML: {str(exc)}")
    tp = Transport()
    try:
        tp.protocol = conf["protocol"]
        tp.id = conf["id"]
        tp.key = conf["key"]
    except KeyError as exc:
        raise errors.PackmanError(f"Required key {exc} missing from TOML configuration.")
    try:
        tp.package_location = conf["package_location"]
    except KeyError:
        pass
    try:
        tp.retry_count = conf["retry_count"]
    except KeyError:
        pass
    try:
        tp.retry_delay = conf["retry_delay"]
    except KeyError:
        pass
    try:
        tp.timeout = conf["timeout"]
    except KeyError:
        pass
    return tp


def verify_attribute(name, value, values_supported, parse_helper):
    if value not in values_supported:
        if len(values_supported) > 1:
            parse_helper.raise_error(
                f"Attribute '{name}' needs to contain one of the following: {' '.join(values_supported)}"
            )
        else:
            parse_helper.raise_error(
                f"Attribute '{name}' needs to have the value: {' '.join(values_supported)}"
            )


class TransportElement(xmlparser.Element):
    TAG = "transport"
    ACTIONS = "actions"
    PROTOCOL = "protocol"
    LOCATION = "packageLocation"
    ID = "id"
    KEY = "key"
    RETRY_COUNT = "retryCount"
    RETRY_DELAY = "retryDelay"
    TIMEOUT = "timeout"
    URL = "configUrl"

    def _init(self):
        self.attributes_required = (self.ACTIONS,)
        self.attributes_optional = (
            self.PROTOCOL,
            self.LOCATION,
            self.ID,
            self.KEY,
            self.RETRY_COUNT,
            self.RETRY_DELAY,
            self.TIMEOUT,
            self.URL,
        )

    def start_handler(self, parse_helper, attribute_dict):
        tp = Transport()
        tp.actions = attribute_dict[self.ACTIONS].split()
        try:
            tp.config_url = attribute_dict[self.URL]
        except KeyError:
            pass
        try:
            tp.protocol = attribute_dict[self.PROTOCOL]
        except KeyError:
            pass
        try:
            tp.package_location = attribute_dict[self.LOCATION]
        except KeyError:
            pass
        else:
            if tp.package_location.startswith("http:") or tp.package_location.startswith("https:"):
                parse_helper.raise_error(
                    f"Attribute '{self.LOCATION}' includes protocol, '{tp.package_location}'"
                )

        try:
            tp.id = attribute_dict[self.ID]
        except KeyError:
            pass
        try:
            tp.key = attribute_dict[self.KEY]
        except KeyError:
            pass

        if self.RETRY_COUNT in attribute_dict:
            tp.retry_count = get_integer_value(
                attribute_dict, self.RETRY_COUNT, parse_helper.raise_error
            )
        if self.RETRY_DELAY in attribute_dict:
            tp.retry_delay = get_integer_value(
                attribute_dict, self.RETRY_DELAY, parse_helper.raise_error
            )
        if self.TIMEOUT in attribute_dict:
            tp.timeout = get_integer_value(attribute_dict, self.TIMEOUT, parse_helper.raise_error)

        if not tp.config_url:
            if not tp.protocol:
                parse_helper.raise_error(
                    f"Attribute '{self.PROTOCOL}' must be specified for '{self.TAG}' element (directly or indirectly via '{self.URL}'"
                )
            if not tp.package_location and not tp.protocol == "gtl":
                parse_helper.raise_error(
                    f"Attribute '{self.LOCATION}' is unspecified but required for protocol '{tp.protocol}'"
                )
        if tp.protocol:
            protocols = ("gtl", "s3", "http", "https", "file")
            verify_attribute(self.PROTOCOL, tp.protocol, protocols, parse_helper)
        actions = ("download", "get-pass", "get-tag", "list", "tag", "set-pass", "upload")
        for action in tp.actions:
            verify_attribute(self.ACTIONS, action, actions, parse_helper)

        parse_helper.current_remote.add_transport(tp)


class Remote:
    RETRY_COUNT_DEFAULT = 2
    RETRY_DELAY_DEFAULT = 20
    TIMEOUT_DEFAULT = 90

    def __init__(self, name: str, type: str = None):
        self.name = name
        self.type = type
        self.package_location = None
        self.retry_count = self.RETRY_COUNT_DEFAULT
        self.retry_delay = self.RETRY_DELAY_DEFAULT
        self.timeout = self.TIMEOUT_DEFAULT
        self.id = None
        self.key = None
        self.error_url = None
        self.transports_map = {}

    def merge(self, other):
        logger.info(f"Merging in attributes from another <remote> element named '{other.name}'")
        self.type = other.type
        if other.package_location:
            self.package_location = other.package_location
        if other.id:
            self.id = other.id
        if other.key:
            self.key = other.key
        if other.error_url:
            self.error_url = other.error_url

    def add_transport(self, tp: Transport):
        for action in tp.actions:
            self.transports_map[action] = tp


class Project:
    def __init__(self):
        self.dependency_map = {}
        self.remotes = ()
        self.remotes_map = {}
        self.remotes_referenced = set()
        self.platforms_referenced = set()
        self.file_version = None
        self.comment = None
        self.chronicle_path = None
        self.custom_checksum_action = None

    def __str__(self):
        msg = "Project\nDependency map:\n"
        for k, v in list(self.dependency_map.items()):
            dep_msg = str(v)
            msg += dep_msg
        return msg

    def merge(self, other):
        for name, other_dep in other.dependency_map.items():
            curr_name = name
            other_name = other_dep.name
            curr_dep = self.dependency_map.get(curr_name)
            if curr_dep:
                curr_dep.merge(other_dep)
                if curr_name != other_name:  # handle renaming of dependency via import with 'as'
                    self.dependency_map[other_name] = curr_dep
                    del self.dependency_map[curr_name]
            else:
                self.dependency_map[
                    other_name
                ] = other_dep  # this will also rename if 'as' was used

        for name, remote in other.remotes_map.items():
            try:
                self.remotes_map[name].merge(remote)
            except KeyError:
                self.remotes_map[name] = remote

    def add_dependency(self, dependency):
        """
        :param Dependency dependency: Dependency to add
        :rtype: None
        """
        dep_name = dependency.name
        if dep_name in self.dependency_map:
            base_dep = self.dependency_map[dep_name]
            logger.info(f"Merging in new attributes for Dependency '{dep_name}'")
            base_dep.merge(dependency)
        else:
            self.dependency_map[dep_name] = dependency
        for child in dependency.children:
            if hasattr(child, "remotes"):
                if child.remotes:
                    self.remotes_referenced.update(child.remotes)
            if hasattr(child, "platforms"):
                if child.platforms:
                    self.platforms_referenced.update(child.platforms)

    def add_remote(self, remote):
        """
        :type remote: Remote
        :rtype: None
        """
        self.remotes_map[remote.name] = remote

    def get_remote_configs(self):
        return self.remotes_map

    def get_remote_names(self):
        return self.remotes

    def get_dependencies(self, platform_name=None, include_tags=None, exclude_tags=None):
        """
        :param str platform_name: Name of platform
        :param list of str include_tags: List of tag strings
        :param list of str exclude_tags: List of tag strings
        :rtype: dict of Dependency objects
        """
        if not platform_name and self.platforms_referenced:
            raise PackmanError(
                f"Please specify one of the platforms defined for this project [{', '.join(self.platforms_referenced)}]"
            )
        deps = {}
        for dep in self.dependency_map.values():
            candidate = dep.as_resolved(platform_name, include_tags, exclude_tags)
            if candidate:
                deps[candidate.name] = candidate
        return deps

    def get_platforms(self) -> Set[str]:
        return self.platforms_referenced


class ChecksumAction(Enum):
    CONTINUE = 1


class ProjectElement(xmlparser.Element):
    TAG = "project"
    TOOLSVERSION = "toolsVersion"
    REMOTES = "remotes"
    CHRONICLE_PATH = "chroniclePath"
    CONTINUE_ON_CHECKSUM_FAILURE = "continueOnChecksumFailure"

    def _init(self):
        self.attributes_required = (self.TOOLSVERSION,)
        self.attributes_optional = (
            self.REMOTES,
            self.CHRONICLE_PATH,
            self.CONTINUE_ON_CHECKSUM_FAILURE,
        )

    def start_handler(self, parse_helper, attributes):
        if hasattr(parse_helper, self.TAG):
            parse_helper.raise_error(
                "New '%s' element cannot be defined when one has already been defined!", self.TAG
            )
        root_element = Project()
        parse_helper.project = root_element
        parse_helper.root_element = root_element
        file_version = attributes[self.TOOLSVERSION]
        supported_version = SUPPORTED_TOOLSVERSION
        if self.is_file_version_newer(file_version, supported_version):
            logger.warning(
                f"!!! This parser supports {supported_version} but file requests {file_version}. "
                "Parsing may produce unexpected results !!!"
            )
        root_element.file_version = file_version
        if self.REMOTES in attributes:
            qualified_remotes = []
            remote_names = attributes[self.REMOTES].split()
            for name in remote_names:
                qualified_remotes.append(parse_helper.namespace + ":" + name)
            root_element.remotes = qualified_remotes
        try:
            path = attributes[self.CHRONICLE_PATH]
        except KeyError:
            pass
        else:
            path = parse_helper.resolve_path(path)
            root_element.chronicle_path = path
        try:
            value = attributes[self.CONTINUE_ON_CHECKSUM_FAILURE]
        except KeyError:
            pass
        else:
            continue_on_failure = True if value.lower() == "true" else False
            if continue_on_failure:
                root_element.custom_checksum_action = ChecksumAction.CONTINUE

    def end_handler(self, parse_helper):
        # verify that remotes referred to actually are defined in the file:
        root = parse_helper.root_element
        for name in root.remotes_referenced:
            if name not in root.remotes_map:
                head, tail = name.split(":")
                parse_helper.raise_error(
                    "Remote named '%s' is listed in attribute '%s' but not defined!",
                    tail,
                    self.REMOTES,
                )

    @classmethod
    def is_file_version_newer(cls, project_file_version, supported_version):
        version_numbers = project_file_version.split(".")
        major = version_numbers[0]
        minor = version_numbers[1]
        supported_version_numbers = supported_version.split(".")
        s_major = supported_version_numbers[0]
        s_minor = supported_version_numbers[1]
        project_is_newer = False
        if int(major) > int(s_major):
            project_is_newer = True
        if int(minor) > int(s_minor) and int(major) == int(s_major):
            project_is_newer = True
        return project_is_newer


class PlatformElement(xmlparser.Element):
    TAG = "platform"
    NAME = "name"
    INHERIT = "inherit"

    def _init(self):
        self.attributes_optional = (self.NAME, self.INHERIT)

    def start_handler(self, parse_helper, attributes):
        # remove this to support generic platform
        try:
            platform_name = attributes[self.NAME]
        except KeyError:
            parse_helper.raise_error("%s element must specify name attribute!", self.TAG)

        if parse_helper.project.has_platform(platform_name):
            parse_helper.raise_error("Platform %s already defined!", platform_name)
        platform = Platform(platform_name)
        if self.INHERIT in attributes:
            platform.inherit = attributes[self.INHERIT]
        parse_helper.current_platform = platform

    def end_handler(self, parse_helper):
        parse_helper.project.add_platform(parse_helper.current_platform)
        parse_helper.current_platform = None


class Package:
    def __init__(self, name, version):
        self.name = name
        self.version = version
        self.checksum = None
        self.custom_checksum_action = None
        self.platforms = None
        self.remotes = None

    def __str__(self):
        msg = "Package '%s' @ '%s' (" % (self.name, self.version)
        if self.checksum:
            msg += f"checksum='{self.checksum}' "
        if self.platforms:
            msg += "platforms='%s' " % " ".join(self.platforms)
        if self.remotes:
            msg += "remotes='%s' " % " ".join(self.remotes)
        msg += ")\n"
        return msg

    def as_resolved(self, platform):
        name_resolved = _resolve_keyword(self.name, platform)
        version_resolved = _resolve_keyword(self.version, platform)
        p = Package(name_resolved, version_resolved)
        p.checksum = self.checksum
        p.custom_checksum_action = self.custom_checksum_action
        p.remotes = self.remotes
        return p


class Label:
    CACHE_EXPIRATION_DEFAULT = 300

    def __init__(self, name):
        self.name = name
        self.cache_expiration = self.CACHE_EXPIRATION_DEFAULT
        self.platforms = None
        self.remotes = None
        self.version = None
        self.label = (
            name
        )  # storing this here because its the true label name and we might rename name later.

    def __str__(self):
        msg = "Label %s (" % self.name
        if self.platforms:
            msg += "platforms='%s' " % " ".join(self.platforms)
        if self.remotes:
            msg += "remotes='%s' " % " ".join(self.remotes)
        msg += ")\n"
        return msg

    def as_resolved(self, platform):
        name_resolved = _resolve_keyword(self.name, platform)
        label = Label(name_resolved)
        label.cache_expiration = self.cache_expiration
        label.remotes = self.remotes
        return label


class PackageElement(xmlparser.Element):
    TAG = "package"
    NAME = "name"
    VERSION = "version"
    PLATFORMS = "platforms"
    REMOTES = "remotes"
    CHECKSUM = "checksum"
    CONTINUE_ON_CHECKSUM_FAILURE = ProjectElement.CONTINUE_ON_CHECKSUM_FAILURE

    def _init(self):
        self.attributes_required = (self.NAME, self.VERSION)
        self.attributes_optional = (
            self.REMOTES,
            self.PLATFORMS,
            self.CHECKSUM,
            self.CONTINUE_ON_CHECKSUM_FAILURE,
        )

    def start_handler(self, parse_helper, attributes):
        package = Package(attributes[self.NAME], attributes[self.VERSION])
        try:
            package.platforms = attributes[self.PLATFORMS].split()
        except KeyError:
            pass
        try:
            remote_names = attributes[self.REMOTES].split()
        except KeyError:
            package.remotes = parse_helper.project.remotes
        else:
            qualified_remotes = []
            for name in remote_names:
                qualified_remotes.append(parse_helper.namespace + ":" + name)
            package.remotes = qualified_remotes
        try:
            package.checksum = attributes[self.CHECKSUM]
        except KeyError:
            pass
        project = parse_helper.root_element
        # By default we inherit the project settings:
        package.custom_checksum_action = project.custom_checksum_action
        try:
            value = attributes[self.CONTINUE_ON_CHECKSUM_FAILURE]
        except KeyError:
            pass
        else:
            # Local setting will always override project, regardless of what it is
            package.custom_checksum_action = (
                ChecksumAction.CONTINUE if value.lower() == "true" else None
            )
        try:
            parse_helper.current_dependency.add_child(package)
        except PackmanError as exc:
            parse_helper.raise_error(str(exc))


class LabelElement(xmlparser.Element):
    TAG = "label"
    NAME = "name"
    PLATFORMS = "platforms"
    REMOTES = "remotes"
    CACHEEXPIRATION = "cacheExpiration"

    def __init__(self):
        self.attributes_required = [
            self.NAME
        ]  # because there is a forloop on this we cant pass in a string.
        self.attributes_optional = (self.REMOTES, self.PLATFORMS, self.CACHEEXPIRATION)

    def start_handler(self, parse_helper, attributes):
        label = Label(attributes[self.NAME])
        try:
            label.platforms = attributes[self.PLATFORMS].split()
        except KeyError:
            pass
        try:
            remote_names = attributes[self.REMOTES].split()
        except KeyError:
            label.remotes = parse_helper.project.remotes
        else:
            qualified_remotes = []
            for name in remote_names:
                qualified_remotes.append(parse_helper.namespace + ":" + name)
            label.remotes = qualified_remotes
        if self.CACHEEXPIRATION in attributes:
            if attributes[self.CACHEEXPIRATION].isdigit():
                label.cache_expiration = int(attributes[self.CACHEEXPIRATION])
        try:
            parse_helper.current_dependency.add_child(label)
        except PackmanError as exc:
            parse_helper.raise_error(str(exc))


class Source:
    def __init__(self, path):
        self.path = path
        self.platforms = None

    def __str__(self):
        msg = "Source path '%s' (" % self.path
        if self.platforms:
            msg += "platforms='%s'" % " ".join(self.platforms)
        msg += ")\n"
        return msg

    def as_resolved(self, platform):
        path_resolved = _resolve_keyword(self.path, platform)
        return Source(path_resolved)


class SourceElement(xmlparser.Element):
    TAG = "source"
    PATH = "path"
    PLATFORMS = "platforms"

    def _init(self):
        self.attributes_required = (self.PATH,)
        self.attributes_optional = (self.PLATFORMS,)

    def start_handler(self, parse_helper, attributes):
        path = attributes[self.PATH]
        # resolve to absolute path if relative:
        path = parse_helper.resolve_path(path)
        source = Source(path)
        try:
            source.platforms = attributes[self.PLATFORMS].split()
        except KeyError:
            pass
        try:
            parse_helper.current_dependency.add_child(source)
        except PackmanError as exc:
            parse_helper.raise_error(str(exc))


def create_re_pattern_from_platform_wildcard(wildcard):
    i, n = 0, len(wildcard)
    res = ""
    while i < n:
        c = wildcard[i]
        i += 1
        if c == "*":
            res += ".*"
        elif c == "?":
            res += "."
        else:
            res = res + re.escape(c)
    return "(?ms)" + res + r"\Z"


class Dependency:
    def __init__(self, name):
        self.name = name
        self.link_path = None
        self.copy_path = None
        self.tags = None
        self.children = []

    def merge(self, other):
        logger.info(f"Merging attributes from dependency '{other.name} into '{self.name}'")
        self.name = other.name  # via filter this name can change (if 'as' attribute is used)
        if other.link_path:
            self.link_path = other.link_path
        if other.copy_path:
            self.copy_path = other.copy_path
        if other.tags is not None:  # We want to allow override with empty tag list
            self.tags = other.tags
        if other.children:
            self.children = other.children

    def add_child(self, child):
        if child.platforms:
            for kid in self.children:
                if kid.platforms:
                    for p in child.platforms:
                        if p in kid.platforms:
                            raise errors.PackmanError(
                                f"Platform '{p}' has already been associated with an "
                                "earlier defined package/source/label element for dependency '{self.name}'"
                            )
        self.children.append(child)

    def __str__(self):
        msg = "Dependency '%s' (" % self.name
        if self.link_path:
            msg += "linkPath='%s'" % self.link_path
        if self.copy_path:
            msg += "copyPath='%s'" % self.copy_path
        if self.tags:
            msg += "tags='%s'" % " ".join(self.tags)
        msg += ")\n"
        for child in self.children:
            msg += str(child)
        return msg

    def as_resolved(self, platform=None, include_tags=None, exclude_tags=None):
        # first filter on tags:
        is_in = self.is_filtered_in(include_tags, exclude_tags)
        if is_in:
            # now see if platform matches:
            candidate = self.get_best_match_for_platform(platform)

            if candidate:
                dep = Dependency(self.name)
                if self.link_path:
                    dep.link_path = _resolve_keyword(self.link_path, platform)
                if self.copy_path:
                    dep.copy_path = _resolve_keyword(self.copy_path, platform)
                resolved = candidate.as_resolved(platform)
                dep.children = [resolved]
                return dep
        return None

    def is_filtered_in(self, include_tags, exclude_tags):
        """
        :param iterable include_tags: List of tags to include
        :param iterable exclude_tags: List of tags to exclude
        :return: True iff dependency contains only elements with tag from 'include_tags' and no
            tags from 'exclude_tags'
        :rtype: bool
        """
        # We have to check for None explicitly on include tags because empty list is a special inclusion case where
        # nothing gets through so we must run the processing in that case
        include_tags_arg = include_tags is not None
        add = True
        if include_tags_arg or exclude_tags:
            add = False if include_tags_arg else True
            if self.tags:
                if include_tags:
                    for tag in include_tags:
                        if tag in self.tags:
                            logging.info(
                                "Including dependency '%s' because of tag '%s'" % (self.name, tag)
                            )
                            add = True
                            break
                if exclude_tags:
                    for tag in exclude_tags:
                        if tag in self.tags:
                            logging.info(
                                "Excluding dependency '%s' because of tag '%s'" % (self.name, tag)
                            )
                            add = False
                            break
        return add

    def get_best_match_for_platform(self, platform):
        """
        Returns the child source or package object that best matches the platform, if none does then None is returned.
        :param str platform: Name of platform to match or None.
        :return None or child object:
        """
        candidate = None
        candidate_match_location = 0
        for child in self.children:
            if child.platforms is None:
                # no platform specified makes this the exact match if no platform was specified on command line:
                if platform is None:
                    candidate = child
                    break  # exit because this is an exact match
                # otherwise this becomes the best match if no more specific match has already been made:
                if candidate_match_location > 0:
                    continue  # we have already found a more specific match
                else:
                    candidate = child
            elif platform:
                if platform in child.platforms:
                    candidate = child
                    break  # exit because this is an exact match
                else:
                    # we must iterate through the platforms specified and see if there is a wildcard match
                    for child_platform in child.platforms:
                        pos = child_platform.find("*")
                        # the below requires explanation. pos will be -1 if * is not found and this will always
                        # be less than candidate_match_location so we manage to check two things at once; i.e.
                        # whether there is a wildcard *and* whether this would be a stronger match
                        if pos > candidate_match_location:
                            re_pattern = create_re_pattern_from_platform_wildcard(child_platform)
                            if re.match(re_pattern, platform):
                                logger.info(
                                    "Platform '%s' is now the strongest match for dependency '%s'",
                                    child_platform,
                                    self.name,
                                )
                                candidate = child
                                candidate_match_location = pos
                        else:
                            logger.info(
                                "Platform '%s' ignored for dependency '%s' because stronger match has already "
                                "been made",
                                child_platform,
                                self.name,
                            )
        return candidate


class DependencyElement(xmlparser.Element):
    TAG = "dependency"
    NAME = "name"
    LINKPATH = "linkPath"
    COPYPATH = "copyPath"
    TAGS = "tags"

    def _init(self):
        self.attributes_required = (self.NAME,)
        self.attributes_optional = self.get_optional_attributes()

    @staticmethod
    def get_optional_attributes():
        return (__class__.LINKPATH, __class__.COPYPATH, __class__.TAGS)

    @staticmethod
    def parse_optional_attributes(dep: Dependency, parse_helper, attributes):
        # Check for link path and resolve if needed:
        try:
            path = attributes[__class__.LINKPATH]
        except KeyError:
            pass
        else:
            dep.link_path = parse_helper.resolve_path(path)

        # Check for copy path and resolve if needed:
        try:
            path = attributes[__class__.COPYPATH]
        except KeyError:
            pass
        else:
            dep.copy_path = parse_helper.resolve_path(path)

        try:
            dep.tags = attributes[__class__.TAGS].split()
        except KeyError:
            pass

    def start_handler(self, parse_helper, attributes):
        name = attributes[self.NAME]
        dep = Dependency(name)
        parse_helper.current_dependency = dep
        self.parse_optional_attributes(dep, parse_helper, attributes)

    def end_handler(self, parse_helper):
        parse_helper.project.add_dependency(parse_helper.current_dependency)


class ImportElement(xmlparser.Element):
    TAG = "import"
    PATH = "path"
    DEPENDENCY = "fromDependency"

    def _init(self):
        self.attributes_required = (self.PATH,)
        self.attributes_optional = (self.DEPENDENCY,)

    def start_handler(self, parse_helper, attribute_dict):
        path_value = attribute_dict[self.PATH]
        if self.DEPENDENCY in attribute_dict and parse_helper.pull_cb:
            # path will be relative to the dependency, need to ensure the dependency has been pulled:
            name = attribute_dict[self.DEPENDENCY]
            package_path = parse_helper.pull_cb(parse_helper.project, name)
            if not package_path:
                parse_helper.raise_error(
                    f"Attribute '{self.DEPENDENCY}' references '{name}' which has not been defined or imported"
                )
            path_abs = os.path.abspath(os.path.join(package_path, path_value))
            logger.info(f"Resolving relative path '{path_value}' => '{path_abs}'")
        else:
            # path is just relative to the project file
            path_abs = parse_helper.resolve_path(path_value)
        if not os.path.isfile(path_abs):
            parse_helper.raise_file_not_found(f"File not found at resolved path '{path_abs}'")
        project = ProjectParser().parse_file(path_abs, parse_helper.tokens, parse_helper.pull_cb)
        project.includes = {}
        project.excludes = list()
        parse_helper.current_import = project

    def end_handler(self, parse_helper):
        project = parse_helper.current_import
        # filter the results.
        if project.excludes:
            deps_after_exclusion = {}
            # first exclusions:
            for k, v in project.dependency_map.items():
                if k not in project.excludes:
                    deps_after_exclusion[k] = v
        else:
            deps_after_exclusion = project.dependency_map
        # now we filter on inclusion:
        if project.includes:
            filtered_deps = {}
            for k, v in deps_after_exclusion.items():
                if k in project.includes:
                    v.merge(project.includes[k])
                    filtered_deps[k] = v
        else:
            filtered_deps = deps_after_exclusion

        project.dependency_map = filtered_deps
        parse_helper.project.merge(project)
        parse_helper.current_import = None


class FilterElement(xmlparser.Element):
    TAG = "filter"
    INCLUDE = "include"
    EXCLUDE = "exclude"
    AS = "as"

    def _init(self):
        optional = [self.INCLUDE, self.EXCLUDE, self.AS]
        optional.extend(DependencyElement.get_optional_attributes())
        self.attributes_optional = optional

    def start_handler(self, parse_helper, attribute_dict):
        current_import = parse_helper.current_import

        try:
            include = attribute_dict[self.INCLUDE]
        except KeyError:
            pass
        else:
            try:
                name = attribute_dict[self.AS]
            except KeyError:
                name = include
            dep = Dependency(name)
            DependencyElement.parse_optional_attributes(dep, parse_helper, attribute_dict)
            # use the include name in the map because that is how the dependency was previously
            # known as
            current_import.includes[include] = dep

        try:
            exclude = attribute_dict[self.EXCLUDE]
        except KeyError:
            pass
        else:
            current_import.excludes.append(exclude)

    def end_handler(self, parser_helper):
        pass


def get_integer_value(attribute_dict, attribute_name, error_func):
    try:
        ret = int(attribute_dict[attribute_name])
    except ValueError:
        error_func(f"A integer value must be specified for '{attribute_name}'")
    else:
        return ret


class RemoteElement(xmlparser.Element):
    TAG = "remote"
    NAME = "name"
    TYPE = "type"
    LOCATION = "packageLocation"
    RETRY_COUNT = "retryCount"
    RETRY_DELAY = "retryDelay"
    TIMEOUT = "timeout"

    def _init(self):
        self.attributes_required = (self.NAME, self.TYPE)
        self.attributes_optional = (self.LOCATION, self.RETRY_COUNT, self.RETRY_DELAY, self.TIMEOUT)

    def start_handler(self, parse_helper, attribute_dict):
        name_value = attribute_dict[self.NAME]
        namespaced_name = parse_helper.namespace + ":" + name_value
        attribute_dict[self.NAME] = namespaced_name
        type_value = attribute_dict[self.TYPE]
        remote = Remote(namespaced_name, type_value)
        parse_helper.current_remote = remote
        supported_types = ("gtl", "s3", "http", "https")
        if type_value not in supported_types:
            parse_helper.raise_error(
                "Attribute '%s' needs to contain one of the following: %s",
                self.TYPE,
                " ".join(supported_types),
            )
        try:
            package_location = attribute_dict[self.LOCATION]
        except KeyError:
            if type_value == "gtl":
                pass
            else:
                parse_helper.raise_error(
                    "Attribute '%s' is missing but required for remote type '%s'",
                    self.LOCATION,
                    type_value,
                )
        else:
            if package_location.startswith("http:") or package_location.startswith("https:"):
                parse_helper.raise_error(
                    f"Attribute '{self.LOCATION}' includes protocol, '{package_location}'"
                )
            remote.package_location = package_location
        if self.RETRY_COUNT in attribute_dict:
            remote.retry_count = get_integer_value(
                attribute_dict, self.RETRY_COUNT, parse_helper.raise_error
            )
        if self.RETRY_DELAY in attribute_dict:
            remote.retry_delay = get_integer_value(
                attribute_dict, self.RETRY_DELAY, parse_helper.raise_error
            )
        if self.TIMEOUT in attribute_dict:
            remote.timeout = get_integer_value(
                attribute_dict, self.TIMEOUT, parse_helper.raise_error
            )

    def end_handler(self, parse_helper):
        parse_helper.root_element.add_remote(parse_helper.current_remote)
        parse_helper.current_remote = None


class Remote2Element(xmlparser.Element):
    TAG = "remote2"
    NAME = "name"

    def _init(self):
        self.attributes_required = (self.NAME,)
        self.attributes_optional = tuple()

    def start_handler(self, parse_helper, attribute_dict):
        name_value = attribute_dict[self.NAME]
        namespaced_name = parse_helper.namespace + ":" + name_value
        attribute_dict[self.NAME] = namespaced_name
        remote = Remote(namespaced_name)
        parse_helper.current_remote = remote

    def end_handler(self, parse_helper):
        parse_helper.root_element.add_remote(parse_helper.current_remote)
        parse_helper.current_remote = None


class CredentialsElement(xmlparser.Element):
    TAG = "credentials"
    ATTRIBUTE_ID = "id"
    ATTRIBUTE_KEY = "key"
    ATTRIBUTE_URL = "errorUrl"

    def _init(self):
        self.attributes_required = (self.ATTRIBUTE_ID, self.ATTRIBUTE_KEY)
        self.attributes_optional = (self.ATTRIBUTE_URL,)

    def start_handler(self, parse_helper, attribute_dict):
        remote = parse_helper.current_remote
        remote.id = attribute_dict[self.ATTRIBUTE_ID]
        remote.key = attribute_dict[self.ATTRIBUTE_KEY]
        try:
            remote.error_url = attribute_dict[self.ATTRIBUTE_URL]
        except KeyError:
            pass


class Cache:
    def __init__(self):
        self.remove_previous_package_on_label_update = None

    def merge(self, cache_lower_priority):
        if (
            self.remove_previous_package_on_label_update is None
            and cache_lower_priority is not None
        ):
            self.remove_previous_package_on_label_update = (
                cache_lower_priority.remove_previous_package_on_label_update
            )


class CacheElement(xmlparser.Element):
    TAG = "cache"
    REMOVE_OLD_PACKAGE_ON_LABEL_UPDATE = "removePreviousPackageOnLabelUpdate"

    def _init(self):
        self.attributes_required = tuple()
        self.attributes_optional = (self.REMOVE_OLD_PACKAGE_ON_LABEL_UPDATE,)

    def start_handler(self, parse_helper, attribute_dict):
        if parse_helper.root_element.cache:
            parse_helper.raise_error(
                "New '%s' element cannot be defined when one has already been defined!", self.TAG
            )
        cache = Cache()
        parse_helper.root_element.cache = cache
        try:
            value = attribute_dict[self.REMOVE_OLD_PACKAGE_ON_LABEL_UPDATE]
            cache.remove_previous_package_on_label_update = True if value == "true" else False
        except KeyError:
            pass


ACTION_DEFAULT = 0
ACTION_UPDATE = 1
ACTION_IGNORE = 2
ACTION_FAIL = 3
ACTIONS = ("default", "update", "ignore", "fail")


class Chronicle:
    def __init__(self):
        self.on_modification_time_hazard = ACTION_DEFAULT

    def merge(self, chronicle_lower_priority):
        if (
            self.on_modification_time_hazard == ACTION_DEFAULT
            and chronicle_lower_priority is not None
        ):
            self.on_modification_time_hazard = chronicle_lower_priority.on_modification_time_hazard


class ChronicleElement(xmlparser.Element):
    TAG = "chronicle"
    ON_TIME_HAZARD = "onModificationTimeHazard"

    def _init(self):
        self.attributes_required = tuple()
        self.attributes_optional = (self.ON_TIME_HAZARD,)

    def start_handler(self, parse_helper, attribute_dict):
        if parse_helper.root_element.chronicle:
            parse_helper.raise_error(
                "New '%s' element cannot be defined when one has already been defined!", self.TAG
            )
        chronicle = Chronicle()
        parse_helper.root_element.chronicle = chronicle
        try:
            value = attribute_dict[self.ON_TIME_HAZARD]
            ix = 0
            for name in ACTIONS:
                if value == name:
                    break
                else:
                    ix += 1
            if ix > len(ACTIONS):
                parse_helper.raise_error(
                    f"Attribute '{self.ON_TIME_HAZARD}' must equal one of: {' '.join(ACTIONS)}"
                )
            chronicle.on_modification_time_hazard = ix
        except KeyError:
            pass


class Performance:
    def __init__(self):
        self.max_download_threads = None
        self.max_compression_threads = None

    def merge(self, system_lower_priority: Performance):
        if system_lower_priority is not None:
            if self.max_download_threads is None:
                self.max_download_threads = system_lower_priority.max_download_threads
            if self.max_compression_threads is None:
                self.max_compression_threads = system_lower_priority.max_compression_threads


class PerformanceElement(xmlparser.Element):
    TAG = "performance"
    MAX_DOWNLOAD_THREADS = "maxDownloadThreadCount"
    MAX_COMPRESSION_THREADS = "maxCompressionThreadCount"

    def _init(self):
        self.attributes_required = tuple()
        self.attributes_optional = (self.MAX_DOWNLOAD_THREADS, self.MAX_COMPRESSION_THREADS)

    def start_handler(self, parse_helper, attribute_dict):
        if parse_helper.root_element.performance:
            parse_helper.raise_error(
                "New '%s' element cannot be defined when one has already been defined!", self.TAG
            )
        perf = Performance()
        parse_helper.root_element.performance = perf
        if self.MAX_DOWNLOAD_THREADS in attribute_dict:
            perf.max_download_threads = get_integer_value(
                attribute_dict, self.MAX_DOWNLOAD_THREADS, parse_helper.raise_error
            )
        if self.MAX_COMPRESSION_THREADS in attribute_dict:
            perf.max_compression_threads = get_integer_value(
                attribute_dict, self.MAX_COMPRESSION_THREADS, parse_helper.raise_error
            )


class WarningElement(xmlparser.Element):
    TAG = "warning"
    ATTRIBUTE_CODE = "code"
    ATTRIBUTE_ACTION = "action"
    ATTRIBUTE_LOCAL_SCOPE = "justThisFile"

    def _init(self):
        self.attributes_required = (self.ATTRIBUTE_CODE, self.ATTRIBUTE_ACTION)
        self.attributes_optional = (self.ATTRIBUTE_LOCAL_SCOPE,)

    def start_handler(self, parse_helper, attribute_dict):
        code = attribute_dict[self.ATTRIBUTE_CODE]
        action = attribute_dict[self.ATTRIBUTE_ACTION]
        if action not in warn.ACTION_NAMES:
            parse_helper.raise_error(
                f"Attribute '{self.ATTRIBUTE_ACTION}' must equal one of: "
                f"{' '.join(warn.ACTION_NAMES)}"
            )
        code_u = code.upper()
        action_u = warn.Action[action.upper()]
        parse_helper.root_element.my_warnings_registry.set(code_u, action_u)
        local_scope = False
        try:
            local_scope_val = attribute_dict[self.ATTRIBUTE_LOCAL_SCOPE]
            local_scope = True if local_scope_val.lower() == "true" else False
        except KeyError:
            pass
        if not local_scope:
            warn.registry.set(code_u, action_u)


class SettingElement(xmlparser.Element):
    TAG = "setting"
    ATTRIBUTE_LINK_OVERWRITES = "linkOverwritesAnything"

    def _init(self):
        self.attributes_required = ()
        self.attributes_optional = (self.ATTRIBUTE_LINK_OVERWRITES,)

    def start_handler(self, parse_helper, attribute_dict):
        config = parse_helper.root_element
        try:
            value = attribute_dict[self.ATTRIBUTE_LINK_OVERWRITES]
        except KeyError:
            pass
        else:
            config.settings["linkOverwritesAnything"] = True if value.lower() == "true" else False


class Config:
    def __init__(self):
        self.remotes = ()
        self.remotes_map = {}
        self.cache = None
        self.chronicle = None
        self.performance = None
        self.settings = {}
        self.my_warnings_registry = copy.deepcopy(warn.registry)

    def add_remote(self, remote):
        """
        :type remote: Remote
        :rtype: None
        """
        self.remotes_map[remote.name] = remote

    def get_remote_configs(self):
        return self.remotes_map


class ConfigElement(xmlparser.Element):
    TAG = "config"
    REMOTES = "remotes"

    def _init(self):
        self.attributes_required = tuple()
        self.attributes_optional = (self.REMOTES,)

    def start_handler(self, parse_helper, attributes):
        # config inside config cannot happen because we enforce the parent-child relationship in the config parser
        root_element = Config()
        parse_helper.root_element = root_element
        if self.REMOTES in attributes:
            qualified_remotes = []
            remote_names = attributes[self.REMOTES].split()
            for name in remote_names:
                qualified_remotes.append(parse_helper.namespace + ":" + name)
            root_element.remotes = qualified_remotes

    def end_handler(self, parse_helper):
        # verify that remotes referred to actually are defined in the file:
        root = parse_helper.root_element
        if root.remotes:
            for name in root.remotes:
                if name not in root.remotes_map:
                    head, tail = name.split(":")
                    parse_helper.raise_error(
                        "Remote named '%s' is listed in attribute '%s' to but not defined!",
                        tail,
                        ConfigElement.REMOTES,
                    )

        warn_code = "W001"
        action = root.my_warnings_registry.get(warn_code)
        if root.remotes_map:
            for name in root.remotes_map.keys():
                if not root.remotes or name not in root.remotes:
                    message = f"Remote '{name}' defined but not listed in '{self.REMOTES}' attribute on '{self.TAG}' element ({warn_code})"
                    warn.handle_warning_action(action, message)


class ProjectParser(xmlparser.BaseParser):
    def __init__(self):
        element_map = {
            ProjectElement.TAG: (ProjectElement(), None),
            RemoteElement.TAG: (RemoteElement(), ProjectElement.TAG),
            CredentialsElement.TAG: (CredentialsElement(), RemoteElement.TAG),
            Remote2Element.TAG: (Remote2Element(), ProjectElement.TAG),
            TransportElement.TAG: (TransportElement(), Remote2Element.TAG),
            ImportElement.TAG: (ImportElement(), ProjectElement.TAG),
            FilterElement.TAG: (FilterElement(), ImportElement.TAG),
            DependencyElement.TAG: (DependencyElement(), ProjectElement.TAG),
            PackageElement.TAG: (PackageElement(), DependencyElement.TAG),
            LabelElement.TAG: (LabelElement(), DependencyElement.TAG),
            SourceElement.TAG: (SourceElement(), DependencyElement.TAG),
        }
        super(ProjectParser, self).__init__(element_map, "project")

    def parse_file(
        self, path, tokens: Mapping[str, str] = None, pull_cb: callable = None
    ) -> Project:
        return super(ProjectParser, self).parse_file(path, ".user", tokens, pull_cb)


class ConfigParser(xmlparser.BaseParser):
    def __init__(self, namespace):
        element_map = {
            ConfigElement.TAG: (ConfigElement(), None),
            ChronicleElement.TAG: (ChronicleElement(), ConfigElement.TAG),
            RemoteElement.TAG: (RemoteElement(), ConfigElement.TAG),
            CredentialsElement.TAG: (CredentialsElement(), RemoteElement.TAG),
            Remote2Element.TAG: (Remote2Element(), ConfigElement.TAG),
            TransportElement.TAG: (TransportElement(), Remote2Element.TAG),
            CacheElement.TAG: (CacheElement(), ConfigElement.TAG),
            PerformanceElement.TAG: (PerformanceElement(), ConfigElement.TAG),
            WarningElement.TAG: (WarningElement(), ConfigElement.TAG),
            SettingElement.TAG: (SettingElement(), ConfigElement.TAG),
        }
        super(ConfigParser, self).__init__(element_map, namespace, fail_on_unhandled_data=False)
