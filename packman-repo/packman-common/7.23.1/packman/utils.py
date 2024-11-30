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
import shutil
import tempfile
import threading
import sys
import time
import math
import re
import stat
import pathlib
import datetime
import logging
import functools
import io
import ctypes
import subprocess
import platform
from typing import List, Tuple, Iterator, Callable, Any, Union

from packman import glob2
from packman import version
from packman import link
from packman import errors


SHELL_VARIABLE_MATCH_OBJECT = re.compile("^[a-zA-Z0-9_]*$")
WINDOWS_EXTENDED_PATH_PREFIX = "\\\\?\\"
logger = logging.getLogger("packman.utils")


def get_pretty_duration(duration_seconds: Union[float, int]) -> str:
    HOUR = 3600
    DAY = HOUR * 24
    YEAR = 365 * DAY
    ret = ""
    seconds_to_process = duration_seconds
    pad = ""
    if seconds_to_process >= YEAR:
        years = int(seconds_to_process / YEAR)
        ret += f"{pad}{years} year(s)"
        seconds_to_process -= years * YEAR
        pad = " "
    if seconds_to_process >= DAY:
        days = int(seconds_to_process / DAY)
        ret += f"{pad}{days} day(s)"
        seconds_to_process -= days * DAY
        pad = " "
    if seconds_to_process >= HOUR:
        hours = int(seconds_to_process / HOUR)
        ret += f"{pad}{hours} hour(s)"
        seconds_to_process -= hours * HOUR
        pad = " "
    seconds_to_process = int(seconds_to_process)
    if seconds_to_process or not ret:
        ret += f"{pad}{seconds_to_process} second(s)"
    return ret


def get_pretty_size(size_bytes):
    base = 1024
    magnitude_ix = int(math.log(max(size_bytes, 1), base))
    mag = math.pow(base, magnitude_ix)
    value = size_bytes / mag
    # The below will always produce 4 significant digits (if the number is large enough)
    # But in some cases the number will be terminated with a dot.  We remove that dot if present.
    value_str = f"{value:#.4g}"
    if value_str[-1] == ".":
        value_str = value_str[:-1]

    size_name = ("bytes", "KiB", "MiB", "GiB", "TiB", "PiB")
    return f"{value_str} {size_name[magnitude_ix]}"


def get_pretty_data_rate(num_bits_per_second) -> str:
    magnitude_ix = int(math.log(max(num_bits_per_second, 1), 1000))
    base = math.pow(1000, magnitude_ix)
    value = num_bits_per_second / base
    # The below will always produce 3 significant digits (if the number is large enough)
    # But in some cases the number will be terminated with a dot.  We remove that dot if present.
    value_str = f"{value:#.3g}"
    if value_str[-1] == ".":
        value_str = value_str[:-1]
    magnitude_table = ("bits/s", "kb/s", "mb/s", "gb/s", "tb/s", "pb/s")
    return f"{value_str} {magnitude_table[magnitude_ix]}"


def get_pretty_speed(size_bytes, time_seconds=1):
    try:
        pretty_speed = get_pretty_data_rate((8 * size_bytes) / time_seconds)
    except ZeroDivisionError:
        pretty_speed = "fast"
    return pretty_speed


def remove_directory_item(path: str):
    """
    path: Path to directory or file.

    Forcefully removes file or all files (recursively) in the directory specified. Handles junctions,
    read-only access, 260+ character paths, and symbolic links - which Python has struggled with since its 
    creation.
    WSL also makes this more complicated because Linux symlinks can now make their way back to the Windows
    file system, and Python is not at all equipped to deal with this.
    """
    path = str(path)  # discovered that some were passing path objects, cannot back out of that now
    if platform.system() == "Windows":
        if not path.startswith(WINDOWS_EXTENDED_PATH_PREFIX):
            # we add extended path prefix so paths over windows MAXPATH limit will work,
            # but when we do that, we disable WINDOWS built-in translation of forward slashes to
            # backwards slashes so we must do that manually here to be safe (the input path could
            # be anything)
            path = WINDOWS_EXTENDED_PATH_PREFIX + path.replace("/", "\\")
    _remove_directory_item(path)


