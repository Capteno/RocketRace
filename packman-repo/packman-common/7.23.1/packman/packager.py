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

import os
import logging
import shutil
import stat
import pathlib
import datetime
from typing import Iterable, Tuple, Union, Dict, Optional, List, Sequence

from . import archive7z
from . import archivezip
from . import archivetar
from . import checksum
from . import utils
from . import errors
from . import config

logger = logging.getLogger("packman.packager")
RENAME_RETRY_COUNT = 100
RENAME_RETRY_DELAY = 0.1


def report_and_remove_if_exists(path: str):
    if os.path.exists(path):
        logger.warning(f"'{path}' already exists; removing ...")
        utils.remove_directory_item(path)


def create_package(
    package_input_dir: str,
    output_dir: str,
    output_package_name: str = None,
    container: str = "7z",
    store_links: bool = False,
    passphrase: str = None,
) -> str:
    """
    package_input_dir: Path to top-level folder for the unpacked package (usually version number folder)
    output_dir: The directory where the resulting package will be place
    output_package_name: Optionally specify package name (otherwise derived from package_input_dir and
                                    parent folder)
    container: Select between '7z', 'zip', 'tar', 'tar.gz', 'tar.bz2', and 'tar.xz'. This controls file
        format used for package and the compression.
    store_links: Capture symbolic links as links or convert them to copies of files and folders.
    passphrase: Encrypt package with passphrase (only supported for 7z container)

    Returns: The full path name of the output package
    """
    valid_containers = [x[1:] for x in archivetar.SUPPORTED_FORMATS]
    valid_containers.extend(["7z", "zip"])
    if container not in valid_containers:
        raise errors.PackmanError(
            f"Invalid container provided '{container}' - please select from [{' '.join(valid_containers)}]"
        )
    ext = "." + container
    if passphrase:
        if container != "7z":
            raise errors.PackmanError("Container must be '7z' when passphrase is provided")

    # First construct the base name
    if output_package_name:
        base_name = output_package_name
        # add extension if not provided
        if not base_name.lower().endswith(ext):
            base_name += ext
    else:
        head, version_name = os.path.split(os.path.abspath(package_input_dir))
        head, package_name = os.path.split(head)
        base_name = package_name + "@" + version_name + ext

    # Now construct full path:
    package_path = os.path.join(output_dir, base_name)

    report_and_remove_if_exists(package_path)

    logger.info("Creating package %s ..." % base_name)
    if container == "7z":
        archive7z.make_archive_from_folder(
            package_input_dir, package_path, store_modification_time=False, passphrase=passphrase
        )
    elif container == "zip":
        archivezip.make_archive_from_folder(
            package_input_dir, package_path, store_links=store_links
        )
    else:
        archivetar.make_archive_from_folder(
            package_input_dir, package_path, store_links=store_links
        )
    return package_path


def create_package_from_file_list(
    iterable_file_list: Iterable[Tuple[str, str]], package_path: str
) -> str:
    """
    Creates a package at 'package_path' containing the files specified in 'file_list' according to the relative path
    structure specified in 'file_list'.
    NOTE: use create_file_list_from_pattern to generate the 'file_list' from unix style glob pattern
    :param iterable iterable_file_list: An iterable where each entry is a tuple of (full_path, relative_path) where
      full_path is the location on the file system and relative_path is the location in the resulting package file
    :param package_path: Full path to the resulting package (preferably without .zip extension)
    :return: The full path name of the output package
    :rtype: str
    """
    head, base_name = os.path.split(os.path.abspath(package_path))
    report_and_remove_if_exists(package_path)

    logger.info("Creating package %s ..." % base_name)
    archivezip.make_archive_from_file_list(package_path, iterable_file_list)
    return package_path


STATUS_INSTALLED = 0
STATUS_CORRUPT = 1
STATUS_MISSING = 2

_PACKMAN_SHA1_FILE_NAME = ".packman.sha1"
_PACKMAN_REDIRECT_FILE_NAME = ".packman.redirect"
_SANDBOX_PREFIX = ".SB."


def _get_redirect_path(expected_path: str) -> Optional[str]:
    redirect_file_path = os.path.join(expected_path, _PACKMAN_REDIRECT_FILE_NAME)
    if os.path.exists(redirect_file_path):
        with open(redirect_file_path, "rt", encoding="utf8") as in_file:
            return in_file.read().strip()
    return None


