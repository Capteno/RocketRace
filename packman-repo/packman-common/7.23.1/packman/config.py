# Copyright 2022 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import platform
import pathlib
import os
import logging
import multiprocessing
from typing import Optional

from packman import errors
from packman import schemaparser
from packman import stats
from packman import utils
from packman import env


ENVIRONMENT_VARIABLE_FOR_EXTERNAL_DEPENDENCIES = "PM_PACKAGES_ROOT"
ENVIRONMENT_VARIABLE_FOR_EXTERNAL_DEPENDENCIES_READONLY = "PM_PACKAGES_READ_CACHE"
ENVIRONMENT_VARIABLE_FOR_S3_KEY_ID = "PM_S3_ID"
ENVIRONMENT_VARIABLE_FOR_S3_SECRET_KEY = "PM_S3_KEY"
ENVIRONMENT_VARIABLE_FOR_GTL_USER = "PM_GTL_ID"
ENVIRONMENT_VARIABLE_FOR_GTL_KEY = "PM_GTL_KEY"
ENVIRONMENT_VARIABLE_FOR_INSTALL_PATH = "PM_INSTALL_PATH"
ENVIRONMENT_VARIABLE_FOR_REMOTE_PREFIX = "PM_REMOTE_"
ENVIRONMENT_VARIABLE_FOR_VERBOSITY = "PM_VERBOSITY"
ENVIRONMENT_VARIABLE_FOR_GTL_TOKEN = "NVM_GTLAPI_TOKEN"


REMOTES_MAP = {}
REMOTES_CASCADE_DEFAULT = ()
CACHE_CONFIG = schemaparser.Cache()
CHRONICLE_CONFIG = schemaparser.Chronicle()
PERFORMANCE_CONFIG = schemaparser.Performance()
MAX_DOWNLOAD_THREADS = 10
LINK_OVERWRITES_ANYTHING = False
_SANDBOX_PATH = None


logger = logging.getLogger("packman")


def _get_default_repo_dir():
    # We need to branch on OS because there are different conventions for each
    platform_name = platform.system()
    if platform_name == "Windows":
        file_path = pathlib.PureWindowsPath(os.path.abspath(__file__))
        return file_path.drive + "\\packman-repo"
    elif platform_name == "Darwin":
        # macOS
        return os.path.join(os.path.expanduser("~"), "Library/Application Support/packman-cache")
    elif platform_name == "Linux":
        try:
            cache_root = os.environ["XDG_HOME_CACHE"]
        except KeyError:
            cache_root = os.path.join(os.path.expanduser("~"), ".cache")
        return os.path.join(cache_root, "packman")
    else:
        raise errors.PackmanError("Operating system %r not supported" % platform_name)


def get_repo_dir():
    try:
        return os.environ[ENVIRONMENT_VARIABLE_FOR_EXTERNAL_DEPENDENCIES]
    except KeyError:
        return _get_default_repo_dir()


def get_packages_read_cache_dir():
    return os.environ.get(ENVIRONMENT_VARIABLE_FOR_EXTERNAL_DEPENDENCIES_READONLY)


def get_on_modification_time_hazard_action():
    return CHRONICLE_CONFIG.on_modification_time_hazard


def get_max_download_threads():
    return MAX_DOWNLOAD_THREADS


def is_link_overwrites_anything_enabled():
    return LINK_OVERWRITES_ANYTHING


def set_max_download_threads(num_threads: Optional[int]):
    global MAX_DOWNLOAD_THREADS
    if num_threads is None:
        MAX_DOWNLOAD_THREADS = 1  # default is 1 thread now, disable multithreaded download
    else:
        if num_threads < 0:
            ret = multiprocessing.cpu_count() + num_threads
        else:
            ret = num_threads
        MAX_DOWNLOAD_THREADS = max(1, ret)


def get_cache_settings_from_config_files():
    return CACHE_CONFIG


def get_remote_names_from_config_files():
    """
    Returns the list of remotes names configured in user and packman config files. Returns None if nothing is
    configured.
    :return list:
    """
    return REMOTES_CASCADE_DEFAULT


def get_remote_configs_from_config_files():
    return REMOTES_MAP


def override_attr_from_envvar(obj: object, env_attrname: str, attrvalue: str) -> str:
    """Given an attribute name and value pulled from an environment value, sets the corresponding attribute on the
    given obj.

    Accounts for the fact that the attribute name pulled from the env var cannot have underscores, while the names
    of the obj may.  Also attempts to do basic type casting.

    Returns the name of the attribute set
    """
    # Note - we recreate this attrmap on every call. There shoudn't be a huge number of env var overrides, so this
    # inefficiency should be ok.  We can cache if needed...
    attrmap = {}
    for obj_attrname in dir(obj):
        if obj_attrname.startswith("__") and obj_attrname.endswith("__"):
            # it's a python-reserved name (ie, __dict__), skip it
            continue
        no_underscore_name = obj_attrname.replace("_", "")
        if no_underscore_name in attrmap:
            # This warning will be very noisy if it's hit, but that's ok - it's a packman developer error that we'll
            # want to fix quickly
            logger.warning(
                f"No-underscore attribute name collision on object of type {type(obj).__name__}: "
                "{existing_name!r} and {obj_attrname!r}"
            )
            continue
        attrmap[no_underscore_name] = obj_attrname
    final_attrname = attrmap.get(env_attrname, env_attrname)
    final_attrvalue = attrvalue
    existing_value = getattr(obj, final_attrname, None)
    if existing_value is not None:
        if not isinstance(existing_value, str):
            # try to cast to the same class as the existing obj

            # this casting is a bit fragile - it relies on there being a default value of the appropriate type, and
            # that you can cast from a string using it's constructor - but it handles the main non string use cases
            # I could see (ie, int values, for retry_count / retry_delay / timeout)

            # if we need something more robust, we may have to have a way to declare types of attributes - perhaps
            # convert Transport / Remote to dataclass.dataclass, and read the type hints?
            existing_type = type(existing_value)
            try:
                final_attrvalue = existing_type(attrvalue)
            except Exception:
                logger.warning(
                    f"Unable to convert {type(obj).__name__}.{final_attrname} to {existing_type.__name__}"
                )
    setattr(obj, final_attrname, final_attrvalue)
    return final_attrname