def _remove_directory_item(path: str):
    # The below is based on a lot of trial and error, mostly error - very few Python file functions work
    # correctly with all file system entries on Windows
    try:
        # this function works correctly with most file system entries - but if you have a directory
        # on Windows it will fail with a PermissionError (which is very whacky if you ask me). On
        # Linux it will fail with an IsADirectoryError (which is far more sensible)
        os.remove(path)
        return
    except FileNotFoundError:
        # item is already gone, we are done here
        return
    except IsADirectoryError:
        # carry on, this is expected
        pass
    except PermissionError:
        # We cannot know if this permission error is due to lack of permission or this being a directory
        # on Windows, so we must first try fixing the permissions:
        try:
            # make sure we have access and try again:
            os.chmod(path, stat.S_IRWXU)
            os.remove(path)
        except FileNotFoundError:
            # item is already gone, we are done here
            return
        except PermissionError:
            # most likely a directory on Windows
            pass

    # OK, we got to this place. Let's assume we have a directory.
    clean_out_folder = False
    try:
        # make sure we have access preemptively - this is necessary because recursing into a directory without permissions
        # will only lead to heart ache
        os.chmod(path, stat.S_IRWXU)
        os.rmdir(path)
    except OSError:
        clean_out_folder = True

    if clean_out_folder:
        try:
            names = os.listdir(path)
        except FileNotFoundError:
            # item is already gone, we are done here
            return
        except NotADirectoryError:
            raise errors.PackmanError(
                f"Operating system won't grant permission for removal of '{path}'"
            )
        for name in names:
            fullname = os.path.join(path, name)
            _remove_directory_item(fullname)
        # now try to again get rid of the folder
        try:
            os.rmdir(path)
        except FileNotFoundError:
            # item is already gone, we are done here
            return


class TemporaryDirectory:
    def __init__(self):
        self.path = None

    def __enter__(self):
        self.path = tempfile.mkdtemp()
        return self.path

    def __exit__(self, type, value, traceback):
        # Remove temporary data created
        remove_directory_item(self.path)


class TemporaryFileScoped:
    def __init__(self, suffix=None):
        self.path = tempfile.mktemp(suffix=suffix)

    def __del__(self):
        os.remove(self.path)


class TemporaryDirectoryScoped:
    def __init__(self):
        self.path = tempfile.mkdtemp()

    def __del__(self):
        remove_directory_item(self.path)


class SwapWorkingDirectory:
    def __init__(self, path: str):
        self.path = path

    def __enter__(self):
        cwd = os.getcwd()
        os.chdir(self.path)
        self.path = cwd

    def __exit__(self, type, value, traceback):
        os.chdir(self.path)


class StagingDirectory:
    def __init__(self, staging_path):
        self.staging_path = staging_path
        self.temp_folder_path = None
        os.makedirs(staging_path, exist_ok=True)

    def __enter__(self):
        self.temp_folder_path = tempfile.mkdtemp(prefix="ver-", dir=self.staging_path)
        os.chmod(self.temp_folder_path, 0o777)  # Give everyone access if top-level cache dir allows
        return self

    def get_temp_folder_path(self):
        return self.temp_folder_path

    # this function renames the temp staging folder to folder_name, it is required that the parent path exists!
    def promote_and_rename(self, folder_name):
        abs_dst_folder_name = os.path.join(self.staging_path, folder_name)
        os.rename(self.temp_folder_path, abs_dst_folder_name)

    def __exit__(self, type, value, traceback):
        # Remove temp staging folder if it's still there (something went wrong):
        path = self.temp_folder_path
        if os.path.isdir(path):
            remove_directory_item(path)


class StagingFile:
    def __init__(self, staging_path):
        self.staging_path = staging_path
        self.temp_file_path = None
        os.makedirs(staging_path, exist_ok=True)

    def __enter__(self):
        temp_file = tempfile.NamedTemporaryFile(prefix="ver-", dir=self.staging_path, delete=False)
        self.temp_file_path = os.path.join(self.staging_path, temp_file.name)
        os.chmod(self.temp_file_path, 0o777)  # Give everyone access if top-level cache dir allows
        return self

    def get_temp_file_path(self):
        return self.temp_file_path

    # this function renames the temp staging file to file_name, it is required that the parent path exists!
    def promote_and_rename(self, file_name):
        abs_dst_file_name = os.path.join(self.staging_path, file_name)
        os.rename(self.temp_file_path, abs_dst_file_name)

    def __exit__(self, type, value, traceback):
        # Remove temp staging folder if it's still there (something went wrong):
        path = self.temp_file_path
        if os.path.exists(path):
            remove_directory_item(path)


