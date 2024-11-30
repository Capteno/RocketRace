# Copyright 2019-2023 NVIDIA CORPORATION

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
import warnings

warnings.simplefilter("ignore")

import logging
import os
import argparse
import sys
import webbrowser
import posixpath
import re
import time
import uuid
import platform
import pathlib
import urllib
from io import StringIO
from typing import Any, Dict, Iterable, List, Tuple, Union, Optional, Mapping
from distutils.version import StrictVersion

from packman import utils
from packman import schemaparser
from packman import packager
from packman import transport
import packman.version
from packman import errors
from packman import link as linkmodule
from packman import project
from packman import cache
from packman import checksum
from packman import updater
from packman import mirror
from packman import freeze
from packman import chronicle
from packman import resolve
from packman import archivetar
from packman import stats
from packman import duplicate
from packman import get
from packman import config
from packman import tag
from packman import warn
from packman import sentry
from packman import license


__author__ = "hfannar"
PACKMAN_VERSION = packman.version.PRODUCT_VERSION

DEPRECATION_DESC = "!!Command will be DEPRECATED soon!!"


def set_logger_defaults(logger):
    console = logging.StreamHandler()
    formatter = logging.Formatter("packman(%(levelname)s): %(message)s")
    console.setFormatter(formatter)
    logger.handlers = [console]
    logger.setLevel(logging.WARNING)
    logger.propagate = False


logger = logging.getLogger("packman")
set_logger_defaults(logger)


def get_remote_names_and_configs(remotes_arg, project_path_arg):
    if project_path_arg:
        # No pulling of dependencies, since we only care about remotes
        project = parse_project_file(project_path_arg, None)
    else:
        project = None
    return get_remote_names_and_configs_with_parsed_project(remotes_arg, project)


def get_remote_config_with_parsed_project(remote_name, project):
    remote_configs = config.get_remote_configs_from_config_files()
    remote_configs.update(project.get_remote_configs())
    name = remote_name
    if name in remote_configs:
        # fully qualified, namespace name is used - we can just use it:
        return remote_configs[name]
    else:
        matched_config = None
        matched_name = None
        for namespace_name, remote_config in list(remote_configs.items()):
            namespace, tail = namespace_name.split(":")
            if tail == name:
                if matched_config:
                    msg = (
                        "Argument remote with value '%s' matches both '%s' and '%s'. Please use fully "
                        "qualified name to disambiguate." % (name, matched_name, namespace_name)
                    )
                    raise errors.PackmanError(msg)
                else:
                    matched_config = remote_config
                    matched_name = namespace_name
        if matched_config:
            return matched_config
        else:
            msg = (
                "Argument remote with value '%s' does not match the name of any configured remote."
                % name
            )
            msg += " Use 'remotes' command to see list of configured remotes."
            raise errors.PackmanError(msg)


def get_remote_names_and_configs_with_parsed_project(remotes_arg, project):
    remote_names = []
    remote_names.extend(config.get_remote_names_from_config_files())
    remote_configs = {}
    remote_configs.update(config.get_remote_configs_from_config_files())

    if project:
        # we don't extend remote_names with project value because this will come from individual packages
        remote_configs.update(project.get_remote_configs())

    if remotes_arg:
        # Command line overrules the whole cascade. We must first make sure it addresses named remote(s)
        remotes_arg_with_namespace = []
        for name in remotes_arg:
            if name in remote_configs:
                # fully qualified, namespace name is used - we can just use it:
                remotes_arg_with_namespace.append(name)
            else:
                matched = 0
                for namespace_name in remote_configs:
                    namespace, tail = namespace_name.split(":")
                    if tail == name:
                        matched += 1
                        if matched > 1:
                            msg = (
                                "Argument remote with value '%s' matches both '%s' and '%s'. Please use fully "
                                "qualified name to disambiguate."
                                % (name, remotes_arg_with_namespace[-1], namespace_name)
                            )
                            raise errors.PackmanError(msg)
                        else:
                            remotes_arg_with_namespace.append(namespace_name)
                if not matched:
                    msg = (
                        "Argument remote with value '%s' does not match the name of any configured remote."
                        % name
                    )
                    msg += " Use 'remotes' command to see list of configured remotes."
                    raise errors.PackmanError(msg)

        remote_names = remotes_arg_with_namespace

    return remote_names, remote_configs


def raise_if_remote_names_empty(remote_names):
    if not remote_names:
        msg = "No remotes specified in config files (neither packman nor user level)."
        msg += " If project file was provided then no remotes were found at project level."
        msg += (
            " You must specify at least one remote in one of these files or use 'remote' argument."
        )
        msg += " Use 'remotes' command to get list of currently configured remotes."
        raise errors.PackmanError(msg)


def get_remote_config_from_name(remote_name, remote_configs):
    try:
        remote_config = remote_configs[remote_name]
    except KeyError:
        raise errors.PackmanError("No configuration found for remote named '%s'" % remote_name)
    # TODO: Remove in release 7.0
    if remote_config.type in ["s3", "gtl"]:
        if not remote_config.id or not remote_config.key:
            remote_config.id, remote_config.key = get_credentials(remote_config.type)
    return remote_config


def get_environment_variable(variable_name, error_msg):
    try:
        value = os.environ[variable_name]
    except KeyError:
        logger.error(error_msg)
        raise errors.PackmanError("Environment variable %r not defined." % variable_name)
    return value


def get_s3_credentials():
    msg = "Full access credentials are required to publish/push/list packages with S3."
    key_id = get_environment_variable(config.ENVIRONMENT_VARIABLE_FOR_S3_KEY_ID, msg)
    secret_key = get_environment_variable(config.ENVIRONMENT_VARIABLE_FOR_S3_SECRET_KEY, msg)
    return key_id, secret_key


def get_gtl_credentials():
    msg = "GTL credentials are required to process packages with GTL"
    user = get_environment_variable(config.ENVIRONMENT_VARIABLE_FOR_GTL_USER, msg)
    key = get_environment_variable(config.ENVIRONMENT_VARIABLE_FOR_GTL_KEY, msg)
    return user, key


def get_credentials(source):
    if source.startswith("gtl"):
        return get_gtl_credentials()
    elif source.startswith("s3"):
        return get_s3_credentials()
    else:
        raise errors.PackmanError("Package source %r not supported" % source)


def create_transport(remote, action="download"):
    if remote.transports_map:
        # new style of remote
        try:
            tp = remote.transports_map[action]
        except KeyError:
            raise errors.PackmanError(
                f"Remote '{remote.name}' doesn't have a transport configured for '{action}' action"
            )
        else:
            if tp.config_url:
                tp_from_url = schemaparser.create_transport_from_config_url(tp.config_url)
                tp_from_url.merge(tp)
                tp = tp_from_url
            return transport.create_transport(
                tp.protocol,
                (tp.id, tp.key, tp.token),
                tp.package_location,
                None,
                tp.retry_count,
                tp.retry_delay,
                tp.timeout,
            )
    else:
        # assume old style:
        return transport.create_transport(
            remote.type,
            (remote.id, remote.key),
            remote.package_location,
            remote.error_url,
            remote.retry_count,
            remote.retry_delay,
            remote.timeout,
        )


def create_transport_supporting_upload(remote_config):
    remote_transport = create_transport(remote_config, "upload")
    if not remote_transport or not hasattr(remote_transport, "upload_file"):
        raise errors.PackmanError(f"Cannot upload to remote '{remote_config.name}'")
    return remote_transport


def get_labels_dir():
    labels_dir = os.path.join(config.get_repo_dir(), "labels")
    if not os.path.exists(labels_dir):
        os.makedirs(labels_dir, exist_ok=True)  # To handle race condition exist_ok is set
    return labels_dir


def is_local_label_still_valid(filename, label_name, cache_expiration=300):
    if type(cache_expiration) == str:
        if cache_expiration.isdigit():
            cache_expiration = int(cache_expiration)
        else:
            return False
    diff = int(time.time() - os.path.getmtime(filename))
    if cache_expiration > diff:
        print(
            "Using a local label for '%s' created %s seconds ago. Max age is %s seconds."
            % (label_name, diff, cache_expiration)
        )
        return True
    else:
        print(
            "A local label was found for '%s' but is older than the set cache limit. Label: %s | Cache: %s"
            % (label_name, diff, cache_expiration)
        )
    return False


def get_local_label_path(name):
    if not name.endswith(".txt"):
        name += ".txt"
    local_labels_dir = get_labels_dir()
    local_label_path = os.path.join(local_labels_dir, name)
    return local_label_path


def process_label(name, cache_expiration=300, remote_names=None, remotes=None):
    possible_package = None
    local_label_found = False
    local_label_file = get_local_label_path(name)
    file_name = os.path.basename(local_label_file)
    if os.path.exists(local_label_file):
        local_label_found = True
        if is_local_label_still_valid(
            local_label_file, file_name, cache_expiration=cache_expiration
        ):
            with open(local_label_file, "r") as local_label:
                possible_package = local_label.read().strip()
            print(
                "Using package '%s' found in the local label '%s'"
                % (possible_package, local_label_file)
            )
    if not possible_package:
        remote_transport = {}
        if remotes:
            for remote_name in remote_names:
                if remote_name not in remote_transport:
                    remote_config = get_remote_config_from_name(remote_name, remotes)
                    remote_transport[remote_name] = create_transport(remote_config)

                    # see if label exists on remote
                    _, label_key = remote_transport[
                        remote_name
                    ].get_download_info_for_package(file_name, None)
                    if not label_key:
                        continue  # the label doesn't exist on the remote server.
                    temp_possible_package = None
                    temp_label = os.path.join(get_labels_dir(), "%s.txt" % str(uuid.uuid4()))
                    remote_transport[remote_name].download_file_for_id(label_key, temp_label)
                    with open(temp_label, "r") as label_file:
                        temp_possible_package = label_file.read()
                    if temp_possible_package:
                        possible_package = temp_possible_package.strip()
                        print(
                            "Using package '%s' found in the new label '%s'"
                            % (possible_package, local_label_file)
                        )
                        try:
                            # lets remove the old label and rename the new label
                            old_label = os.path.join(os.path.split(temp_label)[0], file_name)
                            if os.path.exists(old_label):
                                os.remove(old_label)
                            os.rename(temp_label, old_label)
                        except OSError:
                            # Something else might have already done the rename, so lets delete the temp label and move on.
                            os.remove(temp_label)
                        # we have our package so lets break out.
                        break
    # if we have internet problems or can't find a label on a remote server, lets use the local copy if there is one.
    if not possible_package:
        if local_label_found is True:
            with open(local_label_file, "r") as local_label:
                possible_package = local_label.read().strip()
            print(
                "Label not found on remote server(s) or we have connection problems. Using package '%s' from older label '%s'"
                % (possible_package, local_label_file)
            )
        else:
            raise errors.PackmanErrorFileNotFound(
                "No label named '%s' found on remote server(s) or cached locally." % file_name
            )
    if "@" not in possible_package:
        raise errors.PackmanError(f"Label '{file_name}' contains invalid data!")

    return packager.get_basename_and_version_from_package_name(possible_package)


@utils.wrap_with_message_block("packman install")
@sentry.transaction
def install_cmd(
    name,
    package_version=None,
    remotes=None,
    project_path=None,
    link_path=None,
    cache_expiration=300,
    var_path=None,
    **kwargs,
):
    with open(var_path, "w") if var_path else DummyContextMgr() as variable_file:
        install_with_variable_file(
            name, package_version, remotes, project_path, link_path, cache_expiration, variable_file
        )


