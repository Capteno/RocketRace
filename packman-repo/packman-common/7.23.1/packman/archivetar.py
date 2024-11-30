# Copyright 2020-2023 NVIDIA CORPORATION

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
import logging
import pathlib
import datetime
from typing import Iterable, Tuple

from . import errors
from . import utils
from . import archive
from . import link
from . import archive7z
from . import progress


logger = logging.getLogger("packman.archivetar")
SUPPORTED_FORMATS = [".tar", ".tar.bz2", ".tar.bzip2", ".tar.gz", ".tar.gzip", ".tar.xz"]


def get_compression(archive_path):
    valid_ext = False
    compression = None
    for ext in SUPPORTED_FORMATS:
        if archive_path.endswith(ext):
            valid_ext = True
            _, compression = os.path.splitext(ext[1:])
            break

    if not valid_ext:
        exts = " ".join(SUPPORTED_FORMATS)
        raise errors.PackmanError(f"Tar archive extension must be one of: [{exts}]")
    return compression


def make_archive_from_folder(input_folder_path: str, archive_path: str, store_links: bool = True):
    """Creates tar archive at 'archive_path' from all the files and folders inside 'input_folder'.

    input_folder: Path to folder to archive
    archive_path: Path to resulting archive
    store_links: Capture symbolic links as links or convert them to copies of what they point to
    """
    if not os.path.exists(input_folder_path):
        raise errors.PackmanError(f"Input folder {input_folder_path} does not exist!")

    # Generate file list:
    file_list = archive.get_directory_items(input_folder_path, follow_links=not store_links)
    make_archive_from_file_list(archive_path, file_list, store_links)


def make_archive_from_file_list(
    archive_path: str,
    file_list: Iterable[Tuple[str, str]],
    store_links: bool = True,
    compression_level: int = 9,
):
    """Create a tar file from all the files in `file_list`. Each entry in `file_list`
    is a tuple of absolute path and relative path.  The extension of `archive_path`
    determines compression used (if any).
    """
    manifest = archive.create_manifest(file_list, store_links, encode_links=False)
    file_manifest = manifest["files"]
    link_manifest = manifest["links"]
    total_size = manifest["total_size"]

    compression = get_compression(archive_path)

    archive_pathobj = pathlib.Path(archive_path)
    archive_dirobj = archive_pathobj.parent

    if not archive_dirobj.exists():
        logger.info(f"Creating '{str(archive_dirobj)}'")
        archive_dirobj.mkdir()

    if archive_pathobj.exists():
        archive_pathobj.unlink()
    logger.info(f"Creating file '{archive_path}'")

    temp_file = None
    if compression:
        # need to create temporary tar file and compress it later
        temp_file = utils.TemporaryFileScoped(suffix=".tar")
        tar_path = temp_file.path
    else:
        tar_path = archive_path

    archive.raise_if_insufficient_space_for_decompression(tar_path, total_size)

    tar = tarfile.open(tar_path, mode="w", dereference=not store_links)
    with progress.ProgressPercentage(
        "Archiving: %s " % os.path.basename(tar_path), total_size
    ) as bar:
        for full_path, rel_path, size in file_manifest:
            tar.add(full_path, rel_path, recursive=False)
            bar(size)
            logger.info(f"\nAdding '{full_path}'")
        for full_path, rel_path, target, size in link_manifest:
            # Links need special treatment when stored:
            tarinfo = tarfile.TarInfo(rel_path)
            tarinfo.type = tarfile.SYMTYPE
            tarinfo.linkname = target
            stat = os.stat(full_path)
            tarinfo.mtime = stat.st_mtime
            tarinfo.mode = stat.st_mode
            tar.addfile(tarinfo)
            bar(size)
            logger.info(f"\nAdding link '{rel_path}'->'{target}'")

    tar.close()

    if compression:
        # time to compress the temporary tar file:
        archive7z.make_archive_from_file(tar_path, archive_path, compression_level)


def _extract_link(file_info: tarfile.TarInfo, extract_dir: str):
    link_path = os.path.join(extract_dir, file_info.name)
    target_path = file_info.linkname
    full_path = os.path.join(os.path.dirname(link_path), target_path)
    if not os.path.exists(full_path):
        return False  # target doesn't exist so cannot deduce its type
    is_dir = os.path.isdir(full_path)
    link.create_link(link_path, target_path, is_dir)
    return True


def _process_links(links: Iterable[tarfile.TarInfo], extract_dir: str):
    left_overs = []
    for tar_info in links:
        done = _extract_link(tar_info, extract_dir)
        if not done:
            left_overs.append(tar_info)
    if not left_overs:
        return
    if len(left_overs) == len(links):
        raise errors.PackmanError(
            "One ore more links in archive could not be resolved - archive is invalid."
        )
    else:
        _process_links(left_overs, extract_dir)


def extract_archive_to_folder(
    archive_path: str, folder_path: str, restore_modification_time: bool = False
):
    """
    Extracts the tar archive at `archive_path` to folder `folder_path`. If
    restore_modification_time is true the original modification times will be
    set for files. Supported formats are in `archivetar.SUPPORTED_FORMATS`
    """
    temp_dir = None
    compression = get_compression(archive_path)
    if compression:
        temp_dir = utils.TemporaryDirectoryScoped()
        size = archive7z.get_archive_uncompressed_size(archive_path)
        utils.raise_if_less_space(temp_dir.path, 2 * size)
        archive7z.extract_archive_to_folder(archive_path, temp_dir.path)
        files = os.listdir(temp_dir.path)
        if len(files) != 1:
            raise errors.PackmanError(
                f"Archive '{archive_path}' is not a valid compressed tar file!"
            )
        tar_path = os.path.join(temp_dir.path, files[0])
    else:
        tar_path = archive_path

    with tarfile.open(tar_path, "r") as tar_file:
        # display an extract progress bar for the user
        members = tar_file.getmembers()
        extracted_size = sum(tar_info.size for tar_info in members)
        archive.raise_if_insufficient_space_for_decompression(archive_path, extracted_size)
        package_name = os.path.basename(archive_path)
        links = []
        now = datetime.datetime.now()
        with progress.ProgressPercentage(f"Extracting: {package_name}", extracted_size) as bar:
            for file_info in members:
                if file_info.type == tarfile.SYMTYPE:
                    links.append(file_info)
                    continue
                tar_file.extract(file_info, path=folder_path, set_attrs=True, numeric_owner=True)
                if not restore_modification_time:
                    full_path = os.path.join(folder_path, file_info.name)
                    utils.set_modification_time(full_path, now)
                bar(file_info.size)
        _process_links(links, folder_path)


if __name__ == "__main__":
    make_archive_from_folder(
        r"/home/hfannar/packman-repo/chk/drivepdk_slim/5.1.6.1-0",
        "/home/hfannar/tmp/drivesdk.tar.gz",
    )
    # extract_archive_to_folder("/home/hfannar/tmp/seven.tar", "/home/hfannar/tmp/seven-out", True)