def read_configuration():
    # first verify repo path is absolute
    repo_dir = get_repo_dir()
    if not os.path.isabs(repo_dir):
        raise errors.PackmanError(
            f"An absolute path must be specified for packman packages cache. The path '{repo_dir}' is not absolute."
        )
    file_name = "config.packman.xml"
    file_path = os.path.expanduser(os.path.join("~", file_name))
    configs = []
    if os.path.exists(file_path):
        parser = schemaparser.ConfigParser("user")
        parsed_config = parser.parse_file(file_path)
        if parsed_config:
            configs.append(parsed_config)
        else:
            logger.warning(f"Failed to parse config file at '{file_path}'")

    try:
        install_path = os.environ[ENVIRONMENT_VARIABLE_FOR_INSTALL_PATH]
    except KeyError:
        pass
    else:
        file_path = os.path.join(install_path, file_name)
        if os.path.exists(file_path):
            parser = schemaparser.ConfigParser("packman")
            parsed_config = parser.parse_file(file_path)
            if parsed_config:
                configs.append(parsed_config)
            else:
                logger.warning(f"Failed to parse config file at '{file_path}'")

    remote_configs = {}
    remote_order = []
    settings = {}
    cache_config = schemaparser.Cache()
    chronicle_config = schemaparser.Chronicle()
    perf_config = schemaparser.Performance()
    for parsed_config in configs:
        cache_config.merge(parsed_config.cache)
        chronicle_config.merge(parsed_config.chronicle)
        perf_config.merge(parsed_config.performance)
        remote_order.extend(parsed_config.remotes)
        remote_map = parsed_config.get_remote_configs()
        remote_configs.update(remote_map)
        settings.update(parsed_config.settings)

    # override remote config with env vars:
    env_remotes = {}
    for var_name in list(os.environ):
        if var_name.startswith(ENVIRONMENT_VARIABLE_FOR_REMOTE_PREFIX):
            components = var_name.split("_")
            if len(components) < 4 or len(components[-1]) == 0:
                logger.warning(
                    f"Environment variable '{var_name}' is malformed and will be ignored"
                )
                os.environ.pop(var_name)  # we remove it so it doesn't produce more errors
                continue
            attribute = components[-1].lower()
            # the -1 accounts for the underscore (_) preceding the attribute name
            remote_name = var_name[
                len(ENVIRONMENT_VARIABLE_FOR_REMOTE_PREFIX) : -len(attribute) - 1
            ]
            remote_name = remote_name.lower()
            if remote_name in env_remotes:
                env_remote = env_remotes[remote_name]
            else:
                env_remote = {}
                env_remotes[remote_name] = env_remote
            env_remote[attribute] = os.environ[var_name]

    for namespace_name, remote in remote_configs.items():
        name = namespace_name.split(":")[1]
        name = utils.create_valid_shell_variable_name(name)
        if name.lower() in env_remotes:
            env_remote = env_remotes[name]
            for attribute_key, attribute_value in env_remote.items():
                overrode_name = override_attr_from_envvar(remote, attribute_key, attribute_value)
                # The above is for backwards compat - the code below handles the new transports
                for tp in remote.transports_map.values():
                    overrode_name = override_attr_from_envvar(tp, attribute_key, attribute_value)
                logger.info(
                    f"Overrode attribute '{overrode_name}' on remote '{namespace_name}' from environment variable"
                )

    global CACHE_CONFIG
    CACHE_CONFIG = cache_config
    global CHRONICLE_CONFIG
    CHRONICLE_CONFIG = chronicle_config
    global PERFORMANCE_CONFIG
    PERFORMANCE_CONFIG = perf_config
    set_max_download_threads(perf_config.max_download_threads)
    global REMOTES_MAP
    REMOTES_MAP = remote_configs
    global REMOTES_CASCADE_DEFAULT
    REMOTES_CASCADE_DEFAULT = remote_order

    for k, v in settings.items():
        if k == "linkOverwritesAnything":
            global LINK_OVERWRITES_ANYTHING
            LINK_OVERWRITES_ANYTHING = v

    stats.init_file()


def is_sandbox_mode():
    return get_sandbox_path() != ""


def get_sandbox_path():
    global _SANDBOX_PATH
    if _SANDBOX_PATH is None:
        _SANDBOX_PATH = os.getenv(env.VARIABLE_FOR_SANDBOX_PACKAGES, "")
    return _SANDBOX_PATH