def install_with_variable_file(
    name, package_version, remotes, project_path, link_path, cache_expiration, variable_file
):
    remote_names, remote_configs = get_remote_names_and_configs(remotes, project_path)
    raise_if_remote_names_empty(remote_names)
    if (
        package_version is None
    ):  # if the package version is None lets assume its a label and proccess it as such.
        name, package_version = process_label(
            name,
            remote_names=remote_names,
            remotes=remote_configs,
            cache_expiration=cache_expiration,
        )
    package = schemaparser.Package(name, package_version)
    dep_name = utils.create_valid_shell_variable_name(name)
    dep = schemaparser.Dependency(dep_name)
    dep.add_child(package)
    if link_path:
        # make absolute from current working directory if needed:
        path = os.path.abspath(link_path)
        dep.link_path = path

    dep_map = {"dep_name": dep}
    return pull_dependencies(
        dep_map,
        remote_configs,
        remote_names=remote_names,
        platform=None,
        variable_file=variable_file,
    )


@utils.wrap_with_message_block("packman install")
def install(
    name: str,
    package_version: str = None,
    remotes: Iterable[str] = None,
    project_path: str = None,
    link_path: str = None,
    cache_expiration: int = 300,
) -> Dict[str, str]:
    """
     :param str name: name for label or package to install
     :param str version: version of package to install (case sensitive); the presence or absence of this argument
       determines how 'NAME' is treated - if 'VERSION' is present, then 'NAME' is assumed to be a package, and if it
       is missing, 'NAME' is assumed to be a label.
     :param list remotes: name(s) of remote server(s) to use by default for packages (overrides environment setting)
     :param str project_path: path to project file for remotes lookup
     :param str link_path: link path (can be relative to current working directory) to link the dependency to
     :return: a map of 1 entry with dependency name as the key and the absolute link path as value, or packman cache
        path if no 'link_path' was provided.
     :rtype: dict
     """
    dep_map = install_with_variable_file(
        name, package_version, remotes, project_path, link_path, cache_expiration, None
    )
    return _convert_dep_map_to_old_style(dep_map)


@sentry.transaction
def pack_cmd(
    input_folder: str,
    output_folder: Optional[str] = None,
    name: Optional[str] = None,
    container: str = "7z",
    store_links: bool = False,
    passphrase: Optional[str] = None,
    **kwargs,
) -> str:
    """
    :param str input_folder: path to the folder to package
    :param str output_folder: path to output directory where package will be placed (default is next to input folder)
    :param str name: name for resulting package (without extension). If not provide the name will be generated from the name
        of the input_folder and the parent folder of the input folder, like this:
        <input_folder parent name>@<input_folder name>
    :param container: select between 7z, zip or tar container
    :param passphrase: phrase used to encrypt the package (only available for 7z container)
    :param kwargs: for additional arguments when argparse is used
    :return: path to package created
    """
    return pack(input_folder, output_folder, name, container, store_links, passphrase)


@utils.wrap_with_message_block("packman pack")
def pack(
    input_folder: str,
    output_folder: str = None,
    name: str = None,
    container: str = "7z",
    store_links: bool = False,
    passphrase: Optional[str] = None,
) -> str:
    """
    :param str input_folder: path to the folder to package
    :param str output_folder: path to output directory where package will be placed (default is next to input folder)
    :param str name: name for resulting package (without extension). If not provide the name will be generated from the name
        of the input_folder and the parent folder of the input folder, like this:
        <input_folder parent name>@<input_folder name>
    :param container: select between 7z, zip or tar container
    :param passphrase: phrase used to encrypt the package (only available for 7z container)
    :return: path to package created
    :rtype: str
    """
    file_path = input_folder
    if not os.path.exists(file_path):
        raise errors.PackmanError("Specified file path '%s' not found!" % file_path)
    if output_folder:
        out_dir = os.path.abspath(output_folder)
        if not os.path.exists(out_dir):
            raise errors.PackmanError("Specified output directory path '%s' not found!" % out_dir)
    else:
        out_dir = os.path.abspath(os.path.join(file_path, ".."))

    package_path = packager.create_package(
        file_path, out_dir, name, container, store_links, passphrase
    )
    print("Package created:", package_path)
    return package_path


def push_using_transport(
    remote_transport,
    path: str,
    remote_config: schemaparser.Remote,
    force: bool = False,
    make_public: bool = False,
    remote_path: str = None,
):
    """
    Pushes file at 'path' to remote storage with config 'remote_config'.
    :param remote_transport: Connection to the remote server for storage.
    :param str path:  Path to file to upload.
    :param Remote remote_config: Remote configuration to push to. Must include credentials that allow writing.
    :param bool force: Overwrite file on remote storage if it already exists - otherwise a PackmanErrorFileExists
        exception will be raised.
    :param bool make_public: This flag only works for remote storage locations that can be publicly accessed. In that
        case the file will be downloadable without credentials.
    :param str remote_path: Folder to store the file in on the remote server.
    :return: None
    """
    if not os.path.isfile(path):
        raise errors.PackmanError("File not found at path '%s'" % path)

    basename = os.path.basename(path)
    if remote_path:
        basename = posixpath.join(remote_path, basename)
    if not force:
        try:
            download_key = remote_transport.get_download_id_for_file(basename)
        except errors.PackmanError:
            raise errors.PackmanError("Failure to query remote server. Unable to upload file.")
        if download_key:
            raise errors.PackmanErrorFileExists(
                "Package '%s' already exists on remote '%s'. Use force option to overwrite."
                % (basename, remote_config.name)
            )
    res = remote_transport.upload_file(path, basename, make_public)
    print("Package %s uploaded to %s" % (basename, res))


def push_to_remote(
    path: str,
    remote_config: schemaparser.Remote,
    force: bool = False,
    make_public: bool = False,
    remote_path: str = None,
    passphrase: Optional[str] = None,
):
    if passphrase:
        tp = create_transport(remote_config, action="set-pass")
        if not hasattr(tp, "set_passphrase_for_file"):
            raise errors.PackmanError(
                f"The remote '{remote_config.name}' is missing proper "
                "transport configuration for storing the provided passphrase."
            )
        else:
            _, filename = os.path.split(path)
            print("Storing passphrase ...")
            tp.set_passphrase_for_file(filename, passphrase)

    remote_transport = create_transport_supporting_upload(remote_config)
    push_using_transport(
        remote_transport,
        path=path,
        remote_config=remote_config,
        force=force,
        make_public=make_public,
        remote_path=remote_path,
    )


@sentry.transaction
def push(
    path: str,
    remotes: Iterable[str] = None,
    project_path: str = None,
    force: bool = False,
    make_public: bool = False,
    remote_path: str = None,
    passphrase: Optional[str] = None,
    **kwargs,
):
    """
    Pushes file at 'path' to remote storage.
    :param str path:  Path to file to upload.
    :param iterable or None remotes: List of remote names to push to. If none provided will use remotes setting
        from project file, packman config and user config.
    :param str project_path: Path to project file to use as default remotes setting.
    :param bool force: Overwrite file on remote storage if it already exists - otherwise a PackmanErrorFileExists
        exception will be raised.
    :param bool make_public: This flag only works for remote storage locations that can be publicly accessed. In that
        case the file will be downloadable without credentials.
    :param str remote_path: Folder to store the file in on the remote server.
    :param str passphrase: Passphrase that is needed to decrypt the archive. Requires set-pass action to be configured
        in a transport for the remote.
    :param kwargs:
    :return: None
    """
    remote_names, remote_configs = get_remote_names_and_configs(remotes, project_path)
    raise_if_remote_names_empty(remote_names)
    for remote_name in remote_names:
        remote_config = get_remote_config_from_name(remote_name, remote_configs)
        push_to_remote(path, remote_config, force, make_public, remote_path, passphrase)


def try_publish_passphrase(remote_object: schemaparser.Remote, file_path: str, passphrase: str):
    if "set-pass" not in remote_object.transports_map:
        logger.warning(
            "No transport specified for performing 'set-pass' action. "
            "Passphrase will not be captured."
        )
        return

    tp = create_transport(remote_object, "set-pass")
    if not hasattr(tp, "set_passphrase_for_file"):
        raise errors.PackmanError(
            f"The remote '{remote_object.name}' has incorrect transport "
            "configured for performing 'set-pass' action."
        )
    else:
        _, filename = os.path.split(file_path)
        print("Storing passphrase ...")
        tp.set_passphrase_for_file(filename, passphrase)


def publish_to_remote(
    input_folder: str,
    remote_object: schemaparser.Remote,
    name: str = None,
    force: bool = False,
    make_public: bool = False,
    passphrase: Optional[str] = None,
):
    """
    :param str input_folder: path to the folder to pack and push (publish)
    :param Remote remote_object: The remote configured for upload (including credentials)
    :param str name: name for resulting package (without extension). If not provide the name will be generated from the
        name of the input_folder and the parent folder of the input folder, like this:
        <input_folder parent name>@<input_folder name>
    :param bool force: Overwrite file on remote storage if it already exists - otherwise a PackmanErrorFileExists
        exception will be raised.
    :param bool make_public: This flag only works for remote storage locations that can be publicly accessed. In that
        case the file will be downloadable without credentials.
    :param str passphrase: Passphrase to encrypt the package with, if provided.
    :return: None
    """
    file_path = input_folder
    if not os.path.exists(file_path):
        raise errors.PackmanError(
            "Specified file path '%s' for publish command was not found!" % file_path
        )

    with utils.TemporaryDirectory() as temp_dir:
        package_path = packager.create_package(
            file_path, temp_dir, output_package_name=name, container="7z", passphrase=passphrase
        )
        if passphrase:
            try_publish_passphrase(remote_object, package_path, passphrase)

        push_to_remote(package_path, remote_object, force=force, make_public=make_public)


@sentry.transaction
def publish(
    input_folder: str,
    remotes: Iterable[str] = None,
    name: str = None,
    project_path: str = None,
    force: bool = False,
    make_public: bool = False,
    passphrase: Optional[str] = None,
    **kwargs,
):
    """
    :param str input_folder: path to the folder to pack and push (publish)
    :param iterable or None remotes: List of remote names to push to. If none provided will use remotes setting
        from project file, packman config and user config.
    :param str name: name for resulting package (without extension). If not provide the name will be generated from the
        name of the input_folder and the parent folder of the input folder, like this:
        <input_folder parent name>@<input_folder name>
    :param str project_path: Path to project file to use as default remotes setting.
    :param bool force: Overwrite file on remote storage if it already exists - otherwise a PackmanErrorFileExists
        exception will be raised.
    :param bool make_public: This flag only works for remote storage locations that can be publicly accessed. In that
        case the file will be downloadable without credentials.
    :param str passphrase: Encrypt with passphrase, if provided (AES256).
    :param str remote_path: Folder to store the file in on the remote server.
    :param str passphrase: Passphrase to encrypt the package with, if provided.
    :param kwargs: for additional arguments when argparse is used
    :return: None
    """
    file_path = input_folder
    if not os.path.exists(file_path):
        raise errors.PackmanError(
            "Specified file path '%s' for publish command was not found!" % file_path
        )
    # it is annoying if we only find out about incorrect remote specification after creating the package so we
    # verify here that the config makes sense:
    remote_names, remote_configs = get_remote_names_and_configs(remotes, project_path)
    raise_if_remote_names_empty(remote_names)

    # we should create the transport and check we can upload to the remote type before continuing so that we
    # dont waste time creating a package we potentially cant upload.
    # it also means that we can exit out if we have a remote we cant upload to instead of uploading to only some.
    transports = []
    for remote_name in remote_names:
        remote_config = get_remote_config_from_name(remote_name, remote_configs)
        remote_transport = create_transport_supporting_upload(remote_config)
        transports.append((remote_config, remote_transport))

    # lets continue with the packaging and uploading
    with utils.TemporaryDirectory() as temp_dir:
        package_path = packager.create_package(
            file_path, temp_dir, output_package_name=name, container="7z", passphrase=passphrase
        )
        for remote_config, remote_transport in transports:
            if passphrase:
                try_publish_passphrase(remote_config, package_path, passphrase)

            push_using_transport(
                remote_transport, package_path, remote_config, force=force, make_public=make_public
            )


