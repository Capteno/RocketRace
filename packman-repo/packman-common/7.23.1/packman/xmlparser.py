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

import logging
import xml.parsers.expat
import os
from string import Template
from typing import Mapping

from . import utils
from .errors import PackmanError, PackmanErrorFileNotFound

__author__ = "hfannar"
logger = logging.getLogger("packman.xmlparser")


class Element(object):
    TAG = "undefined"

    def __init__(self):
        self.attributes_required = list()
        self.attributes_optional = list()
        self._init()

    def _init(self):
        pass

    def start_handler(self, parse_helper, attribute_dict):
        pass

    def end_handler(self, parse_helper):
        pass

    def get_attribute_error(self, attribute_dict, error_on_unhandled_attributes=True):
        for required in self.attributes_required:
            if required not in attribute_dict:
                return "Attribute '%s' (required) on element '%s' is missing." % (
                    required,
                    self.TAG,
                )
            if not attribute_dict[required]:
                return "Attribute '%s' on element '%s' cannot be set to empty string." % (
                    required,
                    self.TAG,
                )

        if error_on_unhandled_attributes:
            for key in list(attribute_dict.keys()):
                if key not in self.attributes_required and key not in self.attributes_optional:
                    msg = "Attribute '%s' on element '%s' is not supported." % (key, self.TAG)
                    required_str = " ".join(self.attributes_required)
                    optional_str = " ".join(self.attributes_optional)
                    msg += " Supported attributes are: %s %s" % (required_str, optional_str)
                    return msg
        return None


class ParseHelper:
    def __init__(
        self,
        xml_parser,
        elements,
        namespace,
        fail_on_unhandled_data=True,
        filename=None,
        tokens=None,
        pull_cb=None,
    ):
        self.xml_parser = xml_parser
        self.elements = elements
        self.namespace = namespace
        self.fail_on_unhandled_data = fail_on_unhandled_data
        self.filename = filename
        cwd = os.getcwd()
        path = filename if filename else "sentinel"
        # we must resolve links in the path to the project file - so that relative paths are
        # resolved from the real location, not the virtual linked location:
        self.base_dir = utils.realpath(os.path.dirname(os.path.abspath(os.path.join(cwd, path))))
        self.ignore_stack = (
            0
        )  # When non-zero we ignore elements until parsing brings this back to zero
        self.root_element = None
        self.element_name_stack = []
        if tokens:
            self.tokens = tokens
        else:
            self.tokens = {}
        # add token identity transformations
        if "platform" not in self.tokens:
            self.tokens["platform"] = "${platform}"
        self.tokens["name"] = "${name}"
        self.tokens["version"] = "${version}"
        self.pull_cb = pull_cb

    def _skip_element(self, element_name):
        self._log_info(
            "Ignoring unrecognized element '%s' and everything it contains.", element_name
        )
        self.ignore_stack = 1

    def _create_log_message(self, msg, *args):
        line = "(line %d): " % self.xml_parser.CurrentLineNumber
        if self.filename:
            line = self.filename + line
        return line + (msg % args)

    def raise_error(self, msg, *args):
        raise PackmanError(self._create_log_message(msg, *args))

    def raise_file_not_found(self, msg, *args):
        raise PackmanErrorFileNotFound(self._create_log_message(msg, *args))

    def _log_info(self, msg, *args):
        logger.info(self._create_log_message(msg, *args))

    def resolve_vars(self, string: str) -> str:
        identifier = "$env{"
        identifier_len = len(identifier)
        begin = string.find(identifier)
        while begin != -1:
            end = string.find("}", begin)
            if end == -1:
                self.raise_error(
                    "Environment variable reference '%s' is non-terminated (missing closing brace).",
                    string[begin:],
                )
            env_key = string[begin + identifier_len : end]
            try:
                value = os.environ[env_key]
            except KeyError:
                self.raise_error(
                    "Environment variable '%s' in project file not found in environment.", env_key
                )
            else:
                string = string[0:begin] + value + string[end + 1 :]
            begin = string.find(identifier)

        if self.tokens:
            s_temp = Template(string)
            try:
                string = s_temp.substitute(self.tokens)
            except KeyError as exc:
                self.raise_error(f"Value of token {str(exc)} needs to be defined!")
        return string

    def resolve_path(self, path):
        if not os.path.isabs(path):
            abs_path = os.path.abspath(os.path.join(self.base_dir, path))
            logger.info("Resolving relative path '%s' => '%s'", path, abs_path)
            return abs_path
        else:
            return path

    def start_element(self, name, attributes):
        """
        :type name: unicode
        :type attributes: dict
        :rtype: None
        """
        self.element_name_stack.append(name)
        if self.ignore_stack:
            # We are in skip mode because of errors or future element this parser doesn't know what to do with
            self.ignore_stack += 1
            return

        try:
            element, schema_parent_name = self.elements[name]
        except KeyError:
            if self.fail_on_unhandled_data:
                self.raise_error("Unknown element '%s'", name)
            else:
                self._skip_element(name)
                return

        if schema_parent_name:
            self.ensure_element_inside_parent_element(name, schema_parent_name)
        else:
            parent_name = self.get_parent_element_name()
            if parent_name:
                self.raise_error("Element '%s' must be defined at the root of the document", name)

        error_msg = element.get_attribute_error(
            attributes, error_on_unhandled_attributes=self.fail_on_unhandled_data
        )
        if error_msg:
            self.raise_error(error_msg)
        # process attributes and substitute with environment variables and tokens:
        for key, value in attributes.items():
            value = self.resolve_vars(value)
            attributes[key] = value

        element.start_handler(self, attributes)

    def end_element(self, name):
        self.element_name_stack.pop()
        if self.ignore_stack:
            self.ignore_stack -= 1
            return
        element = self.elements[name][0]
        element.end_handler(self)

    def get_parent_element_name(self):
        try:
            return self.element_name_stack[-2]
        except IndexError:
            return None

    def ensure_element_inside_parent_element(self, element_name, parent_element_name):
        if self.get_parent_element_name() != parent_element_name:
            self.raise_error(
                "Element '%s' defined outside '%s' element!", element_name, parent_element_name
            )