def create_redirect_path(start_dir_path: str) -> str:
    count = 0
    while True:
        count += 1
        candidate_path = start_dir_path + f"+c{count}"
        if not os.path.exists(candidate_path):
            return candidate_path


def redirect_package(expected_path: str, actual_path: str):
    """`expected_path` must exist, `actual_path` is where the incorrupt package resides
    """
    redirect_file_path = os.path.join(expected_path, _PACKMAN_REDIRECT_FILE_NAME)
    # Need to guard against write lock from another process - use try and wait, with timeout
    # This will only be a problem on Windows
    with open(redirect_file_path, "wt", encoding="utf8") as out_file:
        out_file.write(actual_path)


def _get_package_install_info_in_packages_root(base_name: str, version: str) -> Tuple[int, str]:
    """
    Returns Status of package and install path
    :param str base_name: package base name
    :param str version: package version
    :return (int, str): A STATUS_INSTALLED if package is installed, a STATUS_CORRUPT is returned if determined to be
        corrupt, and a STATUS_MISSING is returned if the package is missing. Secondly the install path is returned
    """
    package_rel_path = os.path.join(base_name, version)
    cache_path = config.get_repo_dir()
    cache_sha1_path = os.path.join(cache_path, "chk")
    package_sha1_path = os.path.join(cache_sha1_path, package_rel_path)
    status = STATUS_INSTALLED
    path = package_sha1_path
    if os.path.exists(package_sha1_path):
        file_sha1_path = os.path.join(package_sha1_path, _PACKMAN_SHA1_FILE_NAME)
        if not os.path.exists(file_sha1_path):
            file_sha1_path = None
            redirect_path = _get_redirect_path(package_sha1_path)
            if redirect_path:
                file_sha1_path = os.path.join(redirect_path, _PACKMAN_SHA1_FILE_NAME)
                if os.path.exists(file_sha1_path):
                    path = redirect_path
                else:
                    file_sha1_path = None
        if file_sha1_path:
            try:
                # Favor this approach because it doesn't have race issues (PACKMAN-1X in Sentry)
                utils.set_modification_time(file_sha1_path, datetime.datetime.now())
            except PermissionError:
                # On Linux set mod time will fail unless this process is the owner; so try this:
                try:
                    with open(file_sha1_path, "w"):
                        # Indirectly update modification time to now by truncating the file.
                        pass
                except PermissionError:
                    # we give up, the file is either already getting updated by another process
                    # or there is no hope to modify this file
                    pass
        else:
            logger.warning(
                f"Package at '{package_sha1_path}' is corrupt (missing sha1 file) and no valid redirect was found"
            )
            status = STATUS_CORRUPT
    else:
        status = STATUS_MISSING

    # Workaround for issue #260 (sometimes main execution file disappears from packman-common)
    if status == STATUS_INSTALLED and base_name == "packman-common":
        if not os.path.exists(os.path.join(path, "packman.py")) and not os.path.exists(
            os.path.join(path, "run.py")
        ):
            logger.warning(f"Package at '{path}' is corrupt (missing packman.py and run.py file)")
            status = STATUS_CORRUPT

    return status, path


def _get_package_install_info_in_read_cache(base_name: str, version: str) -> Tuple[int, str]:
    """
    Returns Status of package and install path
    :param str base_name: package base name
    :param str version: package version
    :return (int, str): A STATUS_INSTALLED if package is installed and a STATUS_MISSING is returned if
        the package is missing. Secondly the install path is returned.
    """
    cache_path = config.get_packages_read_cache_dir()
    if not cache_path:
        return STATUS_MISSING, None
    package_rel_path = os.path.join(base_name, version)
    package_path = os.path.join(cache_path, package_rel_path)
    if os.path.exists(package_path):
        status = STATUS_INSTALLED
    else:
        status = STATUS_MISSING
    return status, package_path


def get_package_install_info(base_name: str, version: str, is_sandboxed: bool = False) -> Tuple[int, str]:
    """
    Returns Status of package and install path
    :param str base_name: package base name
    :param str version: package version
    :param bool is_sandboxed: whether the package should be sandboxed or not
    :return (int, str): A STATUS_INSTALLED if package is installed, a STATUS_CORRUPT is returned if determined to be
        corrupt, and a STATUS_MISSING is returned if the package is missing. Secondly the install path is returned
    """
    # We look for a cache hit in this order: local packages root then shared read-cache.
    # If both fail we return results from local cache (STATUS_CORRUPT or STATUS_MISSING).
    # This is because we only install to local cache, never to shared read-cache.
    if is_sandboxed:
        local_version = _SANDBOX_PREFIX + version
    else:
        local_version = version
    my_status, my_path = _get_package_install_info_in_packages_root(base_name, local_version)
    if my_status == STATUS_INSTALLED:
        return STATUS_INSTALLED, my_path
    # Always use original version here because this cache is read-only so cannot be modified
    our_status, our_path = _get_package_install_info_in_read_cache(base_name, version)
    if our_status == STATUS_INSTALLED:
        return STATUS_INSTALLED, our_path
    return my_status, my_path