@sentry.transaction
def remotes(**kwargs):
    # lets get the lengths of the items so that we can create a table thats formatted ok-ish
    NAME_HEADING = "NAME"
    TYPE_HEADING = "TYPE"
    LOCATION_HEADING = "PACKAGELOCATION"
    SPACER = 2
    max_name = len(NAME_HEADING) + SPACER
    max_type = len(TYPE_HEADING) + SPACER
    max_location = len(LOCATION_HEADING) + SPACER
    remotes_map = config.get_remote_configs_from_config_files()
    for name, remote in list(remotes_map.items()):
        if len(name) > max_name:
            max_name = len(name)
        if remote.type:
            if len(remote.type) > max_type:
                max_type = len(remote.type)
        if remote.package_location:
            if len(remote.package_location) > max_location:
                max_location = len(remote.package_location)

    # now onto the printing
    header = (
        NAME_HEADING.ljust(max_name + SPACER)
        + TYPE_HEADING.ljust(max_type + SPACER)
        + LOCATION_HEADING.ljust(max_location)
    )
    underline = "=" * (len(header))
    if remotes_map:
        print("The following remotes have been configured:\n")
        print(header)
        print(underline)
        for name, remote in list(remotes_map.items()):
            line = name.ljust(max_name + SPACER)
            type = remote.type if remote.type else ""
            line += type.ljust(max_type + SPACER)
            if remote.package_location:
                line += remote.package_location
            print(line)
    else:
        print("No remotes have been configured.")
    print()
    remote_cascade_default = config.get_remote_names_from_config_files()
    if remote_cascade_default:
        print("The default search order for remotes is:")
        print(" ".join(remote_cascade_default))
    else:
        print("No default search order has been configured for remotes.")


SORT_BY_NAME = 0
SORT_BY_MODIFICATION_TIME = 1


@sentry.transaction
def list_cmd(
    package_name: str = "",
    list_labels: bool = False,
    remotes: Iterable[str] = None,
    project_path: str = None,
    sort: int = SORT_BY_NAME,
    case_sensitive: bool = True,
    **kwargs,
):
    ret = list_files(
        package_name, list_labels, remotes, project_path, case_sensitive_search=case_sensitive
    )
    if not ret:
        message = f"No package found that starts with '{package_name}'"
        if case_sensitive:
            message += " (search was case sensitive)"
        else:
            message += " (search was case insensitive)"
        print(message)
    for remote_name, packages in ret.items():
        print(f"\nRemote server '{remote_name}':\n")
        if sort == SORT_BY_MODIFICATION_TIME:
            packages_sorted = [
                key
                for key, value in sorted(
                    packages.items(), key=lambda x: x[1]["modification_time"], reverse=True
                )
            ]
        else:
            packages_sorted = sorted(packages)
        for package_name in packages_sorted:
            print(package_name)
    return ret


def list_files(
    name: str,
    list_labels: bool = False,
    remotes: Iterable[str] = None,
    project_path: str = None,
    case_sensitive_search: bool = True,
) -> Dict[str, Dict[str, Dict[str, Any]]]:
    """Returns a map of remote names, and for each remote name a map of file names that begin with 'name'. The file name
    map contains additional information for each file, such as file size and modification time (as datetime object). The map is
    empty if no files were found.
    """
    remote_names, remote_configs = get_remote_names_and_configs(remotes, project_path)
    raise_if_remote_names_empty(remote_names)
    result = {}
    for remote_name in remote_names:
        remote_config = get_remote_config_from_name(remote_name, remote_configs)
        remote_transport = create_transport(remote_config, action="list")
        if remote_transport and hasattr(remote_transport, "list_files_starting_with"):
            logger.info("Listing files on remote server '%s':" % remote_config.name)
            search_results = remote_transport.list_files_starting_with(
                name, list_labels=list_labels, case_sensitive_search=case_sensitive_search
            )
            if search_results:
                result[remote_config.name] = search_results
        else:
            if remotes:  # user specifically requested misconfigured remote so this is an error
                raise errors.PackmanError(
                    f"Requested remote '{remote_name}' is not configured for listing packages"
                )
            else:
                logger.warning(f"Remote '{remote_name}' is not configured for listing packages")
    return result


def filter_dependencies(dependencies, include_tags=None, exclude_tags=None):
    """
    :param iterable dependencies: List of dependencies, each dependency is a dict which can possibly contain a 'tags'
        attribute.
    :param iterable include_tags: List of tags to include
    :param iterable exclude_tags: List of tags to exclude
    :return: Filtered list of dependencies that contains only elements with tag from 'include_tags' and no
        tags from 'exclude_tags'
    :rtype: list
    """
    # We have to check for None explicitly on include tags because empty list is a special inclusion case where nothing
    # gets through so we must run the processing in that case
    include_tags_arg = include_tags is not None
    if include_tags_arg or exclude_tags:
        deps_filtered = []
        for dep in dependencies:
            add = False if include_tags_arg else True
            if "tags" in dep:
                tags_listed = dep["tags"].split()
                if include_tags:
                    for tag in include_tags:
                        if tag in tags_listed:
                            logging.info(
                                "Including dependency %r{name} %r{version} because of tag %r"
                                % (dep, dep, tag)
                            )
                            add = True
                            break
                if exclude_tags:
                    for tag in exclude_tags:
                        if tag in tags_listed:
                            logging.info(
                                "Excluding dependency %r{name} %r{version} because of tag %r"
                                % (dep, dep, tag)
                            )
                            add = False
                            break
            if add:
                deps_filtered.append(dep)

        return deps_filtered
    else:
        return dependencies


def parse_project_file(
    project_file_path, pull_cb: callable, tokens: Mapping[str, str] = None, platform: str = None
):
    if not os.path.isfile(project_file_path):
        raise errors.PackmanError(f"Project file path '{project_file_path}' not found!")
    proj_parser = schemaparser.ProjectParser()
    tokens_n_platform = tokens
    if platform:
        tokens_n_platform = tokens.copy() if tokens else {}
        tokens_n_platform["platform"] = platform
    return proj_parser.parse_file(project_file_path, tokens_n_platform, pull_cb)


def replace_environment(new_env_dict):
    if not (new_env_dict is os.environ):
        encoded_dict = {}
        for k, v in new_env_dict.items():
            encoded_dict[os.environ.encodekey(k)] = os.environ.encodevalue(v)

        def fake_putenv(key, value):
            pass  # I know this looks odd but it's correct

        def fake_unsetenv(key):
            pass  # I know this looks odd but it's correct

        # This code is interpreter-specific, and if interpreter will be changed to some other one,
        # re-implementing `_Environ` class from os.py of CPython will be required

        if StrictVersion(platform.python_version()) > StrictVersion("3.9"):
            os.environ = os._Environ(
                encoded_dict,
                os.environ.encodekey,
                os.environ.decodekey,
                os.environ.encodevalue,
                os.environ.decodevalue,
            )
        else:
            os.environ = os._Environ(
                encoded_dict,
                os.environ.encodekey,
                os.environ.decodekey,
                os.environ.encodevalue,
                os.environ.decodevalue,
                fake_putenv,
                fake_unsetenv,
            )


def hash(path: str) -> str:
    if not os.path.exists(path):
        raise errors.PackmanError("Specified file path '%s' not found!" % path)
    if os.path.isdir(path):
        return checksum.generate_sha1_for_folder(path)
    else:
        return checksum.generate_sha1_for_file(path)


@sentry.transaction
def hash_cmd(path, **kwargs):
    ret = hash(path)
    print(ret)


def install_package_deps(install_path, platform, variable_file):
    deps_path = os.path.join(install_path, "deps.packman.xml")
    if os.path.exists(deps_path):
        logger.info("Found additional dependencies to process for package at '%s'", install_path)
        pull_with_variable_file(deps_path, platform, variable_file=variable_file)


def process_labels_in_dependencies(deps, remote_names, remote_configs, always_fetch_labels=False):
    for dep in deps.values():
        child = dep.children[0]
        if isinstance(child, schemaparser.Label):
            label_remote_names = []
            if child.remotes:
                label_remote_names.extend(child.remotes)
            if remote_names:
                label_remote_names.extend(remote_names)
            if always_fetch_labels:
                expiration = 0
            else:
                expiration = child.cache_expiration
            name, version = process_label(
                child.name,
                cache_expiration=expiration,
                remotes=remote_configs,
                remote_names=label_remote_names,
            )
            package = schemaparser.Package(name, version)
            package.remotes = child.remotes
            deps[dep.name].children[0] = package


@utils.wrap_with_message_block("packman pull")
@sentry.transaction
def pull_cmd(
    project_path,
    platform=None,
    remotes=None,
    include_tags=None,
    exclude_tags=None,
    tokens=None,
    copy_and_link=True,
    var_path=None,
    **kwargs,
):
    """
    :param str project_path: path to project file to process
    :param str platform: a platform name to process from the 'project_path' project file (default of None means
      that only dependencies that match any platform will be processed)
    :param list remotes: name(s) of remote server(s) to use by default for packages (overrides environment setting)
    :param list include_tags: sequence of strings that determine which dependencies will be processed. They need to
      have at least one of the tags from the 'include_tags' list.
    :param list exclude_tags: sequence of strings that are used to filter out dependencies from processing. A
      dependency that has one (or more) of the tags from 'exclude_tags' list will be excluded.
    :param str var_path: path to file where variables will be stored - so they can escape into the calling process
    :param kwargs: for additional arguments when argparse is used
    :return: None
    """
    with open(var_path, "w") if var_path else DummyContextMgr() as variable_file:
        pull_with_variable_file(
            project_path,
            platform,
            remotes,
            include_tags,
            exclude_tags,
            tokens,
            copy_and_link,
            variable_file,
        )


def _convert_dep_map_to_old_style(dep_map: Dict[str, Dict[str, str]]) -> Dict[str, str]:
    ret = {}
    for name, dep_info in dep_map.items():
        path = dep_info["local_path"]
        try:
            path = dep_info["link_path"]
        except KeyError:
            pass
        try:
            path = dep_info["copy_path"]
        except KeyError:
            pass
        ret[name] = path
    return ret


@utils.wrap_with_message_block("packman pull")
def pull(
    project_path: str,
    platform: str = None,
    remotes: Iterable[str] = None,
    include_tags: Iterable[str] = None,
    exclude_tags: Iterable[str] = None,
    return_extra_info: bool = False,
    tokens: Mapping[str, str] = None,
    copy_and_link: bool = True,
) -> Union[Dict[str, str], Dict[str, Dict[str, str]]]:
    """
    Process dependencies in a project file and make available in the current environment.

    Args:
        project_path: path to project file to process

        platform: a platform name to process from the 'project_path' project file (default of None means
            that only dependencies that match any platform will be processed)

        remotes: name(s) of remote server(s) to use by default for packages (overrides environment setting)

        include_tags: sequence of strings that determine which dependencies will be processed. They need to
            have at least one of the tags from the 'include_tags' list.

        exclude_tags: sequence of strings that are used to filter out dependencies from processing. A
            dependency that has one (or more) of the tags from 'exclude_tags' list will be excluded.

        return_extra_info: controls whether the function returns extra info about the dependencies or a
            simple map. See return section for details.

        tokens: a mapping of token names to values. Any instance of $token or ${token} will be replaced
            by the value specified. In this context ${name}, ${platform}, and ${version} are special and
            are not processed as tokens.

        copy_and_link: execute link path and copy path as specified in file at `project_path`.

    Returns:
        By default a simple map of dependency names as keys and the absolute link_path, copy_path, or
        local path as the value (in that order based on existence). If 'return_extra_info' is set to true
        a dict of dicts is returned with more information. It contains keys for 'local_path', 'link_path',
        'copy_path', 'package_name' and 'package_version' when appropriate. Only 'local_path' key is
        guaranteed to exist for all dependencies.
    """
    dep_map = pull_with_variable_file(
        project_path, platform, remotes, include_tags, exclude_tags, tokens, copy_and_link
    )
    if return_extra_info:
        return dep_map
    else:
        # for backwards compat we simplify this to a map of dependency name to path:
        return _convert_dep_map_to_old_style(dep_map)