class NoLock(object):
    def __init__(self):
        pass

    def __enter__(self):
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        pass


def is_stdout_a_terminal():
    return sys.stdout.isatty()


def is_stderr_a_terminal():
    return sys.stderr.isatty()


def create_valid_shell_variable_name(name):
    # Linux/macOS has severe limitations on shell variable names. Only letters, numbers and underscores are allowed.
    ret = ""
    for char in name:
        if "a" <= char <= "z" or "A" <= char <= "Z" or "0" <= char <= "9":
            ret += char
        else:
            # in all other cases it's an underscore
            ret += "_"
    return ret


def is_valid_shell_variable_name(name):
    if SHELL_VARIABLE_MATCH_OBJECT.match(name):
        return True
    else:
        return False


def replace_with_native_path_separator(path):
    native_path_sep = os.path.sep
    if native_path_sep == "/":
        alt_path_sep = "\\"
    else:
        alt_path_sep = "/"
    return path.replace(alt_path_sep, native_path_sep)


def create_file_list_from_pattern(
    search_pattern: str, folder_rebase: str = None
) -> List[Tuple[str, str]]:
    """
     Creates a list of tuples where each entry is (full_path, package_path). full_path is the path to the
     file on the current filesystem and package_path is the location for the file in the package.
     NOTE: This helper function is typically used with the create_package_from_file_list.
     :param str search_pattern: A string following the Unix glob syntax, recursive paths are specified using '**'. The
       path can be relative to the current working directory or absolute.
     :param str folder_rebase: Optional path to rebase the folders to. The package_path will use 'folder_rebase' as
       its root if specified
     :return: The list of (full_path, package_path) entries
     :rtype: list
    """
    # simplify things by always using native separator:
    search_pattern = replace_with_native_path_separator(search_pattern)
    files = glob2.glob(search_pattern, include_hidden=True)
    ret = []

    chars = "*[?"
    folder_rebase_ix = -1
    if folder_rebase:
        folder_rebase = replace_with_native_path_separator(folder_rebase)
        folder_rebase_ix = search_pattern.rfind(os.path.sep)
        for char in chars:
            ix = search_pattern.find(char)
            if ix != -1:
                ix = search_pattern.rfind(os.path.sep, 0, ix)
            if ix != -1 and ix < folder_rebase_ix:
                folder_rebase_ix = ix

    for rel_path in files:
        if folder_rebase_ix != -1:
            target_path = folder_rebase + rel_path[folder_rebase_ix:]
        else:
            target_path = rel_path
        ret.append((os.path.abspath(rel_path), target_path))

    return ret


class ProgressSpeed(object):
    def __init__(self, message_head, is_lock_required=False, stats_path=None):
        self._message_head = message_head
        self._seen_so_far = 0
        self._speed = 0
        self._stage = 0
        self._stage_count = 7
        self._lock = threading.Lock() if is_lock_required else NoLock()

    def __enter__(self):
        # write out short header:
        print(self._message_head)
        if not is_stdout_a_terminal():
            print(
                "No continuous progress report because this is not a proper terminal. Be patient ..."
            )
        self._start_time = time.time()
        return self

    def __call__(self, bytes_amount, threads_amount=None):
        # shared state change requires lock:
        with self._lock:
            self._seen_so_far += bytes_amount

        seconds_elapsed = time.time() - self._start_time
        # We have seen seconds_elapsed come back as 0.0 on some VMs!  Need to guard against this
        if seconds_elapsed:
            speed = self._seen_so_far / seconds_elapsed
        else:
            speed = 1024 * 1024 * 1024

        self._speed = speed

        if is_stdout_a_terminal():
            # we are changing shared state so need the lock (the state of the output console)
            self._stage = self._stage % self._stage_count + 1
            with self._lock:
                sys.stdout.write("\r")
                sys.stdout.write("." * self._stage)
                sys.stdout.write(" " * (self._stage_count - self._stage))
                sys.stdout.write(" (speed %s" % get_pretty_data_rate(speed))

                if threads_amount:
                    msg = " | threads %d)    \b\b\b\b" % threads_amount
                else:
                    msg = ")   \b\b\b"
                sys.stdout.write(msg)
                sys.stdout.flush()

    def __exit__(self, exc_type, exc_value, traceback):
        if is_stdout_a_terminal():
            sys.stdout.write("\n")
        else:
            sys.stdout.write("... (speed %s)\n" % get_pretty_speed(self._speed))
        seconds_elapsed = time.time() - self._start_time
        sys.stdout.write("Total of %.2f seconds\n" % seconds_elapsed)


