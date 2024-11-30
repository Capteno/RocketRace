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

import os
import tarfile
import shutil
import logging
import sys
import stat
from typing import List

from packman import utils
from packman import errors
from packman import version
from packman.transport import httptransport

logger = logging.getLogger("packman.updater")


def backup_and_remove_directory_entry(src_path_abs, dst_path_abs, force, undo_stack):
    if not os.path.exists(src_path_abs):
        return  # if the file has already been removed there is nothing to do here
    mode = os.stat(src_path_abs, follow_symlinks=False).st_mode
    if not os.access(src_path_abs, os.W_OK):
        if force:
            os.chmod(src_path_abs, mode | stat.S_IWRITE)
        else:
            logger.error("Process does not have permission to remove '%s'", src_path_abs)
            logger.error("Run this command with 'force' option to remove/replace read-only files")
            raise errors.PackmanError()  # message is generated in outer except block

    try:
        if os.path.isdir(src_path_abs):
            os.makedirs(dst_path_abs, exist_ok=True)
            # copy mode settings over
            os.chmod(dst_path_abs, mode)
            # create undo command:
            args = (src_path_abs, mode)
            undo_stack.append((os.chmod, args))
            # remove dir
            os.rmdir(src_path_abs)
            # create undo command:
            args = src_path_abs
            undo_stack.append((os.makedirs, args))
        else:
            target_dir = os.path.dirname(dst_path_abs)
            os.makedirs(target_dir, exist_ok=True)
            shutil.copy2(src_path_abs, dst_path_abs)
            os.remove(src_path_abs)
            args = (dst_path_abs, src_path_abs)
            undo_stack.append((shutil.copy2, args))
    except OSError as exc:
        logger.error("Failed to backup and remove path (%s)" % exc)
        raise


def update_from_src_to_dst(src_build_path, dst_build_path, installation_path, force=False):
    if not os.path.exists(src_build_path):
        raise errors.PackmanError("Path '%s' not found!" % build_path)
    if not os.path.exists(dst_build_path):
        raise errors.PackmanError("Path '%s' not found!" % dst_build_path)
    with utils.TemporaryDirectory() as temp_dir, tarfile.TarFile(src_build_path) as tar:
        entries = tar.getnames()
        try:
            sys.stdout.write("Making a backup .")
            # make a backup of each entry as we remove it
            backup_path = temp_dir
            undo_stack = []
            while entries:
                sys.stdout.write(".")
                sys.stdout.flush()
                path_rel = entries.pop()
                src_path_abs = os.path.join(installation_path, path_rel)
                dst_path_abs = os.path.join(backup_path, path_rel)
                backup_and_remove_directory_entry(src_path_abs, dst_path_abs, force, undo_stack)
            sys.stdout.write(" done!\n")
            sys.stdout.write("Extracting build to install folder ...")
            sys.stdout.flush()
            # now add the files that are to be added or replaced by just extracting the tarfile:
            try:
                with tarfile.open(dst_build_path) as tar:
                    tar.extractall(path=installation_path)
                sys.stdout.write(" done!\n")
            except Exception as exc:
                logger.error(
                    "Failed to extract build to installation location (%s)" % installation_path
                )
                raise

        except Exception as exc:
            sys.stdout.write("Rolling back the update ")
            while undo_stack:
                func, args = undo_stack.pop()
                func(*args)
                sys.stdout.write(".")
                sys.stdout.flush()
            sys.stdout.write(" done!\n")
            sys.stdout.flush()
            raise errors.PackmanError("Update operation failed")


def is_file_available(filename):
    remote_transport = httptransport.HttpTransport(
        "bootstrap.packman.nvidia.com/${name}", use_secure_http=True
    )
    id = remote_transport.get_download_id_for_file(filename)
    return id is not None


def fetch_file(filename, target_path):
    remote_transport = httptransport.HttpTransport(
        "bootstrap.packman.nvidia.com/${name}", use_secure_http=True
    )
    try:
        remote_transport.download_file(filename, target_path)
    except errors.PackmanErrorFileNotFound:
        raise errors.PackmanErrorFileNotFound(f"File '{filename}' not found on bootstrap server!")


def fetch_build(version, folder):
    build_filename = "packman-command@%s.tar" % version
    path = os.path.join(folder, build_filename)
    fetch_file(build_filename, path)
    return path


def get_major_versions_of_interest() -> List[int]:
    major_version = int(version.PRODUCT_VERSION.split(".")[0])
    versions = [major_version]
    while True:
        major_version += 1
        label_name = f"packman-command@{major_version}.last-known-good.txt"
        if not is_file_available(label_name):
            break
        versions.append(major_version)
    return versions


def fetch_last_known_good_version(version: int) -> str:
    with utils.TemporaryDirectory() as temp_dir:
        # get version from label - for our current version
        label_name = f"packman-command@{version}.last-known-good.txt"
        label_target_path = os.path.join(temp_dir, label_name)
        fetch_file(label_name, label_target_path)
        with open(label_target_path) as infile:
            build_filename = infile.read().strip()
        head = os.path.splitext(build_filename)[0]
        return head.split("@")[1]


def update(ver, install_path, force=False):
    with utils.TemporaryDirectory() as temp_dir:
        src_build_path = fetch_build(version.PRODUCT_VERSION, temp_dir)
        dst_build_path = fetch_build(ver, temp_dir)
        update_from_src_to_dst(src_build_path, dst_build_path, install_path, force)
    print(
        "packman (%s) updated successfully from version %s to version %s"
        % (install_path, version.PRODUCT_VERSION, ver)
    )