def pull_with_variable_file(
    project_file_path,
    platform=None,
    remotes_arg=None,
    include_tags=None,
    exclude_tags=None,
    tokens: Mapping[str, str] = None,
    copy_and_link=True,
    variable_file=None,
):
    def _pull_dependency(project: schemaparser.Project, name: str) -> Union[str, None]:
        remote_names, remote_configs = get_remote_names_and_configs_with_parsed_project(
            remotes_arg, project
        )
        try:
            candidate = project.dependency_map[name]
        except KeyError:
            return {}
        dep = candidate.as_resolved(platform, include_tags, exclude_tags)
        deps = {candidate.name: dep}
        process_labels_in_dependencies(deps, remote_names, remote_configs)
        path_map = pull_dependencies(
            deps, remote_configs, remote_names=remote_names, platform=platform, copy_and_link=False
        )
        package_info = path_map.get(name)
        return package_info["local_path"] if package_info else None

    project = parse_project_file(
        project_file_path, _pull_dependency, tokens=tokens, platform=platform
    )
    remote_names, remote_configs = get_remote_names_and_configs_with_parsed_project(
        remotes_arg, project
    )
    deps = project.get_dependencies(platform, include_tags, exclude_tags)

    # we need to check for any labels and if found process them.
    process_labels_in_dependencies(deps, remote_names, remote_configs)
    path_map = {}
    chron = chronicle.Chronicle()
    chron_dir = project.chronicle_path
    chron_file_path = None
    if chron_dir:
        if not os.path.exists(chron_dir):
            os.makedirs(chron_dir, exist_ok=True)
        base_name = os.path.basename(project_file_path)
        chron_base, ext = os.path.splitext(base_name)
        if platform:
            chron_base += "." + platform
        chron_base += ".cvs"
        chron_file_path = os.path.join(chron_dir, chron_base)
        if os.path.exists(chron_file_path):
            chron.read(chron_file_path)

    pull_map = pull_dependencies(
        deps,
        remote_configs,
        chron,
        remote_names=remote_names,
        platform=platform,
        copy_and_link=copy_and_link,
        variable_file=variable_file,
    )
    if chron_file_path:
        chron.write(chron_file_path)
    path_map.update(pull_map)
    return path_map


def store_variable(name, value, outfile):
    os.environ[name] = value
    if outfile:
        logger.info("Setting env var %s=%s", name, value)
        outfile.write("%s=%s\n" % (name, value))


# This one is used for conditional with context
class DummyContextMgr(object):
    def __init__(self):
        pass

    def __enter__(self):
        return None

    def __exit__(self, exc_type, exc_value, traceback):
        return False


def verify_package_checksum(package: schemaparser.Package, file_path: str):
    expected_hex = package.checksum
    if expected_hex:
        different = packager.compare_checksum(file_path, expected_hex)
        if different:
            message = (f"Package at '{file_path}' for '{package.name}' at version '{package.version}' "
                       f"has checksum '{different}' but '{expected_hex}' was expected.")
            if package.custom_checksum_action == schemaparser.ChecksumAction.CONTINUE:
                logger.warning(message)
            else:
                raise errors.PackmanError(message)


def sandbox_package_if_requested(
    dep: schemaparser.Dependency,
) -> bool:
    if config.is_sandbox_mode():
        repo_path = dep.copy_path if dep.copy_path else dep.link_path
        if repo_path:
            universal_path = repo_path.replace(os.path.sep, "/")  # normalized packman path
            if config.get_sandbox_path() in universal_path:
                dep.copy_path = repo_path  # ensure the package will get copied
                dep.link_path = None  # not linked
                return True
    return False


def get_passphrase_for_package(package_key: str, env_base_name: str, remote_config):
    pass_env_var = f"PM_PASS_{env_base_name}"
    passphrase = os.getenv(pass_env_var)
    if passphrase is None:
        logger.info(f"No passphrase set in '{pass_env_var}'")
        passphrase = os.getenv("PM_PASS")
    if passphrase is None:
        logger.info("No passphrase set in 'PM_PASS'")
        tp = create_transport(remote_config, action="get-pass")
        if not hasattr(tp, "get_passphrase_for_file"):
            raise errors.PackmanError(
                f"Remote '{remote_config.name}' has incorrect transport type configured "
                "for 'get-pass' action"
            )
        comps = urllib.parse.urlparse(package_key)
        key = urllib.parse.unquote(comps.path)
        if key.startswith("/"):
            key = key[1:]
        try:
            passphrase = tp.get_passphrase_for_file(key)
        except errors.PackmanError:
            logger.error(
                "No passphrase set in the environment (via PM_PASS_<dependency-name> or "
                "PM_PASS) and unable to retrieve passphrase from web service."
            )
            raise
    return passphrase


def pull_dependencies(
    dependency_map,
    remote_configs,
    chron_db=chronicle.Chronicle(),
    remote_names=None,
    platform=None,
    copy_and_link=True,
    variable_file=None,
):
    path_map = {}
    if len(dependency_map) == 0:
        logger.info("No dependencies to process.")

    # iterate over dependencies and get the ones that are missing (we could possibly run this concurrently):
    remote_transport = {}  # we delay creation of transport until it's actually needed
    all_paths = ""
    dependencies_processed = []
    env_base_names = {}
    processes_to_wait_for = []
    with utils.TemporaryDirectory() as temp_dir:
        for dep in list(dependency_map.values()):
            dep_name = dep.name
            dep_info = {}
            env_base_name = utils.create_valid_shell_variable_name(dep_name)
            if env_base_name in env_base_names:
                logger.warning(
                    f"Dependency '{dep_name}' converts to shell variable '{env_base_name}' which "
                    f"is already associated with another dependency named "
                    f"'{env_base_names[env_base_name]}'"
                )
            else:
                env_base_names[env_base_name] = dep_name
            if dep_name not in dependencies_processed:
                dependencies_processed.append(dep_name)
                child = dep.children[0]
                if isinstance(child, schemaparser.Source):
                    if not os.path.exists(child.path):
                        raise errors.PackmanError(
                            f"Dependency '{dep_name}' specifies a source path that doesn't "
                            f"exist ({child.path})"
                        )
                    logger.info(
                        "Dependency '%s' is fulfilled by source at '%s'", dep_name, child.path
                    )
                    install_path = child.path
                else:
                    package_name = child.name
                    package_version = child.version
                    dep_info["package_name"] = package_name
                    dep_info["package_version"] = package_version
                    is_sandboxed = sandbox_package_if_requested(dep)
                    status, install_path = packager.get_package_install_info(
                        package_name, package_version, is_sandboxed
                    )
                    if status != packager.STATUS_INSTALLED:
                        prefix = "Sandboxed package" if is_sandboxed else "Package"
                        print(
                            f"{prefix} '{package_name}' at version '{package_version}' is missing "
                            "from local storage."
                        )
                        package_found = False
                        if child.remotes:
                            package_remotes = child.remotes[:]
                            package_remotes.extend(remote_names)
                        else:
                            package_remotes = remote_names
                        if not package_remotes:
                            raise errors.PackmanError(
                                "No remote configured for package '%s' at version '%s'"
                                % (package_name, package_version)
                            )
                        for remote_name in package_remotes:
                            if remote_name not in remote_transport:
                                remote_config = get_remote_config_from_name(
                                    remote_name, remote_configs
                                )
                                remote_transport[remote_name] = create_transport(remote_config)
                            # see if package exists on remote
                            package_filename, package_key = remote_transport[
                                remote_name
                            ].get_download_info_for_package(package_name, package_version)
                            if not package_key:
                                continue  # package doesn't exist on this server
                            package_found = True
                            target_filename = os.path.join(temp_dir, package_filename)
                            remote_transport[remote_name].download_file_for_id(
                                package_key, target_filename
                            )
                            # At this point we have a package to install, but let's first
                            # execute verification step:
                            verify_package_checksum(child, target_filename)
                            # Check to see if it's encrypted and get the passphrase
                            passphrase = None
                            if packager.is_package_encrypted(target_filename):
                                logger.info(f"Package '{package_key}' is encrypted")
                                passphrase = get_passphrase_for_package(
                                    package_key, env_base_name, remote_config
                                )
                            if status == packager.STATUS_CORRUPT:
                                logger.warning(
                                    "Package was corrupt locally - fixing it with a redirect ..."
                                )
                                expected_path = install_path
                                actual_path = packager.create_redirect_path(expected_path)
                                packager.install_package(target_filename, actual_path, passphrase)
                                packager.redirect_package(expected_path, actual_path)
                                install_path = actual_path
                            else:
                                packager.install_package(target_filename, install_path, passphrase)
                            break
                        if not package_found:
                            raise errors.PackmanErrorFileNotFound(
                                f"Package not found on specified remote servers! (name: {package_name}, version: {package_version})"
                            )
                    store_variable(
                        "PM_" + env_base_name + "_VERSION", package_version, variable_file
                    )

                install_path_unix_style = install_path.replace(os.path.sep, "/")
                all_paths += install_path_unix_style + ";"
                store_variable(
                    "PM_" + env_base_name + "_PATH", install_path_unix_style, variable_file
                )
                # chronicle logic is not needed for dependencies that are copied/sandboxed
                if not dep.copy_path:
                    chron_key = dep.link_path if dep.link_path else dep_name
                    previous_path = chron_db.get_dependency_path(chron_key)
                    if previous_path != install_path_unix_style:
                        chron_db.set_dependency_path(chron_key, install_path_unix_style)
                        if previous_path:
                            action = config.get_on_modification_time_hazard_action()
                            if (
                                action == schemaparser.ACTION_DEFAULT
                                or action == schemaparser.ACTION_UPDATE
                            ):
                                message = (
                                    f"Updating modification time for '{install_path}' to now ..."
                                )
                                print(message)
                                p = utils.touch_files_in_folder_tree_async(install_path)
                                p.desc = message
                                processes_to_wait_for.append(p)
                            elif action == schemaparser.ACTION_FAIL:
                                raise errors.PackmanError(
                                    f"Package at '{install_path}' is vulnerable to build time hazard - rebuild is required!"
                                )
                            elif action == schemaparser.ACTION_IGNORE:
                                logger.warning(
                                    f"Package at '{install_path}' is vulnerable to build time hazard - but '{schemaparser.ChronicleElement.ON_TIME_HAZARD}' is set to ignore"
                                )
                if not copy_and_link:
                    pass
                elif dep.link_path:
                    dep_info["link_path"] = dep.link_path
                    link_path = dep.link_path
                    if config.is_link_overwrites_anything_enabled():
                        if linkmodule.is_file_but_not_link(link_path):
                            warn.handle_warning(
                                "W003",
                                f"Removing non-link '{link_path}' in order to replace it with a link",
                            )
                            utils.remove_directory_item(link_path)
                    link(link_path, install_path)
                elif dep.copy_path:
                    dep_info["copy_path"] = dep.copy_path
                    packager.copy_package_if_version_differs(install_path, dep.copy_path)

                dep_info["local_path"] = install_path_unix_style
                path_map[dep.name] = dep_info
                # install dependencies of the package if needed
                install_package_deps(install_path, platform, variable_file)

    if all_paths:
        # chop of extra semicolon at the end
        all_paths = all_paths[:-1]
    store_variable("PM_PATHS", all_paths, variable_file)
    for p in processes_to_wait_for:
        if p.poll() is None:
            print(f"Waiting on: {p.desc} ...")
            p.wait()

    return path_map


