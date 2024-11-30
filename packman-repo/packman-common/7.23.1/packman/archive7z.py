# Copyright 2019-2024 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import subprocess
import os
import sys
import platform
import multiprocessing
import time
import shutil
import logging
from typing import Iterable

from . import utils
from . import archive
from . import stats
from . import schemaparser
from .errors import PackmanError
from . import sentry


# This constant must be set to where 7z command is located
PATH_TO_7Z_COMMAND = None
SUPPORTED_FORMATS = (".gz", ".gzip", ".xz", ".bz2", ".bzip2")


logger = logging.getLogger("packman")


def get_path_to_7z_command():
    """Returns the absolute path to the 7za executable for the current platform.

    The 7za package is installed if not present. If no suitable package or executable
    can be found a PackmanError exception is raised.
    """
    # We need to branch on OS because they have different flavors of 7z commands
    platform_name = platform.system()
    if platform_name == "Windows":
        name_of_exe = "7za.exe"
        architecture = "win-x86"
    elif platform_name == "Darwin":
        # macOS
        name_of_exe = "7za"
        architecture = "mac-x86"
    elif platform_name == "Linux":
        name_of_exe = "7za"
        cpu_arch = platform.processor()
        if not cpu_arch:
            cpu_arch = platform.machine()
        if cpu_arch.lower() == "aarch64":
            architecture = "linux-arm"
        else:
            architecture = "linux-x86"
    else:
        raise PackmanError("Operating system %r not supported" % platform_name)

    # we only support 64-bit
    bitness = 64

    subfolder = os.path.join(architecture, str(bitness))
    # first look for local 7za (in repo dev case)
    my_dir = os.path.dirname(os.path.realpath(__file__))
    path_to_7za_root = os.path.join(my_dir, "test_data", "7za")
    if not os.path.exists(path_to_7za_root):
        name = "7za"
        version = "22.01-1"
        package = schemaparser.Package(name, version)
        dep = schemaparser.Dependency(name)
        dep.add_child(package)
        dep_map = {name: dep}
        remote = schemaparser.Remote("my-remote", "https")
        remote.package_location = "bootstrap.packman.nvidia.com/${name}@${version}"
        from . import main  # forced to do this here to avoid circular import

        info = main.pull_dependencies(dep_map, {"my-remote": remote}, remote_names=["my-remote"])
        path_to_7za_root = info[name]["local_path"]

    path_to_exe = os.path.join(path_to_7za_root, subfolder, name_of_exe)

    if os.path.exists(path_to_exe):
        return path_to_exe
    else:
        raise PackmanError("7z command not found at '%s'" % path_to_exe)


def call_7z_command(
    command: str, switches: Iterable[str], files: Iterable[str], report_errors: bool = True
):
    """Call the 7z command line utility. Raises `CalledProcessError` exception if exit code signals an error.

    Args:
        command: One of the commands supported by 7za executable, like `a` (add), `x` (eXtract), and `u` (update)

        switches: A sequence of switches supported by 7za executable and appropriate for the command chosen

        files: A sequence of files to operate on (supports wildcards)

    Returns:
        The contents of stdout from executing the command.
    """
    global PATH_TO_7Z_COMMAND
    if PATH_TO_7Z_COMMAND is None:
        PATH_TO_7Z_COMMAND = get_path_to_7z_command()

    params = [PATH_TO_7Z_COMMAND, command]
    params.extend(switches)
    try:
        cpu_count = multiprocessing.cpu_count()
        params.append("-mmt" + str(cpu_count))
    except NotImplementedError:
        pass

    if logger.isEnabledFor(logging.WARN):
        # stream out progress reports to error channel if TTY terminal
        if utils.is_stderr_a_terminal():
            params.append("-bsp2")
        else:
            print(
                "No continuous progress report because this is not a proper terminal. Patience is a virtue ..."
            )

    params.extend(files)
    return subprocess.check_output(params, stdin=subprocess.DEVNULL)