class BaseParser(object):
    def __init__(self, elements, namespace, fail_on_unhandled_data=True):
        self.elements = elements
        self.fail_on_unhandled_data = fail_on_unhandled_data
        self.namespace = namespace

    def parse_file(
        self,
        filename: str,
        user_extension: str = None,
        tokens: Mapping[str, str] = None,
        pull_cb: callable = None,
    ):
        """
        Returns the project parsed from the file at path 'filename', overridden by data specified in 'filename' with
        extension 'user_extension' (if specified and found). The extension is first appended to 'filename' and if not
        found then it's interjected prior to the file format extension. If the files parsed have tokens those will
        be replaced by the values in the mapping 'tokens' ($token_name and ${token_name} both supported - ${platform},
         ${name}, and ${version} are special cases which are not substituted).
        """
        root = self._parse_file(filename, tokens, pull_cb)
        # Attempt to parse user file if extension specified:
        if user_extension:
            user_project = self._try_parse_user_file(filename, user_extension, tokens, pull_cb)
            if user_project:
                root.merge(user_project)
        return root

    def _try_parse_user_file(self, filename, ext, tokens: Mapping[str, str], pull_cb: callable):
        combo = filename + ext
        if os.path.exists(combo):
            return self._parse_user_file(combo, tokens, pull_cb)
        filename_root, filename_ext = os.path.splitext(filename)
        combo = filename_root + ext + filename_ext
        if os.path.exists(combo):
            return self._parse_user_file(combo, tokens, pull_cb)

    def _parse_user_file(self, path, tokens: Mapping[str, str], pull_cb: callable):
        print(f"Processing *user* project file found at '{path}'")
        return self._parse_file(path, tokens, pull_cb)

    def _parse_file(self, path, tokens: Mapping[str, str], pull_cb: callable):
        """
        Returns the project parsed from the file at path 'path'.
        """
        # Create handlers for the parser
        p = xml.parsers.expat.ParserCreate()
        handler = ParseHelper(
            p,
            self.elements,
            self.namespace,
            self.fail_on_unhandled_data,
            filename=path,
            tokens=tokens,
            pull_cb=pull_cb,
        )
        p.StartElementHandler = handler.start_element
        p.EndElementHandler = handler.end_element
        with open(path, "rb") as fileobject:
            logger.info(f"Parsing XML file '{path}'")
            try:
                p.ParseFile(fileobject)
            except xml.parsers.expat.ExpatError as e:
                message = f"{path}: {str(e)}"
                raise PackmanError(message)
        return handler.root_element

    def parse_data(self, data, tokens: Mapping[str, str] = None, pull_cb=None):
        """
        :type data: str
        :rtype: Project
        """
        # Create handlers for the parser
        p = xml.parsers.expat.ParserCreate()
        handler = ParseHelper(
            p,
            self.elements,
            self.namespace,
            self.fail_on_unhandled_data,
            tokens=tokens,
            pull_cb=pull_cb,
        )
        p.StartElementHandler = handler.start_element
        p.EndElementHandler = handler.end_element
        p.Parse(data, True)
        return handler.root_element