def verify_package(
    package: schemaparser.Package,
    remote_names: Iterable[str] = None,
    remote_configs: Dict = None,
    remote_transport: Dict = None,
    tags: Mapping[str, str] = None,
    missing_locally: Dict[
        str, Union[schemaparser.Label, schemaparser.Source, schemaparser.Package]
    ] = None,
    missing_remotely: Iterable[
        Tuple[str, Union[schemaparser.Label, schemaparser.Source, schemaparser.Package]]
    ] = None,
):
    failed = False
    if missing_locally is not None:
        status, install_path = packager.get_package_install_info(package.name, package.version)
        if status != packager.STATUS_INSTALLED:
            logger.error(
                "Package '%s' at version '%s' is missing from local storage (or corrupt).",
                package.name,
                package.version,
            )
            missing_locally[install_path] = package
            failed = True

    if missing_remotely is not None:
        if package.remotes:
            package_remotes = remote_names[:]
            package_remotes.extend(package.remotes)
        else:
            package_remotes = remote_names
        if not package_remotes:
            raise errors.PackmanError(
                "No remotes configured for package '%s' at version '%s'"
                % (package.name, package.version)
            )
        for remote_name in package_remotes:
            if remote_name not in remote_transport:
                remote_config = remote_configs[remote_name]
                remote_transport[remote_name] = create_transport(remote_config)
            # see if package exists on remote
            package_key = remote_transport[remote_name].get_download_id_for_package(
                package.name, package.version
            )
            if not package_key:
                msg = "Package '%s' at version '%s' is missing from remote storage '%s'" % (
                    package.name,
                    package.version,
                    remote_name,
                )
                logger.error(msg)
                missing_remotely.append((remote_name, package))
                failed = True
            elif tags:
                remote_name_for_tags = remote_name + "_tag"
                if remote_name_for_tags not in remote_transport:
                    remote_config = remote_configs[remote_name]
                    tp = create_transport(remote_config, "get-tag")
                    if not hasattr(tp, "get_tags_for_file"):
                        raise errors.PackmanError(
                            f"Remote '{remote_name}' has configured incorrect transport type "
                            "for 'tag' action"
                        )
                    remote_transport[remote_name_for_tags] = tp
                comps = urllib.parse.urlparse(package_key)
                key = urllib.parse.unquote(comps.path)
                if key.startswith("/"):
                    key = key[1:]
                remote_tags = remote_transport[remote_name_for_tags].get_tags_for_file(key)
                # items needs to be contained by remote_tags
                if not tags.items() <= remote_tags.items():
                    logger.error(
                        f"Package file '{package_key}' contains tag(s) {remote_tags} "
                        f"but required are {tags}"
                    )
                    missing_remotely.append((remote_name, package))
                    failed = True
    if not failed:
        logger.info(f"Package '{package.name}' at version '{package.version}' passed verification")


def verify(
    project_path: str,
    platform: str = None,
    remotes: Iterable[str] = None,
    include_tags: Iterable[str] = None,
    exclude_tags: Iterable[str] = None,
    tokens: Mapping[str, str] = None,
    tags: Mapping[str, str] = None,
    exclude_local: Optional[bool] = False,
    exclude_remote: Optional[bool] = False,
) -> Tuple[
    Union[Dict[str, Union[schemaparser.Label, schemaparser.Source, schemaparser.Package]], None],
    Union[
        Iterable[Tuple[str, Union[schemaparser.Label, schemaparser.Source, schemaparser.Package]]],
        None,
    ],
]:
    """Verifies the project file points to existing labels, sources and packages. Returns
    two lists, the first contains items missing locally and the second items missing remotely.
    param project_path : path to project file
    param platform : platform to verify (optional)
    param remotes : list of remote names to check (optional)
    param tokens : mapping of token names to values for parsing project file
    param exclude_local : set to True if you don't want to verify if packages exist locally,
        this will result in the first returned item being None
    param exclude_remote : set to True if you don't want to verify if packages exist on remotes,
        this will result in the second returned item being None
    :return: Returns a tuple of missing items, both have the same type structure but the former is
        a dict while the latter is a list. In the dict the key is a string that identifies the path
        where the dependency that is missing locally, the second element is the object (Label,
        Source, or Package). The second list works similarly but since it's for remote items the
        first string is the fully qualified name of the remote and the second element is the object
        as before (Label, Source, or Package).
    """
    logger.info("Verifying packages for project file " + project_path)
    # make sure all tag data is lower case
    tags_lower = {}
    if tags:
        for k, v in tags.items():
            tags_lower[k.lower()] = v.lower()

    def _pull_dependency(project: schemaparser.Project, name: str) -> Union[str, None]:
        remote_names, remote_configs = get_remote_names_and_configs_with_parsed_project(
            remotes, project
        )
        try:
            candidate = project.dependency_map[name]
        except KeyError:
            return {}
        dep = candidate.as_resolved(platform, include_tags, exclude_tags)
        deps = {candidate.name: dep}
        process_labels_in_dependencies(deps, remote_names, remote_configs)
        path_map = pull_dependencies(
            deps, remote_configs, remote_names=remote_names, platform=platform, copy_and_link=False
        )
        package_info = path_map.get(name)
        return package_info["local_path"] if package_info else None

    project = parse_project_file(project_path, _pull_dependency, tokens=tokens, platform=platform)
    remote_names, remotes_map = get_remote_names_and_configs_with_parsed_project(remotes, project)
    deps_map = project.get_dependencies(platform, include_tags, exclude_tags)
    remote_transport = {}
    # iterate over dependencies and verify they exist locally and remotely
    if exclude_local:
        missing_locally = None
    else:
        missing_locally = {}
    if exclude_remote:
        missing_remotely = None
    else:
        missing_remotely = []
    for dep in list(deps_map.values()):
        child = dep.children[0]
        # source dependencies need special handling
        if isinstance(child, schemaparser.Source):
            if not os.path.exists(child.path):
                logger.warning(f"Source path '{child.path}' missing locally.")
                missing_locally[child.path] = child
            continue  # these never exist on remote servers so advance to next item
        # labels need more digging
        if isinstance(child, schemaparser.Label):
            if missing_locally is not None:
                local_path = get_local_label_path(child.name)
                if not os.path.exists(local_path):
                    logger.warning("Label '%s' is missing from local storage.", child.name)
                    missing_locally[local_path] = child

            if missing_remotely is not None:
                if child.remotes:
                    label_remotes = remote_names[:]
                    label_remotes.extend(child.remotes)
                else:
                    label_remotes = remote_names

                if not label_remotes:
                    raise errors.PackmanError(f"No remotes configured for label '{child.name}'")

                for remote_name in label_remotes:
                    if remote_name not in remote_transport:
                        try:
                            remote_config = remotes_map[remote_name]
                        except KeyError:
                            raise errors.PackmanError(
                                f"Referenced remote '{remote_name}' is not configured!"
                            )
                        remote_transport[remote_name] = create_transport(remote_config)
                    # see if label exists on remote
                    label_name = child.name
                    if not label_name.endswith(".txt"):
                        label_name += ".txt"
                    label_key = remote_transport[remote_name].get_download_id_for_file(label_name)
                    if not label_key:
                        logger.warning(
                            f"Label '{label_name}' is missing from remote '{remote_name}'"
                        )
                        missing_remotely.append((remote_name, child))
                        continue  # the label doesn't exist on the remote server.

                    temp_possible_package = None
                    temp_label = os.path.join(get_labels_dir(), "%s.txt" % str(uuid.uuid4()))
                    remote_transport[remote_name].download_file_for_id(label_key, temp_label)
                    with open(temp_label, "r") as label_file:
                        temp_possible_package = label_file.read().strip()
                    os.remove(temp_label)
                    if temp_possible_package:
                        possible_package = temp_possible_package.strip()
                        logger.info(f"Label '{child.name}' points to package '{possible_package}'")
                        package_name, package_version = packager.get_basename_and_version_from_package_name(
                            possible_package
                        )
                        package = schemaparser.Package(package_name, package_version)
                        verify_package(
                            package,
                            remote_names,
                            remotes_map,
                            remote_transport,
                            tags_lower,
                            missing_locally,
                            missing_remotely,
                        )
                    else:
                        raise errors.PackmanError(
                            f"Label '{child.name}' on remote '{remote_name}' is invalid!"
                        )
        else:
            verify_package(
                child,
                remote_names,
                remotes_map,
                remote_transport,
                tags_lower,
                missing_locally,
                missing_remotely,
            )

    return missing_locally, missing_remotely


@sentry.transaction
def verify_cmd(
    project_path,
    platform=None,
    remotes=None,
    include_tags=None,
    exclude_tags=None,
    tokens: Mapping[str, str] = None,
    tags: Mapping[str, str] = None,
    exclude_local=False,
    exclude_remote=False,
    **kwargs,
):
    missing_locally, missing_remotely = verify(
        project_path,
        platform,
        remotes,
        include_tags,
        exclude_tags,
        tokens,
        tags,
        exclude_local,
        exclude_remote,
    )
    if missing_locally or missing_remotely:
        raise errors.PackmanError(
            "One or more labels, packages, or sources were found to be missing from local or remote storage."
        )


# TODO: Remove in future release
def project_create(project_file_path, **kwargs):
    logger.warning("The 'project' commands will be DEPRECATED in a future release.")
    project.create_project(project_file_path)


# TODO: Remove in future release
def project_dependency_add(
    project_file_path, dependency_name, link_path=None, tags=None, force=False, **kwargs
):
    logger.warning("The 'project' commands will be DEPRECATED in a future release.")
    project.add_dependency(
        project_file_path, dependency_name, link_path, tags, force_overwrite=force
    )


# TODO: Remove in future release
def project_dependency_remove(project_file_path, dependency_name, **kwargs):
    logger.warning("The 'project' commands will be DEPRECATED in a future release.")
    project.remove_dependency(project_file_path, dependency_name)


_help_topics = []
_help_usage = None


def populate_help_topics(help_parser):
    # populate help topics:
    _my_dir = os.path.dirname(os.path.realpath(__file__))
    folder = os.path.join(_my_dir, "help")

    contents = sorted(os.listdir(folder))
    for file_name in contents:
        if file_name.endswith(".html"):
            _help_topics.append(os.path.splitext(file_name)[0])

    string_buffer = StringIO()
    help_parser.print_usage(string_buffer)
    global _help_usage
    _help_usage = string_buffer.getvalue()
    string_buffer.close()


@sentry.transaction
def help(topic=None, **kwargs):
    if topic and topic in _help_topics:
        my_dir = os.path.dirname(os.path.realpath(__file__))
        filepath = os.path.join(my_dir, "help", topic + ".html")
        filepath.replace(os.path.sep, "/")
        webbrowser.open_new_tab("file:///" + filepath)
    else:
        print(_help_usage)
        print("Available TOPICs are:\n")
        for item in _help_topics:
            print(item)
        print("")


def link(link_path: str, target_path: str):
    link_path_obj = pathlib.Path(link_path).absolute()  # this ensures the path is absolute
    del link_path  # let's make sure we never reference this thing again
    link_path_str = str(link_path_obj)
    link_parent_obj = link_path_obj.parent

    if not link_parent_obj.exists():
        # A very peculiar case to handle here (PACKMAN-27 in Sentry) - the parent folder could be
        # a dead link. This is catastrophic so we remove that broken link (if it exists)
        # In Python 3.12 we will be able to use follow_symlinks in the exists call.
        if linkmodule.is_link(str(link_parent_obj)):
            logger.info(f"Removing broken link at '{link_parent_obj}' ...")
            link_parent_obj.unlink()
        logger.info(f"Creating parent path '{link_parent_obj}' for linking ...")
        # To handle race condition exist_ok is set
        link_parent_obj.mkdir(parents=True, exist_ok=True)
    logger.info(f"Linking path '{link_path_str}' => '{target_path}'")
    linkmodule.create_link(link_path_str, str(target_path))