def report_speed(size, seconds_elapsed):
    speed = "(speed %s)" % utils.get_pretty_speed(size, seconds_elapsed)
    print("\n100%% %s" % speed)
    print("Total of %.2f seconds" % seconds_elapsed)


def report_speed_and_compression(archive_path, stdout, seconds_elapsed):
    # Process the output stream to get total input size:
    input_size = None
    start_ix = stdout.find(b"Scanning the drive:")
    if start_ix != -1:
        end_ix = stdout.find(b"bytes", start_ix)
        if end_ix != -1:
            words = stdout[start_ix:end_ix].split(b",")
            input_size = int(words[-1].strip())
    if input_size:
        report_speed(input_size, seconds_elapsed)
        archive.report_compression(archive_path, input_size)
        stats.write(f"Compressing: {os.path.basename(archive_path)}", input_size, seconds_elapsed)
        sentry.set_measurement("compression_size", input_size, "byte")
        sentry.set_measurement("compression_time", seconds_elapsed, "second")


def _handle_archive_exception(archive_path: str):
    _, _, free = shutil.disk_usage(archive_path)
    if free < 1024 * 1024 * 1024:
        postscript = f" (less than {utils.get_pretty_size(free)} of free space available)"
    else:
        postscript = ""
    # Don't leave half-baked archive behind
    if os.path.exists(archive_path):
        os.remove(archive_path)
    raise PackmanError(f"Archive creation failed{postscript}.")


def make_archive_from_file(file_path: str, archive_path: str, compression_level: int = 9):
    """Creates an archive at `archive_path` from the file at `file_path`. The
    compression used is based on the file extension provided. The function will raise
    an exception if an unsupported format is used. For list of formats see
    `SUPPORTED_FORMATS`.
    """
    if not os.path.exists(file_path):
        raise PackmanError(f"Input file '{file_path}' does not exist!")
    if os.path.exists(archive_path):
        os.remove(archive_path)

    _, ext = os.path.splitext(archive_path)
    if ext not in SUPPORTED_FORMATS:
        raise PackmanError(
            f"Format '{ext}' not supported. Please use one of the supported formats from: [{' '.join(SUPPORTED_FORMATS)}]"
        )

    switches = [f"-mx={compression_level}"]
    files = [archive_path, file_path]

    print("Compressing:", os.path.basename(archive_path))
    try:
        start_time = time.time()
        out = call_7z_command("a", switches, files)
        seconds_elapsed = time.time() - start_time
    except subprocess.CalledProcessError:
        _handle_archive_exception(archive_path)

    report_speed_and_compression(archive_path, out, seconds_elapsed)


def make_archive_from_folder(
    input_folder: str,
    archive_path: str,
    compression_level: int = 9,
    store_modification_time: bool = False,
    passphrase: str = None,
):
    """
    Creates 7z archive at 'archive_path' from all the files and folders inside 'input_folder'
    at compression level 'compression_level'. An extension of `.7z` is added if it's not
    included in 'archive_path'.
    Arguments:
        input_folder: the path to the folder to compress
        archive_path: the output path for the resulting archive, if `.7z` extension is
            not provided it will be added.
        compression_level: a zero, or odd integer up to (and including) 9. Zero means no
            compression and 9 is maximum compression level.
        store_modification_time: whether to store modification time for files which will then be restored.
        passphrase: encrypt archive using this phrase, if provided (AES256)
    """
    if not archive_path.endswith(".7z"):
        archive_path += ".7z"
    # We want all the files inside the input_folder, not the folder itself
    # But first we check that folder exists and is a proper folder:
    if not os.path.exists(input_folder) or not os.path.isdir(input_folder):
        raise PackmanError("'%s' is not a valid directory" % input_folder)

    # Need to remove pre-existing archive otherwise we will add to it:
    if os.path.exists(archive_path):
        os.remove(archive_path)

    with utils.SwapWorkingDirectory(input_folder):
        input_files = "*"
        switches = [f"-mx={compression_level}", "-snl"]
        if not store_modification_time:
            switches.append("-mtm=off")
        if passphrase:
            switches.extend(["-mhe=ON", f"-p{passphrase}"])
        files = [archive_path, input_files]

        print("Compressing:", os.path.basename(archive_path))
        try:
            start_time = time.time()
            out = call_7z_command("a", switches, files)
            seconds_elapsed = time.time() - start_time
        except subprocess.CalledProcessError:
            _handle_archive_exception(archive_path)

    report_speed_and_compression(archive_path, out, seconds_elapsed)
    return archive_path