def realpath(path: str) -> str:
    """Returns a path where links/junctions have been converted and .. and . applied
    """
    return str(pathlib.Path(path).resolve())


def set_modification_time(path: str, mod_time: datetime.datetime):
    stat = os.stat(path)
    os.utime(path, times=(stat.st_atime, mod_time.timestamp()))


def get_modification_time(path: str) -> float:
    """Returns the time this directory item was last modified, measure as number of seconds (and fractional)
    since epoch.
    """
    stat = os.stat(path)
    return stat.st_mtime


def raise_if_less_space(path: str, num_bytes: int):
    """Logs an error if not enough space available
    """
    if path:
        abs_path = os.path.abspath(path)
        if os.path.exists(abs_path):
            if os.path.isfile(abs_path):  # Windows requires a directory path (fixed in Python 3.8)
                abs_path = os.path.dirname(abs_path)
        else:
            while True:
                abs_path = os.path.dirname(abs_path)
                if not abs_path or os.path.exists(abs_path):
                    break
    else:
        abs_path = os.getcwd()
    _, _, free = shutil.disk_usage(abs_path)
    if free < num_bytes:
        raise errors.PackmanError(
            f"Not enough free space available at '{abs_path}' - requested {get_pretty_size(num_bytes)} "
            f" but only {get_pretty_size(free)} bytes available!"
        )


class LogInterceptor(logging.Handler):
    def __init__(self, level=logging.NOTSET):
        super(LogInterceptor, self).__init__(level)
        self._records = []

    def handle(self, record):
        self._records.append(record)

    def get_records(self):
        return self._records

    def clear(self):
        self._records.clear()


class MessageBlock:
    def __init__(self, block_name, description):
        if "TEAMCITY_VERSION" in os.environ:
            self.open_message = (
                f"##teamcity[blockOpened name='{block_name}' description='{description}']"
            )
            self.close_message = f"##teamcity[blockClosed name='{block_name}']"
        else:
            self.close_message = self.open_message = None

    def __enter__(self):
        if self.open_message:
            print(self.open_message)

    def __exit__(self, exc_type, exc_value, traceback):
        if self.close_message:
            try:
                print(self.close_message)
            except OSError:
                pass  # bizarre failure we see on Tyr agents. See PACKMAN-2M on Sentry.


def wrap_with_message_block(block_name):
    def decorator_message_block(func):
        @functools.wraps(func)
        def wrapper_message_block(*args, **kwargs):
            with MessageBlock(block_name, args[0] if args else ""):
                return func(*args, **kwargs)

        return wrapper_message_block

    return decorator_message_block


def walk(
    top: str, follow_links: bool = False
) -> Tuple[Iterator[str], Iterator[str], Iterator[str]]:
    """
    The built-in os.walk in Python doesn't handle Windows junctions correctly. By default
    walk should not follow links, so we have to code this up ourselves. Sad face.
    """
    top = os.fspath(top)
    dirs = []
    nondirs = []
    walk_dirs = []

    try:
        scandir_it = os.scandir(top)
    except OSError as error:
        return

    with scandir_it:
        while True:
            try:
                try:
                    entry = next(scandir_it)
                except StopIteration:
                    break
            except OSError as error:
                return

            try:
                is_dir = entry.is_dir()
            except OSError:
                # If is_dir() raises an OSError, classify as not a directory
                is_dir = False

            if is_dir:
                dirs.append(entry.name)
            else:
                nondirs.append(entry.name)

    yield top, dirs, nondirs

    # Recurse into subdirectories
    for dirname in dirs:
        new_path = os.path.join(top, dirname)
        if follow_links or not link.is_link(new_path):
            yield from walk(new_path, follow_links)


def for_each_file_in_folder_tree(folder_path, file_func, follow_links=False):
    for (dirpath, dirnames, filenames) in walk(folder_path, follow_links=follow_links):
        for filename in filenames:
            file_func(os.path.join(dirpath, filename))


