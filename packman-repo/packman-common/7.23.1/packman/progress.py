# Copyright 2023 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
import sys
import threading
import time

from . import utils
from . import stats
from . import errors
from . import sentry


class ProgressPercentage(object):
    def __init__(
        self, message_head: str, size: int, is_lock_required: bool = False, eta_delay: int = 20
    ):
        self._message_head = message_head
        self._size = size
        self._seen_so_far = 0
        self._speed = 0
        self._is_eta_reported = False
        self._eta_delay = eta_delay
        self._lock = threading.Lock() if is_lock_required else utils.NoLock()
        self._last_update_time = 0
        self._exception = None

    def __enter__(self):
        # write out short header:
        print("%s (%s)" % (self._message_head, utils.get_pretty_size(self._size)))
        if not utils.is_stdout_a_terminal():
            print(
                "No continuous progress report because this is not a proper terminal. Be patient ..."
            )
        self._start_time = time.time()
        return self

    def terminate_with_exception(self, exception):
        self._exception = exception

    def __call__(self, bytes_amount, threads_amount=None):
        # shared state change requires lock:
        with self._lock:
            self._seen_so_far += bytes_amount

        if self._size:
            percentage = (self._seen_so_far / float(self._size)) * 100
        else:
            percentage = 100
        if percentage < 0:
            raise RuntimeError("Invalid number of bytes provided - percentage at %d" % percentage)

        current_time = time.time()
        seconds_elapsed = current_time - self._start_time
        # We have seen seconds_elapsed come back as 0.0 on some VMs!  Need to guard against this
        if seconds_elapsed:
            speed = self._seen_so_far / seconds_elapsed
        else:
            speed = 1024 * 1024 * 1024

        self._speed = speed

        if utils.is_stdout_a_terminal():
            # only update if UPDATE_INTERVAL_S seconds have passed since the last time (speed optimization)
            UPDATE_INTERVAL_S = 0.1
            if percentage != 100 and current_time - self._last_update_time < UPDATE_INTERVAL_S:
                return
            self._last_update_time = current_time

            # we are changing shared state so need the lock (the state of the output console)
            with self._lock:
                sys.stdout.write("\r")
                if percentage < 10:
                    sys.stdout.write("  ")
                elif percentage < 100:
                    sys.stdout.write(" ")
                sys.stdout.write(
                    "%.2f%% (speed %s" % (percentage, utils.get_pretty_speed(speed, 1))
                )
                if threads_amount:
                    msg = " | threads %d)    \b\b\b\b" % threads_amount
                else:
                    msg = ")                 \b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b"
                sys.stdout.write(msg)
                sys.stdout.flush()
        elif seconds_elapsed > self._eta_delay and not self._is_eta_reported:
            if speed:
                seconds_left = (self._size - self._seen_so_far) / self._speed
                print(
                    "This is taking a while. Estimated time of arrival is %d seconds from now ..."
                    % seconds_left
                )
            else:
                print(
                    "This is taking a while. Estimated time of arrival is never because current speed is zero!"
                )
            self._is_eta_reported = True

    def __exit__(self, exc_type, exc_value, traceback):
        if utils.is_stdout_a_terminal():
            sys.stdout.write("\n")
        elif self._size == self._seen_so_far:
            sys.stdout.write("100%% (speed %s)\n" % utils.get_pretty_speed(self._speed))

        if exc_type:
            return
        if self._exception:
            raise self._exception
        if exc_type is None and self._size != self._seen_so_far:
            raise errors.PackmanErrorProgressIncomplete(
                "Progress terminated with unexpected results (expected bytes: %d, actual: %d)\n"
                % (self._size, self._seen_so_far)
            )
        else:
            seconds_elapsed = time.time() - self._start_time
            sys.stdout.write("Total of %.2f seconds\n" % seconds_elapsed)
            stats.write(self._message_head, self._size, seconds_elapsed)
            if self._message_head.startswith("Archiving") or self._message_head.startswith(
                "Compressing"
            ):
                prefix = "compression_"
            elif self._message_head.startswith("Extracting"):
                prefix = "decompression_"
            elif self._message_head.startswith("Downloading"):
                prefix = "download_"
            elif self._message_head.startswith("Uploading"):
                prefix = "upload_"
            elif self._message_head.startswith("Testing"):
                prefix = "test_"
            else:
                raise NotImplementedError
            sentry.set_measurement(prefix + "size", self._size, "byte")
            sentry.set_measurement(prefix + "time", seconds_elapsed, "second")