def get_basename_and_version_from_package_name(package_name):
    """
    Returns basename and version for the package name provided.
    :param str package_name: Name of package file name, with our without extension
    :return (str, str): The base name of the package and the version component
    """
    # lets strip off the extension if the extension is a known type. otherwise we leave it.
    # This is to address - https://gitlab-master.nvidia.com/packman/packman/issues/100
    filename, ext = os.path.splitext(package_name)
    if ext.lower() in [".7z", ".zip", ".tar"]:
        package_name = filename
    return package_name.split("@", 1)


def __get_last_access_time_for_package(package_path: str) -> float:
    sha1_path = os.path.join(package_path, _PACKMAN_SHA1_FILE_NAME)
    if os.path.exists(sha1_path):
        last_accessed = utils.get_modification_time(sha1_path)
    else:
        last_accessed = 0  # this is done so the package will be pruned because it's corrupt
    return last_accessed


def __get_packages_map(
    packages_path, package_names: Optional[Sequence[str]] = None
) -> Dict[str, List[Tuple[str, float]]]:
    """
    Returns a dict with the full path to the package folder as key and the value a list of tuples
    with first value as version string and second value a float containing last access time (in
    seconds)
    """
    top_level = os.listdir(packages_path)
    packages_map = {}
    for top_folder in sorted(top_level):
        if package_names and top_folder not in package_names:
            continue  # skip this package because it's not in the provided list
        path = os.path.join(packages_path, top_folder)
        if os.path.isdir(path):
            sub_level = os.listdir(path)
            versions = []
            for sub_folder in sorted(sub_level):
                sub_path = os.path.join(path, sub_folder)
                if os.path.isdir(sub_path):
                    versions.append((sub_folder, __get_last_access_time_for_package(sub_path)))
            if versions:
                packages_map[path] = versions
    return packages_map


def get_packages_installed(
    cache_path: str, package_names: Optional[Sequence[str]] = None
) -> Dict[str, List[Tuple[str, float]]]:
    """
    Returns a dict with the full path to the package folder as key and the value a list of tuples
    of (version-folder-name, last-access-time-in-seconds).
    
    cache_path: Path to where packages are stored

    package_names: Optional sequence of package names to limit the search to 
    """
    # On purpose we do not include bootstrap packages because those are not managed like
    # regular packages
    packages = {}
    checked_packages_path = os.path.join(cache_path, "chk")
    if os.path.exists(checked_packages_path):
        packages = __get_packages_map(checked_packages_path, package_names)
    return packages


def remove_package(install_path):
    logger.info("Removing package at '%s'", install_path)
    utils.remove_directory_item(install_path)


def generate_empty_sha1_file(folder_path):
    sha1_file_name = _PACKMAN_SHA1_FILE_NAME
    file_path = os.path.join(folder_path, sha1_file_name)
    with open(file_path, "w"):
        pass
    os.chmod(file_path, 0o666)  # Allow others to write to the file


def generate_sha1_file(folder_path):
    sha1_file_name = _PACKMAN_SHA1_FILE_NAME
    sha1 = checksum.generate_sha1_for_folder_with_exclusion(folder_path, sha1_file_name)
    file_path = os.path.join(folder_path, sha1_file_name)
    with open(file_path, "w") as out_file:
        out_file.write(sha1)


# Both GitLab and GitHub practice this annoying shell game where their zips contain a redundant top
# level folder, which is named the same as the zip downloaded (without '.zip' extension)
def _remove_redundant_top_level_folder(package_path, install_path, output_folder):
    top_level_items = os.listdir(output_folder)
    if len(top_level_items) == 1:
        folder_name = top_level_items[0]
        install_pathobj = pathlib.Path(install_path)
        package_name = install_pathobj.parts[-2]
        package_version = install_pathobj.parts[-1]
        if package_name in folder_name and package_version in folder_name:
            folder_path = os.path.join(output_folder, folder_name)
            folder_items = os.listdir(folder_path)
            for item in folder_items:
                src_path = os.path.join(folder_path, item)
                shutil.move(src_path, output_folder)
            try:
                os.chmod(folder_path, stat.S_IWUSR)
                os.rmdir(folder_path)
            except OSError:
                pass