def for_each_item_in_folder_tree(folder_path, item_func, follow_links=False):
    for (dirpath, dirnames, filenames) in walk(folder_path, follow_links=follow_links):
        for filename in filenames:
            item_func(os.path.join(dirpath, filename))
        for dirname in dirnames:
            item_func(os.path.join(dirpath, dirname))


def set_modification_time_for_files_in_folder_tree(folder_path: str, mod_time: datetime.datetime):
    def func(path):
        if os.path.exists(path) and not os.path.islink(
            path
        ):  # leave file links alone, who knows where they point
            set_modification_time(path, mod_time)

    for_each_file_in_folder_tree(folder_path, func)


def touch_files_in_folder_tree_async(folder_path: str) -> subprocess.Popen:
    if os.name == "nt":
        cmd = [
            "powershell.exe",
            "-ExecutionPolicy",
            "ByPass",
            "-NoLogo",
            "-NoProfile",
            "-Command",
            "(Get-ChildItem -Path '%s' -Recurse -File -ErrorAction silentlycontinue) | foreach {try {if ($_.IsReadOnly) { $_.IsReadOnly = $false; $_.lastwritetime=$(Get-Date ); $_.IsReadOnly= $true } else {$_.lastwritetime=$(Get-Date )} } catch { $_.Exception.Message } }"
            % folder_path,
        ]
    else:
        cmd = ["find", folder_path, "-type", "f", "-exec", "touch", "{}", "+"]
    return subprocess.Popen(cmd, stdin=subprocess.DEVNULL)


def make_files_readonly_in_folder_tree(folder_path: str):
    if not os.path.exists(folder_path):
        raise errors.PackmanErrorFileNotFound(f"Directory '{folder_path}' does not exist")
    if os.name == "nt":
        # We can do this much better on Windows than Linux. We can make the files completely immutable,
        # they cannot be deleted, they cannot be renamed, they cannot be changed.
        cmd = [
            "powershell.exe",
            "-ExecutionPolicy",
            "ByPass",
            "-NoLogo",
            "-NoProfile",
            "-Command",
            "$my_acl = New-Object -TypeName System.Security.AccessControl.FileSecurity; "
            "$ruleReadOnly = New-Object System.Security.AccessControl.FileSystemAccessRule('NT AUTHORITY\Authenticated Users','ReadAndExecute', 'None', 'None', 'Allow'); "
            "$my_acl.SetAccessRule($ruleReadOnly); "
            "$my_acl.SetAccessRuleProtection($true, $false); "
            f"(Get-ChildItem -Path '{folder_path}' -Recurse -File -ErrorAction silentlycontinue) | "
            "Set-Acl -AclObject $my_acl",
        ]
    else:
        # We are limited to POSIX which is very simplistic. The files cannot be written to, but they can be
        # renamed and deleted. Directory permissions must be set to prevent deletion but that also prevents
        # addition which is a shame. POSIX is admittedly an ancient system.
        cmd = ["find", folder_path, "-type", "f", "-exec", "chmod", "a-w", "{}", "+"]
    subprocess.check_call(cmd, stdin=subprocess.DEVNULL)


def make_folders_immutable_in_folder_tree(folder_path: str):
    if not os.path.exists(folder_path):
        raise errors.PackmanErrorFileNotFound(f"Directory '{folder_path}' does not exist")
    if os.name == "nt":
        raise NotImplementedError
    else:
        cmd = ["find", folder_path, "-type", "d", "-exec", "chmod", "a-w", "{}", "+"]
    subprocess.check_call(cmd, stdin=subprocess.DEVNULL)


def call_with_retry(
    op_name: str, func: Callable, retry_count: int = 3, retry_delay: float = 20
) -> Any:
    retries_left = retry_count
    while True:
        try:
            return func()
        except (OSError, IOError) as exc:
            logger.warning(f"Failure while executing {op_name} [{str(exc)}]")
            if retries_left:
                retry_str = "retry" if retries_left == 1 else "retries"
                logger.warning(
                    f"Retrying after {retry_delay} seconds"
                    f" ({retries_left} {retry_str} left) ..."
                )
                time.sleep(retry_delay)
            else:
                logger.error("Maximum retries exceeded, giving up")
                raise
            retries_left -= 1


