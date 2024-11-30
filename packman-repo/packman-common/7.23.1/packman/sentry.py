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

# This file is only used when executing packman as a command line tool
# so we can activate sentry here
import os
import logging
import getpass
import functools
import urllib
import urllib.error

import packman.errors
import packman.version
import packman.utils

from packman._vendor import sentry_sdk
from packman._vendor.sentry_sdk.integrations.logging import LoggingIntegration
from packman._vendor.sentry_sdk import set_measurement  # used by consumers


def transaction(func):
    @functools.wraps(func)
    def wrapper_transaction(*args, **kwargs):
        with sentry_sdk.start_transaction(name=func.__name__, sampled=True):
            return func(*args, **kwargs)

    return wrapper_transaction


def before_send(event, hint):
    try:
        exc_type, _, _ = hint["exc_info"]
    except KeyError:
        pass
    else:
        if exc_type == KeyboardInterrupt:
            # we do not want to learn about users interrupting packman
            return None
    return event


def init():
    try:
        dsn = os.environ["PM_MONITORING_URL"]
    except KeyError:
        # The official packman Sentry project - only reachable inside NVIDIA so we harvest
        # nothing from people outside the company
        dsn = "https://297138c189e524230ff6a3adb89a78f9@sentry.perflab.nvidia.com/1623"

    # It is super annoying but there is a warning from urllib3 if the sentry endpoint isn't
    # reachable. This is bad because outside NVIDIA network that is the situation - on purpose.
    # We only want to harvest errors and information from within NVIDIA.
    comps = urllib.parse.urlparse(dsn)
    netloc = comps.netloc
    if "@" in netloc:
        _, netloc = netloc.split("@", 1)
    test_url = f"{comps.scheme}://{netloc}"
    try:
        urllib.request.urlopen(test_url)
    except urllib.error.URLError:
        # Sentry endpoint is not reachable, app monitoring is disabled. This is what we want outside
        # NVIDIA.
        return

    ci = None
    if "TEAMCITY_VERSION" in os.environ:
        ci = "TeamCity"
    elif "GITLAB_CI" in os.environ:
        ci = "GitLab"

    if ci:
        environment = ci
    else:
        environment = "local"

    packman_version = packman.version.PRODUCT_VERSION
    if "rc" in packman_version:
        sentry_sdk.set_tag("rc", packman_version[-1:])

    sentry_sdk.init(
        dsn=dsn,
        release=packman_version,
        environment=environment,
        integrations=[
            LoggingIntegration(
                level=logging.INFO,  # Capture info and above as breadcrumbs
                event_level=None,  # Don't send logs as events
            )
        ],
        before_send=before_send,
        traces_sample_rate=1.0,
    )

    sentry_sdk.set_tag("platform", packman.utils.get_platform())
    if ci:
        sentry_sdk.set_tag("ci", ci)
    project_id = os.getenv("PM_MONITORING_PROJECT_ID")
    if project_id:
        sentry_sdk.set_tag("project", project_id)

    job_info = os.getenv("PM_MONITORING_JOB_URL", os.getenv("BUILD_URL", os.getenv("CI_JOB_URL")))
    try:
        user = getpass.getuser()
    except Exception:
        try:
            user = os.getlogin()
        except Exception:
            user = None
    if user:
        sentry_sdk.set_user({"username": user})
    ctx = {}
    if job_info:
        ctx["job"] = job_info
    sentry_sdk.set_context("packman", ctx)