def rename_folder(staging_dir: utils.StagingDirectory, folder_name: str):
    try:
        staging_dir.promote_and_rename(folder_name)
    except OSError as exc:
        # if we failed to rename because the folder now exists we can assume that another packman process
        # has managed to update the package before us - in all other cases we re-raise the exception
        abs_dst_folder_name = os.path.join(staging_dir.staging_path, folder_name)
        if os.path.exists(abs_dst_folder_name):
            logger.warning(
                f"Directory {abs_dst_folder_name} already present, package installation already completed"
            )
        else:
            raise


def rename_folder_with_retry(staging_dir: utils.StagingDirectory, folder_name):
    dst_path = os.path.join(staging_dir.staging_path, folder_name)
    utils.call_with_retry(
        f"rename {staging_dir.get_temp_folder_path()} -> {dst_path}",
        lambda: rename_folder(staging_dir, folder_name),
        RENAME_RETRY_COUNT,
        RENAME_RETRY_DELAY,
    )


def install_package(package_path, install_path, passphrase=None):
    staging_path, version = os.path.split(install_path)
    with utils.StagingDirectory(staging_path) as staging_dir:
        output_folder = staging_dir.get_temp_folder_path()
        if package_path.endswith(".7z"):
            archive7z.extract_archive_to_folder(package_path, output_folder, passphrase)
        elif package_path.endswith(".zip"):
            archivezip.extract_archive_to_folder(package_path, output_folder)
            # Users are able to do this on their own with source element and linkPath but it requires voodoo.
            # So we keep this for now:
            _remove_redundant_top_level_folder(package_path, install_path, output_folder)
        else:
            archivetar.extract_archive_to_folder(package_path, output_folder)

        # Generate hash for the package contents - we are disabling this to optimize (see issue #109)
        # Another checksum approach is needed.
        generate_empty_sha1_file(output_folder)

        # attempt the rename operation
        rename_folder_with_retry(staging_dir, version)

    print(f"Package successfully installed to {install_path}")


def get_package_zip_filename(base_name: str, version: Optional[str]) -> str:
    """
    :param str base_name: Base name of package
    :param str version: Version string for package
    :return: Full name of package in zip container
    :rtype: str
    """
    if version:
        version_suffix = "@" + version
    else:
        version_suffix = ""
    return base_name + version_suffix + ".zip"


def get_package_7z_filename(base_name: str, version: Optional[str]) -> str:
    """
    :param str base_name: Base name of package
    :param str version: Version string for package
    :return: Full name of package in 7z container
    :rtype: str
    """
    if version:
        version_suffix = "@" + version
    else:
        version_suffix = ""
    return base_name + version_suffix + ".7z"


def copy_package_if_version_differs(install_path, target_path):
    """Copies a package if the version differs at target path, or doesn't exist.

    :param str install_path: Full path to the package in packman cache
    :param str target_path: Path to where the package should be copied.
    """
    prefix, version = os.path.split(install_path)
    prefix, name = os.path.split(prefix)
    version_target_file = os.path.join(target_path, "." + name + "@" + version)
    if os.path.exists(version_target_file):
        return

    if os.path.exists(target_path):
        remove_package(target_path)

    print("Copying package '%s' at version '%s' to '%s' ..." % (name, version, target_path))
    shutil.copytree(install_path, target_path, symlinks=True, ignore_dangling_symlinks=True, copy_function=shutil.copy)
    open(version_target_file, "w").close()


def compare_checksum(package_path: Union[str, os.PathLike], sha256_hex: str) -> Optional[str]:
    """Returns None iff file at `package_path` has the same checksum as `sha256` -
    otherwise returns the actual checksum hexdigest of the file."""
    package_hex = checksum.generate_sha256_for_file(package_path)
    if package_hex != sha256_hex:
        return package_hex
    return None


def is_package_encrypted(package_path: str) -> bool:
    if package_path.endswith(".7z") and archive7z.is_archive_encrypted(package_path):
        return True
    return False


def get_package_sandbox_path(base_name: str, version: str) -> Union[str, None]:
    sbx_version = _SANDBOX_PREFIX + version
    status, path = _get_package_install_info_in_packages_root(base_name, sbx_version)
    if status == STATUS_INSTALLED:
        return path
    return None