def extract_archive_to_folder(archive_path: str, output_folder: str, passphrase: str = None):
    """
    Extracts files in 7z archive at 'archive_path' to folder at path 'output_folder'.
    """
    uncompressed_size = get_archive_uncompressed_size(archive_path, passphrase)
    archive.raise_if_insufficient_space_for_decompression(output_folder, uncompressed_size)
    switches = ["-y", "-o" + output_folder]
    if passphrase:
        switches.append("-p" + passphrase)
    print(
        "Extracting: %s (%s)"
        % (os.path.basename(archive_path), utils.get_pretty_size(os.path.getsize(archive_path)))
    )
    try:
        start_time = time.time()
        out = call_7z_command("x", switches, [archive_path])
        seconds_elapsed = time.time() - start_time
    except subprocess.CalledProcessError:
        raise PackmanError("Archive extraction failed.")

    # Process the output stream to get total input size:
    lines = out.splitlines()
    words = lines[-2].split()
    uncompressed_size = int(words[1])
    report_speed(uncompressed_size, seconds_elapsed)
    stats.write(f"Extracting: {os.path.basename(archive_path)}", uncompressed_size, seconds_elapsed)
    sentry.set_measurement("decompression_time", seconds_elapsed, "second")
    sentry.set_measurement("decompression_size", uncompressed_size, "byte")
    print("Output size: %s" % utils.get_pretty_size(uncompressed_size))


def get_archive_uncompressed_size(archive_path, passphrase: str = None):
    """
    Return the size that the archive would consume uncompressed
    :param str archive_path: Path to archive, including extension
    :return int: Size of archive when it has been uncompressed
    """
    try:
        switches = []
        if passphrase:
            switches.append(f"-p{passphrase}")
        out = call_7z_command("l", switches, [archive_path])
        lines = out.splitlines()
        words = lines[-1].split()
        for word in words:
            if word.isdigit():
                return int(word)
    except subprocess.CalledProcessError as exc:
        raise PackmanError(
            f"Unable to access archive '{archive_path}' "
            f"({utils.exc_to_str(exc, redact=passphrase)})"
        )


def binary_uint64_to_int(bytes_array: bytes) -> int:
    res = 0
    base = 1
    for b in bytes_array:
        res += b * base
        base *= 256
    return res


def is_archive_encrypted(archive_path: str) -> bool:
    """
    Return True iff the 7z archive at `archive_path` is AES256 encrypted.
    """
    with open(archive_path, "rb") as arch_file:
        # verify signature first by reading the header
        sig_header_size = 32
        sig_header = arch_file.read(sig_header_size)
        signature = sig_header[0:6]
        if signature != b"7z\xbc\xaf\x27\x1c":
            # If it's a zip archive, just continue.
            # Packman historically never failed if you had a .zip archive mislabeled as .7z, so
            # we have some users relying on that
            if sig_header[0:2] == b"PK":
                return False
            raise PackmanError(f"File at '{archive_path}' is not a 7z archive")
        header_offset_b = sig_header[12:20]
        header_offset = binary_uint64_to_int(header_offset_b)
        header_size_b = sig_header[20:28]
        header_size = binary_uint64_to_int(header_size_b)
        arch_file.seek(header_offset, os.SEEK_CUR)
        headers = arch_file.read(header_size)
        AES_CODER_ID = b"\x06\xf1\x07\x01"
        if AES_CODER_ID in headers:
            return True
    return False