class CaptureStdOut(list):
    def __enter__(self):
        self._stdout = sys.stdout
        sys.stdout = self._stringio = io.StringIO()
        return self

    def __exit__(self, *args):
        self.extend(self._stringio.getvalue().splitlines())
        del self._stringio  # free up some memory
        sys.stdout = self._stdout


class CaptureLogs:
    def __enter__(self):
        self.handler = LogInterceptor()
        logger = logging.getLogger("packman")
        logger.addHandler(self.handler)
        return self.handler

    def __exit__(self, *args):
        logger = logging.getLogger("packman")
        logger.removeHandler(self.handler)


def get_size_on_disk(path):
    stat = os.stat(path)
    file_size = stat.st_size
    if not file_size:
        file_size = stat.st_blksize if hasattr(stat, "st_blksize") else 4096
    return file_size


class Utf8ConsoleEncoding:
    def __init__(self):
        if os.name == "nt":
            self.kernel = ctypes.WinDLL("kernel32", use_last_error=True)
        else:
            self.kernel = None

    def __enter__(self):
        if self.kernel:
            self.console_codepage = self.kernel.GetConsoleCP()
            self.output_codepage = self.kernel.GetConsoleOutputCP()
            logger.debug(
                f"The code pages are input: {self.console_codepage} and output: {self.output_codepage}"
            )
            ok = self.kernel.SetConsoleCP(65001)
            if not ok:
                logger.warning("Failed to set input code page")
            ok = self.kernel.SetConsoleOutputCP(65001)
            if not ok:
                logger.warning(f"Failed to set output code page ({ctypes.get_last_error()})")

    def __exit__(self, type, value, traceback):
        if self.kernel:
            self.kernel.SetConsoleCP(self.console_codepage)
            self.kernel.SetConsoleOutputCP(self.output_codepage)


class InjectedEnvironmentVariable:
    def __init__(self, key, value):
        self.key = key
        self.value = value

    def __enter__(self):
        os.environ[self.key] = self.value
        return self

    def __exit__(self, *args):
        os.environ.pop(self.key)


def get_sanitized_message(exc: Exception) -> str:
    message = str(exc)
    pattern = r"://([^:]+):([^@]+)@"
    m = re.search(pattern, message)
    if m:
        message = message[: m.start() + 3] + "*:*" + message[m.end() - 1 :]
    return message


def exc_to_str(exc: Exception, redact: str = None) -> str:
    exc_s = str(exc)
    if redact:
        exc_s = exc_s.replace(redact, "***")
    return f"{type(exc).__name__}: {exc_s}"


def get_platform() -> str:
    platform_machine = platform.machine().lower()
    if "arm" in platform_machine or "aarch" in platform_machine:
        cpu_arch = "aarch64"
    elif "x86_64" in platform_machine or "amd64" in platform_machine:
        cpu_arch = "x86_64"
    else:
        cpu_arch = "unknown"

    platform_sys = platform.system()
    if platform_sys == "Windows":
        os_name = "windows"
    elif platform_sys == "Darwin":
        os_name = "macos"
    elif platform_sys == "Linux":
        os_name = "linux"
    else:
        os_name = "unknown"

    return f"{os_name}-{cpu_arch}"


def get_bool_from_environment_variable(variable_name: str, default: bool = False) -> bool:
    ret = default
    try:
        value_str = os.environ[variable_name]
    except KeyError:
        pass
    else:
        if value_str.lower() == "true":
            ret = True
        elif value_str.lower() == "false":
            ret = False
        else:
            try:
                value_int = int(value_str)
            except ValueError:
                logger.warning(
                    f"Environment variable '{variable_name}' value '{value_str}' cannot be"
                    f" converted to boolean. Using default of '{default}'"
                )
            else:
                ret = bool(value_int)
    return ret


def print_robust(message: str):
    try:
        print(message)
    except (BrokenPipeError, IOError):
        print(f'BrokenPipeError caught ({message})', file=sys.stderr)


if __name__ == "__main__":
    path = r"C:\packman-repo\chk\nv-usd\20.08.1610.a30e90cf-win64_nopy_release-main"
    now = datetime.datetime.now()
    p = touch_files_in_folder_tree_async(path)
    p.desc = f"Updating modification time on '{path}'"
    print(datetime.datetime.now() - now)
    time.sleep(10)
    if p.poll() is None:
        print(f"Waiting on: {p.desc} ...")
        p.wait()
    print(datetime.datetime.now() - now)