@sentry.transaction
def link_cmd(link_path, target_path, **kwargs):
    link(link_path, target_path)


def unlink(path: str):
    linkmodule.destroy_link(path)


@sentry.transaction
def unlink_cmd(path, **kwargs):
    unlink(path)


@sentry.transaction
def update_cmd(version=None, force=False, auto_yes=False, major=False, reinstall=False, **kwargs):
    install_path = os.environ[config.ENVIRONMENT_VARIABLE_FOR_INSTALL_PATH]
    install_path = os.path.normpath(install_path)
    if not version:
        if reinstall:
            version = packman.version.PRODUCT_VERSION
        else:
            major_versions = updater.get_major_versions_of_interest()
            if major:
                version = updater.fetch_last_known_good_version(major_versions[-1])
            else:
                if len(major_versions) > 1:
                    # Need to inform user that there is a new major available and encourage upgrade
                    print(
                        "The following newer major versions are available: "
                        f"{','.join(str(x) for x in major_versions[1:])}"
                    )
                    print(
                        "Upgrading to a newer major version can be done by specifying the major number "
                        "or using --major option."
                    )
                    print(f"For example: packman update {major_versions[-1]}")
                version = updater.fetch_last_known_good_version(major_versions[0])
            if not auto_yes:
                while True:
                    try:
                        res = input(
                            "Do you want to update packman at '%s' to version %s [Y/n]: "
                            % (install_path, version)
                        )
                    except EOFError:
                        # user wants to abort
                        print("Update aborted.")
                        return
                    if res.lower() in ["n", "no"]:
                        print("Update aborted.")
                        return
                    if res.lower() in ["", "y", "yes"]:
                        break
    else:
        major_version = version.split(".")[0]
        if version == major_version:  # a whole number was provided, need to resolve via label
            version = updater.fetch_last_known_good_version(version)

    # test target version vs current version
    if version == packman.version.PRODUCT_VERSION:
        if not reinstall:
            print(
                f"Version is already {version}. To reinstall same version, "
                "specify 'reinstall' option."
            )
            return

    updater.update(version, install_path, force)


@sentry.transaction
def mirror_cmd(project_path, target_remote, platforms=None, auto_yes=False, **kwargs):
    mirror.mirror(project_path, target_remote, platforms, auto_yes)


@sentry.transaction
def version_cmd(**kwargs):
    print("packman", PACKMAN_VERSION)


@sentry.transaction
def license_cmd(**kwargs):
    print(license.get_license())


@sentry.transaction
def init_cmd(**kwargs):
    pass  # intentionally do nothing


@sentry.transaction
def freeze_cmd(
    project_path: str,
    output_path: Optional[str] = None,
    include_names: Optional[Iterable[str]] = None,
    exclude_names: Optional[Iterable[str]] = None,
    platforms: Optional[Iterable[str]] = None,
    write_absolute_paths: Optional[bool] = False,
    **kwargs,
):
    if not output_path:
        output_path = project_path
    freeze.freeze_file(
        project_path, output_path, include_names, exclude_names, platforms, not write_absolute_paths
    )


@sentry.transaction
def stats_cmd(**kwargs):
    if "TEAMCITY_VERSION" in os.environ:
        message_fmt = "##teamcity[buildStatisticValue key='{stage_name}: {event_name} ({key})' value='{value}']"
    else:
        message_fmt = "{stage_name}: {event_name} ({key}): {value}"
    ret = stats.read()
    for stage_name, stage in ret.items():
        for event_name, event_info in stage.items():
            for k, v in event_info.items():
                v = round(v, 2)
                print(
                    message_fmt.format(stage_name=stage_name, event_name=event_name, key=k, value=v)
                )


@sentry.transaction
def copy_cmd(from_filename, to_filename, remotes=None, **kwargs):
    if not remotes:
        remotes = config.get_remote_names_from_config_files()
        if not remotes:
            raise errors.PackmanError(
                "No remote provided and no default remote set in configuration files."
            )
    for remote_name in remotes:
        print(f"Copying '{from_filename}' to '{to_filename}' on remote '{remote_name}' ...")
        duplicate.copy(remote_name, from_filename, to_filename)


def tag_file(
    filename: str, remote_name: str, tags: Mapping[str, str] = {}, remove_existing: bool = False
):
    """
    Tags the file `filename` on remote named `remote_name` (using transport supporting tag action)
    with the tags specified in `tags`. If `remove_existing` is True all previously existing tags are
    removed - otherwise we keep tags that are not updated by `tags`. Note that passing an empty
    `tags` mapping with `remove_existing` set to True is valid and removes all tags from the file.
    """
    remote_names, remote_configs = get_remote_names_and_configs([remote_name], None)
    if not remote_names:
        raise errors.PackmanError(
            f"Unable to resolve remote name '{remote_name}' to a configuration in the environment"
        )
    remote_config = get_remote_config_from_name(remote_names[0], remote_configs)
    tag.tag_file_on_remote(filename, remote_config, tags, remove_existing)


def tag_package(
    base_name: str,
    version: str,
    remote_name: str,
    tags: Mapping[str, str] = {},
    remove_existing: bool = False,
):
    """
    Tags the package with name `base_name` at version `version` on remote named `remote_name`
    (using transport supporting tag action) with the tags specified in `tags`. If `remove_existing`
    is True all previously existing tags are removed - otherwise we keep tags that are not updated
    by `tags`. Note that passing an empty `tags` mapping with `remove_existing` set to True is valid
    and removes all tags from the file.
    """
    remote_names, remote_configs = get_remote_names_and_configs([remote_name], None)
    if not remote_names:
        raise errors.PackmanError(
            f"Unable to resolve remote name '{remote_name}' to a configuration in the environment"
        )
    remote_config = get_remote_config_from_name(remote_names[0], remote_configs)
    tag.tag_package_on_remote(base_name, version, remote_config, tags, remove_existing)


@sentry.transaction
def tag_cmd(
    name: str,
    tags: Mapping[str, str] = {},
    remotes: Iterable[str] = None,
    delete: bool = False,
    version: str = None,
    **kwargs,
):
    remote_names, remote_configs = get_remote_names_and_configs(remotes, None)
    raise_if_remote_names_empty(remote_names)
    for remote_name in remote_names:
        remote_config = get_remote_config_from_name(remote_name, remote_configs)
        if version:
            tag.tag_package_on_remote(name, version, remote_config, tags, delete)
        else:
            tag.tag_file_on_remote(name, remote_config, tags, delete)


class KeyValueAppendAction(argparse.Action):
    """
    argparse action to split an argument in a KEY=VALUE form
    on the first = and insert into a dictionary.
    """

    def __call__(self, parser, args, values, option_string=None):
        assert len(values) == 1
        try:
            (k, v) = values[0].split("=", 2)
        except ValueError as ex:
            raise argparse.ArgumentError(
                self, f'Could not parse argument "{values[0]}" - must be in key=value format'
            )
        d = getattr(args, self.dest)
        if d is None:
            d = {}
            setattr(args, self.dest, d)
        d[k] = v


def main(argv):
    epilog = (
        "Get help on each command by executing the command with the help option. Like \n"
        "this for the publish command:\n"
        "  packman publish -h"
    )
    desc = (
        f"packman {PACKMAN_VERSION} Copyright (c) 2015-{packman.version.PRODUCT_YEAR} NVIDIA is a utility for managing external\n"
        "dependencies. This software utilizes Boto3 library for AWS S3 support and 7za executable\n"
        "for compression support. Use license command to learn more."
    )

    # create global options parser
    global_option_parser = argparse.ArgumentParser(add_help=False)
    group = global_option_parser.add_mutually_exclusive_group()
    group.add_argument("-v", "--verbose", action="store_true", help="increase output verbosity")
    group.add_argument(
        "-q", "--quiet", action="store_true", help="no output except for error messages"
    )
    group.add_argument("-s", "--silent", action="store_true", help="silence all output")
    # the following option is only used by wrapper shell scripts to marshall environment variables from packman so we
    # suppress help for it:
    global_option_parser.add_argument("--var-path", dest="var_path", help=argparse.SUPPRESS)

    # create remotes option parser
    remote_option_parser = argparse.ArgumentParser(add_help=False)

    remote_option_help = (
        "name of remote server for packages - repeat option to specify multiple remotes "
    )
    remotes_cascade = config.get_remote_names_from_config_files()
    if remotes_cascade:
        remote_option_help += (
            " (this option overrides default environment configuration of '%s' and project file "
            "setting, if provided)" % " ".join(remotes_cascade)
        )
    remote_option_parser.add_argument(
        "-r", "--remote", dest="remotes", metavar="REMOTE", action="append", help=remote_option_help
    )

    # create project-path option parser
    project_file_option_parser = argparse.ArgumentParser(add_help=False)
    project_file_option_parser.add_argument(
        "-pf",
        "--project-file",
        dest="project_path",
        metavar="PROJECT_FILE",
        help="Path to project file for list of remotes and remote configurations",
    )

    # create force upload option parser
    force_option_parser = argparse.ArgumentParser(add_help=False)
    force_option_help = "force overwrite of package even if same named package already exists"
    force_option_parser.add_argument("-f", "--force", action="store_true", help=force_option_help)

    # create make-public option parser
    make_public_option_parser = argparse.ArgumentParser(add_help=False)
    make_public_option_help = (
        "make the file accessible publicly on the remote storage - if the remote storage "
        "doesn't support this feature an error will be raised."
    )
    make_public_option_parser.add_argument(
        "-mp", "--make-public", action="store_true", help=make_public_option_help
    )

    # create yes option parser
    yes_option_parser = argparse.ArgumentParser(add_help=False)
    yes_option_help = (
        "automatically answer yes to all interactive questions, making the command non-interactive"
    )
    yes_option_parser.add_argument(
        "-y", "--yes", dest="auto_yes", action="store_true", help=yes_option_help
    )

    # create top-level parser
    parser = argparse.ArgumentParser(
        prog="packman",
        description=desc,
        epilog=epilog,
        formatter_class=argparse.RawDescriptionHelpFormatter,
        add_help=False,
    )
    parser.add_argument("--version", action="version", version="%(prog)s " + PACKMAN_VERSION)
    parser.add_argument(
        "-h",
        "--help",
        action="help",
        help="show this help message and exit - use help *command* for " "detailed help",
    )

    subparsers = parser.add_subparsers(help="COMMAND FOR PACKMAN TO EXECUTE")

    # create parser for 'cache' command
    parser_cache = subparsers.add_parser(
        "cache",
        parents=[global_option_parser],
        help="analyze and report on packages cache (will be phased out, prefer report command)",
    )
    parser_cache.set_defaults(func=cache.report_cmd)

    # create parser for 'copy' command
    parser_copy = subparsers.add_parser(
        "copy", parents=[global_option_parser, remote_option_parser], help="copy files on a remote"
    )
    parser_copy.add_argument("from_filename", metavar="FROM_FILENAME", help="file to copy from")
    parser_copy.add_argument("to_filename", metavar="TO_FILENAME", help="new file name to copy to")
    parser_copy.set_defaults(func=copy_cmd)

    # create parser for 'freeze' command
    parser_freeze = subparsers.add_parser(
        "freeze",
        parents=[global_option_parser],
        help="writes out a project file with resolved labels",
    )
    parser_freeze.add_argument(
        "-e",
        "--exclude-name",
        dest="exclude_names",
        metavar="EXCLUDE_NAME",
        action="append",
        help="dependency named EXCLUDE_NAME will be excluded from freezing "
        "- repeat option for multiple dependencies to exclude",
    )
    parser_freeze.add_argument(
        "-i",
        "--include-name",
        dest="include_names",
        metavar="INCLUDE_NAME",
        action="append",
        help="only dependency named INCLUDE_NAME will be included in freezing "
        "- repeat option for multiple dependencies to freeze",
    )
    parser_freeze.add_argument(
        "-p",
        "--platform",
        dest="platforms",
        action="append",
        help="platform to freeze dependencies for (default is all platforms) "
        "- repeat option for multiple platforms to freeze",
    )
    parser_freeze.add_argument(
        "-a",
        "--absolute",
        dest="write_absolute_paths",
        action="store_true",
        help="write all paths as absolute, default is relative to output file",
    )
    parser_freeze.add_argument(
        "project_path",
        metavar="PROJECT_FILE",
        help="path to a "
        "project file (xml) that describe dependencies to fetch if missing - if a "
        "PROJECT_PATH.user file is found it will be processed as well (use this to override "
        "dependencies locally)",
    )
    parser_freeze.add_argument(
        "output_path",
        metavar="OUTPUT_FILE",
        nargs="?",
        help="path for frozen output file (xml), leave this out to overwrite the original input file",
    )

    parser_freeze.set_defaults(func=freeze_cmd)

    # create parser for 'get' command
    parser_get = subparsers.add_parser(
        "get", parents=[global_option_parser], help="download file from URL"
    )
    parser_get.add_argument(
        "url",
        metavar="SOURCE_URL",
        help="http(s) address of file to download, will be percent encoded if needed",
    )
    parser_get.add_argument(
        "target_path", metavar="TARGET_PATH", help="file path to store downloaded file"
    )
    parser_get.set_defaults(func=get.get_cmd)

    # create parser for 'hash' command
    parser_hash = subparsers.add_parser(
        "hash",
        parents=[global_option_parser],
        help="returns the SHA-1 hash of given folder or file",
    )
    parser_hash.add_argument(
        "path", metavar="PATH", help="path to filename or folder to generate SHA-1 for"
    )
    parser_hash.set_defaults(func=hash_cmd)

    # create parser for 'help' command
    parser_help = subparsers.add_parser(
        "help", parents=[global_option_parser], help="display detailed help in web browser"
    )
    parser_help.add_argument(
        "topic",
        metavar="TOPIC",
        nargs="?",
        help="command or subject to display help on in default web browser - leave empty to get "
        "full list of all topics available",
    )
    parser_help.set_defaults(func=help)
    populate_help_topics(parser_help)

    # create parser for 'init' command
    parser_init = subparsers.add_parser(
        "init", parents=[global_option_parser], help="a no-op, initializes packman then exits"
    )
    parser_init.set_defaults(func=init_cmd)

    # create parser for 'install' command
    parser_install = subparsers.add_parser(
        "install",
        parents=[global_option_parser, remote_option_parser, project_file_option_parser],
        help="install a package if missing from local storage",
    )
    parser_install.add_argument(
        "name",
        metavar="NAME",
        help="name of package or label (case sensitive) - excluding path, version and extension",
    )
    parser_install.add_argument(
        "package_version",
        metavar="VERSION",
        help="version of package (case sensitive); the presence or absence of this argument determines how "
        "'NAME' is treated - if 'VERSION' is present, then 'NAME' is assumed to be a package, and if it "
        "is missing, 'NAME' is assumed to be a label.",
        nargs="?",
        default=None,
    )
    parser_install.add_argument(
        "-l",
        "--link-path",
        dest="link_path",
        metavar="LINK_PATH",
        help="dependency will be linked from LINK_PATH in the file system (can be specified "
        "relative to current working directory)",
    )
    parser_install.add_argument(
        "-c",
        "--cacheExpiration",
        dest="cache_expiration",
        metavar="CACHE_EXPIRATION",
        default=300,
        help="set the age limit (in seconds) for local labels before they are ignored ",
    )
    parser_install.set_defaults(func=install_cmd)

    # create parser for 'license' command
    parser_version = subparsers.add_parser(
        "license", parents=[global_option_parser], help="show program's license"
    )
    parser_version.set_defaults(func=license_cmd)

    # create parser for 'link' command
    parser_link = subparsers.add_parser(
        "link", parents=[global_option_parser], help="creates a folder that links to another folder"
    )
    parser_link.add_argument("link_path", metavar="LINK_PATH", help="path to link folder to create")
    parser_link.add_argument("target_path", metavar="TARGET_PATH", help="path to target folder")
    parser_link.set_defaults(func=link_cmd)

    # create parser for 'list' command
    parser_list = subparsers.add_parser(
        "list",
        parents=[global_option_parser, remote_option_parser, project_file_option_parser],
        help="Show a list of available package (and label) names on the remote server",
    )
    parser_list.add_argument(
        "-c",
        "--case-sensitive",
        dest="case_sensitive",
        default=True,
        action="store_true",
        help="Match provided PREFIX using case sensitive comparison (default is case sensitive)",
    )
    parser_list.add_argument(
        "-i",
        "--insensitive",
        dest="case_sensitive",
        default=True,
        action="store_false",
        help="Match provided PREFIX using case insensitive comparison (default is case sensitive)",
    )
    parser_list.add_argument(
        "-l",
        "--labels",
        dest="list_labels",
        default=False,
        action="store_true",
        help="Include labels in the listing",
    )
    parser_list.add_argument(
        "-st",
        "--sort-by-time",
        dest="sort",
        default=SORT_BY_NAME,
        action="store_const",
        const=SORT_BY_MODIFICATION_TIME,
        help="Sort the packages by time (recently modified first) instead of name",
    )
    parser_list.add_argument(
        "package_name",
        metavar="PREFIX",
        nargs="?",
        default="",
        help="prefix to search for (default comparison is case insensitive); leave out to get full listing",
    )
    parser_list.set_defaults(func=list_cmd)

    # create parser for 'mirror' command
    parser_mirror = subparsers.add_parser(
        "mirror",
        parents=[global_option_parser, yes_option_parser],
        help="mirrors packages to a remote",
    )
    parser_mirror.add_argument(
        "project_path",
        metavar="PROJECT_FILE",
        help="path to a project file (xml) with dependencies to mirror",
    )
    parser_mirror.add_argument(
        "target_remote",
        metavar="REMOTE_NAME",
        help="name of target remote for mirroring; must have write access to it",
    )
    parser_mirror.add_argument(
        "-p",
        "--platform",
        dest="platforms",
        metavar="PLATFORM",
        action="append",
        help="process the project file for PLATFORM "
        "- repeat option to process multiple platforms at once",
    )
    parser_mirror.set_defaults(func=mirror_cmd)

    # create name option parser
    name_option_parser = argparse.ArgumentParser(add_help=False)
    name_option_parser.add_argument(
        "-n",
        "--name",
        help="package will be named NAME (do not provide file extension) - default is to "
        "use name of parent folder of INPUT_FOLDER combined with the name of the "
        "INPUT_FOLDER, separated by '@' symbol. Use this format of "
        "base_name@version_name if the package is to be used with packman",
    )
    # create parser for 'pack' command
    parser_pack = subparsers.add_parser(
        "pack",
        parents=[global_option_parser, name_option_parser],
        help="pack a folder into a package",
    )
    parser_pack.add_argument(
        "input_folder", metavar="INPUT_FOLDER", help="path to folder that will be packaged"
    )
    parser_pack.add_argument(
        "-o",
        "--output-folder",
        help="path to output folder for package - default is parent folder of INPUT_FOLDER",
    )
    parser_pack.add_argument(
        "-z",
        "--zip",
        dest="container",
        default="7z",
        action="store_const",
        const="zip",
        help="select zip container - default is 7z (will be deprecated for -c)",
    )
    choices = ["7z"]
    for x in archivetar.SUPPORTED_FORMATS:
        choices.append(x[1:])
    choices.append("zip")
    parser_pack.add_argument(
        "-c",
        "--container",
        dest="container",
        default="7z",
        choices=choices,
        help="select package container - default is 7z",
    )
    parser_pack.add_argument(
        "-l",
        "--links",
        dest="store_links",
        action="store_true",
        help="store symbolic links as links - default is convert to files/directories",
    )
    parser_pack.add_argument(
        "-p",
        "--passphrase",
        type=str,
        help="encrypt package using the provided passphrase (requires 7z container)",
    )
    parser_pack.set_defaults(func=pack_cmd)

    # create parser for 'prune' command
    parser_prune = subparsers.add_parser(
        "prune",
        parents=[global_option_parser],
        help="prune packages that are over the limit specified",
    )
    parser_prune.add_argument(
        "-l",
        "--limit-type",
        choices=["age", "count"],
        default="age",
        help="Remove package versions that are over limit in terms of 'age' (in days) or 'count' "
        "(in number of versions) - using LRU algorithm (default is 'age')",
    )
    parser_prune.add_argument(
        "-pf",
        "--project-file",
        dest="project_path",
        metavar="PROJECT_FILE",
        help="Path to project file that contains packages to evaluate for pruning",
    )
    parser_prune.add_argument(
        "-p", "--platform", help="platform for processing PROJECT_FILE - default is no platform"
    )
    parser_prune.add_argument(
        "-n",
        "--name",
        dest="package_names",
        metavar="PACKAGE_NAME",
        action="append",
        help="Only evaluate package PACKAGE_NAME for pruning "
        "- repeat option to evaluate multiple package names.",
    )

    parser_prune.add_argument(
        "-d",
        "--dry-run",
        dest="dry_run",
        action="store_true",
        help="provide a summary of actions that would be taken but take none",
    )
    parser_prune.add_argument(
        "limit",
        metavar="LIMIT",
        type=float,
        help="the limit (can be fractional) that package must be under to remain in the cache",
    )
    parser_prune.set_defaults(func=cache.prune_cmd)

    # create parser for 'publish' command
    parser_publish = subparsers.add_parser(
        "publish",
        parents=[
            global_option_parser,
            name_option_parser,
            remote_option_parser,
            project_file_option_parser,
            force_option_parser,
            make_public_option_parser,
        ],
        help="a convenience command that performs pack and then push",
    )
    parser_publish.add_argument(
        "-p",
        "--passphrase",
        type=str,
        help="encrypt package using the provided passphrase (requires 7z container)",
    )

    parser_publish.add_argument(
        "input_folder",
        metavar="INPUT_FOLDER",
        help="path to folder that will packaged and then pushed",
    )
    parser_publish.set_defaults(func=publish)

    # create parser for 'pull' command
    parser_pull = subparsers.add_parser(
        "pull",
        parents=[global_option_parser, remote_option_parser],
        help="process dependencies and pull them if needed",
    )
    parser_pull.add_argument(
        "project_path",
        metavar="PROJECT_FILE",
        help="path to a "
        "project file (xml) that describe dependencies to fetch if missing - if a "
        "PROJECT_PATH.user file is found it will be processed as well (use this to override "
        "dependencies locally)",
    )
    parser_pull.add_argument(
        "-p", "--platform", help="platform to pull dependencies for - default is no platform"
    )
    parser_pull.add_argument(
        "-t",
        "--token",
        dest="tokens",
        metavar="KEY=VALUE",
        nargs=1,
        action=KeyValueAppendAction,
        help="Add token definition - repeat option to define multiple tokens",
    )
    parser_pull.add_argument(
        "-e",
        "--exclude-tag",
        dest="exclude_tags",
        metavar="EXCLUDE_TAG",
        action="append",
        help="dependencies with EXCLUDE_TAG in 'tags' attribute will be excluded from processing "
        "- repeat option for multiple tags to exclude",
    )
    parser_pull.add_argument(
        "-i",
        "--include-tag",
        dest="include_tags",
        metavar="INCLUDE_TAG",
        action="append",
        help="dependencies with INCLUDE_TAG in 'tags' attribute will be included in processing "
        "- repeat option for multiple tags to include",
    )
    parser_pull.add_argument(
        "-o",
        "--omit-copy-and-link",
        dest="copy_and_link",
        action="store_false",
        help="omit copy operation according to copyPath or link creation according to linkPath",
    )
    parser_pull.set_defaults(func=pull_cmd)

    # create parser for 'push' command
    parser_push = subparsers.add_parser(
        "push",
        parents=[
            global_option_parser,
            remote_option_parser,
            project_file_option_parser,
            force_option_parser,
            make_public_option_parser,
        ],
        help="push package to remote storage",
    )
    parser_push.add_argument(
        "path", metavar="PATH", help="path to zipped package or label to push to remote " "storage"
    )
    parser_push.add_argument(
        "-p",
        "--passphrase",
        type=str,
        help="Store the provided password for the package (using transport with action 'set-pass')",
    )
    parser_push.add_argument(
        "-rp",
        "--remote-path",
        help="path to folder where package will be stored on remote " "(default is root)",
    )
    parser_push.set_defaults(func=push)

    # create parser for 'remotes' command
    parser_remotes = subparsers.add_parser(
        "remotes",
        parents=[global_option_parser],
        help="List remote servers that have been configured in the environment",
    )
    parser_remotes.set_defaults(func=remotes)

    # create parser for 'report' command
    parser_report = subparsers.add_parser(
        "report", parents=[global_option_parser], help="analyze and report on packages cache"
    )
    parser_report.set_defaults(func=cache.report_cmd)

    # create parser for 'resolve' command
    parser_resolve = subparsers.add_parser(
        "resolve",
        parents=[global_option_parser, remote_option_parser, project_file_option_parser],
        help="resolve the location of a package, locally and remotely",
    )
    parser_resolve.add_argument(
        "-e",
        "--exclude",
        dest="exclude",
        metavar="EXCLUDE_LOCATION",
        help="Can either be set to 'remote' or 'local' - command will skip resolving for the location specified",
    )
    parser_resolve.add_argument(
        "name",
        metavar="NAME",
        help="name of package or label (case sensitive) - excluding path, version and extension",
    )
    parser_resolve.add_argument(
        "package_version",
        metavar="VERSION",
        help="version of package (case sensitive); if 'VERSION' is present, then 'NAME' is assumed "
        "to be the package base name. If 'VERSION' is not provided, 'NAME' is first tried as a label name and if "
        "that fails 'NAME' is used as the full package name (without extension)",
        nargs="?",
        default=None,
    )
    parser_resolve.set_defaults(func=resolve.resolve_cmd)

    # create parser for 'stats' command
    parser_stats = subparsers.add_parser(
        "stats", parents=[global_option_parser], help="display statistics"
    )
    parser_stats.set_defaults(func=stats_cmd)

    # create parser for 'tag' command
    parser_tag = subparsers.add_parser(
        "tag",
        parents=[global_option_parser, remote_option_parser],
        help="tag a file or package on remote server(s)",
    )
    parser_tag.add_argument(
        "name",
        metavar="NAME",
        help="base name of package or complete file name with extension (case sensitive)",
    )
    parser_tag.add_argument(
        "version",
        metavar="VERSION",
        help="version of package (case sensitive) - if 'VERSION' is provided, then 'NAME' must "
        "be a package base name but if `VERSION` is missing, 'NAME' must be a complete filename.",
        nargs="?",
        default=None,
    )
    parser_tag.add_argument(
        "-t",
        "--tag",
        dest="tags",
        metavar="KEY=VALUE",
        nargs=1,
        default={},
        action=KeyValueAppendAction,
        help="Add tags - repeat option to define multiple tags",
    )
    parser_tag.add_argument("-d", "--delete", action="store_true", help="delete preexisting tags")
    parser_tag.set_defaults(func=tag_cmd)

    # create parser for 'unlink' command
    parser_unlink = subparsers.add_parser(
        "unlink", parents=[global_option_parser], help="removes a linked folder"
    )
    parser_unlink.add_argument("path", metavar="PATH", help="path to linked folder")
    parser_unlink.set_defaults(func=unlink_cmd)

    # create parser for 'update' command
    parser_update = subparsers.add_parser(
        "update",
        parents=[global_option_parser, yes_option_parser],
        help="updates packman to a new version",
    )
    parser_update.add_argument(
        "-f", "--force", action="store_true", help="overwrite read-only files during update"
    )
    parser_update.add_argument(
        "-m", "--major", action="store_true", help="update across major version boundaries"
    )
    parser_update.add_argument(
        "-r", "--reinstall", action="store_true", help="reinstall existing version"
    )
    parser_update.add_argument(
        "version",
        metavar="VERSION",
        nargs="?",
        help="packman version number - leave out to upgrade to latest (within major or beyond if --major)",
    )
    parser_update.set_defaults(func=update_cmd)

    # create parser for 'verify' command
    parser_verify = subparsers.add_parser(
        "verify",
        parents=[global_option_parser, remote_option_parser],
        help="verify that dependencies are available locally and remotely",
    )
    parser_verify.add_argument(
        "project_path",
        metavar="PROJECT_FILE",
        help="path to a project file (xml) that describe dependencies to verify",
    )
    parser_verify.add_argument(
        "-p", "--platform", help="platform to verify dependencies for - default none"
    )
    parser_verify.add_argument(
        "-t",
        "--token",
        dest="tokens",
        metavar="KEY=VALUE",
        nargs=1,
        action=KeyValueAppendAction,
        help="Add token definition - repeat option to define multiple tokens",
    )
    parser_verify.add_argument(
        "-e",
        "--exclude-tag",
        dest="exclude_tags",
        metavar="EXCLUDE_TAG",
        action="append",
        help="dependencies with EXCLUDE_TAG in 'tags' attribute will be excluded from processing "
        "- repeat option for multiple tags to exclude",
    )
    parser_verify.add_argument(
        "-i",
        "--include-tag",
        dest="include_tags",
        metavar="INCLUDE_TAG",
        action="append",
        help="dependencies with INCLUDE_TAG in 'tags' attribute will be included in processing "
        "- repeat option for multiple tags to include",
    )
    parser_verify.add_argument(
        "-tg",
        "--tag",
        dest="tags",
        metavar="KEY=VALUE",
        nargs=1,
        default={},
        action=KeyValueAppendAction,
        help="File tag (key-value pair) that package on remote must have - "
        "repeat option to require multiple tags",
    )
    parser_verify.add_argument(
        "-el",
        "--exclude-local",
        dest="exclude_local",
        action="store_true",
        help="exclude local packages from verification",
    )
    parser_verify.add_argument(
        "-er",
        "--exclude-remote",
        dest="exclude_remote",
        action="store_true",
        help="exclude remote packages from verification",
    )
    parser_verify.set_defaults(func=verify_cmd)

    # create parser for 'version' command
    parser_version = subparsers.add_parser(
        "version", parents=[global_option_parser], help="show program's version number"
    )
    parser_version.set_defaults(func=version_cmd)

    # create parser for 'project' command
    parser_project = subparsers.add_parser(
        "project",
        description=DEPRECATION_DESC,
        help="create and update project files (will be DEPRECATED soon)",
    )
    project_subparsers = parser_project.add_subparsers(help="COMMAND FOR PROJECT FILE MODIFICATION")

    project_file_parser = argparse.ArgumentParser(add_help=False)
    project_file_parser.add_argument(
        "project_file_path", metavar="PROJECT_FILE", help="path to project file (xml) " "to create"
    )
    dependency_name_parser = argparse.ArgumentParser(add_help=False)
    dependency_name_parser.add_argument(
        "dependency_name", metavar="DEPENDENCY_NAME", help="name of dependency"
    )

    # create parsers for subcommands of 'project'
    parser_create = project_subparsers.add_parser(
        "create",
        parents=[global_option_parser, project_file_parser],
        help="create project dependency file",
    )
    parser_create.set_defaults(func=project_create)

    platforms_parser = argparse.ArgumentParser(add_help=False)
    platforms_parser.add_argument(
        "-p",
        "--platform",
        dest="platforms",
        metavar="PLATFORM_NAME",
        action="append",
        help="platform to operate on - repeat option to specify multiple platforms "
        "(default is all platforms)",
    )

    parser_dependency_add = project_subparsers.add_parser(
        "dependency-add",
        parents=[global_option_parser, project_file_parser, dependency_name_parser],
        help="add dependency to project file",
    )
    parser_dependency_add.add_argument(
        "-l",
        "--link-path",
        dest="link_path",
        metavar="LINK_PATH",
        help="dependency will be linked from LINK_PATH in the file system (can be specified relative to "
        "PROJECT_FILE path)",
    )
    parser_dependency_add.add_argument(
        "-t",
        "--tag",
        dest="tags",
        metavar="TAG",
        action="append",
        help="dependency will include TAG in 'tags' attribute - repeat option to define multiple tags",
    )
    parser_dependency_add.add_argument(
        "-f", "--force", action="store_true", help="force overwrite of existing dependency element"
    )
    parser_dependency_add.set_defaults(func=project_dependency_add)
    parser_dependency_remove = project_subparsers.add_parser(
        "dependency-remove",
        parents=[global_option_parser, project_file_parser, dependency_name_parser],
        help="remove dependency from project file",
    )
    parser_dependency_remove.set_defaults(func=project_dependency_remove)

    args = parser.parse_args(argv)
    # Check for the case where no arguments are given and provide basic help and exit.
    if not argv:
        parser.print_help()
        parser.exit()

    auto_yes = False
    if not args.verbose and not args.quiet and not args.silent:
        try:
            value = os.environ[config.ENVIRONMENT_VARIABLE_FOR_VERBOSITY]
        except KeyError:
            pass
        else:
            verbosity = value.lower()
            setattr(args, verbosity, True)

    my_stdout = None
    my_stderr = None
    if args.verbose or hasattr(args, "debug"):
        set_verbosity_level(VERBOSITY_HIGH)
    elif args.quiet:
        set_verbosity_level(VERBOSITY_LOW)
        sys.stdout = my_stdout = open(os.devnull, "w")
        auto_yes = True
    elif args.silent:
        set_verbosity_level(VERBOSITY_NONE)
        sys.stdout = my_stdout = open(os.devnull, "w")
        sys.stderr = my_stderr = open(os.devnull, "w")
        auto_yes = True

    if auto_yes and hasattr(args, "auto_yes"):
        args.auto_yes = True

    config.read_configuration()
    # execute the appropriate command via the subparser func attribute that they set,
    # while passing the agrparse arguments
    ret = args.func(**vars(args))

    if my_stdout:
        my_stdout.close()

    if my_stderr:
        my_stderr.close()

    return ret


VERBOSITY_NONE = logging.CRITICAL
VERBOSITY_LOW = logging.ERROR
VERBOSITY_NORMAL = logging.WARNING
VERBOSITY_HIGH = logging.INFO


def set_verbosity_level(verbosity_level: int):
    """
    Sets the verbosity level of stdout/stderr output from packman
    :param int verbosity_level: Select between the VERBOSITY_ constants
    :return: None
    """
    logger.setLevel(verbosity_level)


def main_with_exception_handler(argv):
    try:
        main(argv)
    except Exception as exc:
        exit_code = 1
        if isinstance(exc, errors.PackmanError):
            logger.error(str(exc))
        elif isinstance(exc, RuntimeError):
            logger.error(str(exc))
        else:
            raise
        sys.exit(exit_code)
    else:
        sentry.sentry_sdk.flush()  # this silences the Sentry exit message


# Make sure configuration is read on module import (main reads it again for unit tests).
# This is put in place to deal with circular import of packman module (those need to be
# removed eventually but requires large refactor).
config.read_configuration()
