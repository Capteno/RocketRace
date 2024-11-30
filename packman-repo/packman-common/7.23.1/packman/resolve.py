import os
from typing import Optional, Iterable, Dict, Mapping, Union

from . import main
from . import schemaparser
from . import errors
from . import packager
from . import sentry


def _locate_package(
    package_name: str,
    package_version: str = None,
    remote_names: Iterable[str] = None,
    remote_configs: Mapping[str, schemaparser.Remote] = None,
    exclude_local: bool = False,
    exclude_remote: bool = False,
) -> Dict[str, str]:
    ret = {}
    if not exclude_local and package_version:
        status, install_path = packager.get_package_install_info(package_name, package_version)
        if status == packager.STATUS_INSTALLED:
            ret["local_path"] = install_path.replace(
                os.path.sep, "/"
            )  # always use unix path on the boundary
    if not exclude_remote:
        main.raise_if_remote_names_empty(remote_names)
        for remote_name in remote_names:
            remote_config = main.get_remote_config_from_name(remote_name, remote_configs)
            tp = main.create_transport(remote_config)
            if tp:
                # see if package exists on remote
                remote_filename, remote_key = tp.get_download_info_for_package(
                    package_name, package_version
                )
                if remote_key:
                    ret["remote_filename"] = remote_filename
                    ret["remote_url"] = tp.convert_download_id_to_url(remote_key)
                    break
    return ret


def resolve(
    name: str,
    package_version: Optional[str] = None,
    remotes: Optional[Iterable[str]] = None,
    project_path: Optional[str] = None,
    exclude_local: Optional[bool] = False,
    exclude_remote: Optional[bool] = False,
) -> Dict[str, str]:
    """Returns a dict with resolved locations for the package with
    1. `name` and `package_version`, or
    2. the package pointed to by label with name `name` if `package_version` is not provided and label exists, or
    3. the package identified by `name` only if `package_version` is not provided and label does not exist.
    By default the dict contains keys `local_path`, `remote_filename` and `remote_url` with values that specify locations
    for where the package was found.
    If the package is not found locally no `local_path` is provided, similarly for `remote_*`.
    Either search can be excluded by setting the `exclude_local` and `exclude_remote` booleans. The iterable `remotes`
    can be used to explicitly specify the remotes to search. If not provided the default search order from the
    environment is used. Raises PackmanErrorFileNotFound if the label or package is not found.
    """
    remote_names, remote_configs = main.get_remote_names_and_configs(remotes, project_path)
    if package_version:
        package_name = name
    else:
        main.raise_if_remote_names_empty(remote_names)
        # if no version, check for a label and proccess it as such.
        try:
            package_name, package_version = main.process_label(
                name, remote_names=remote_names, remotes=remote_configs, cache_expiration=0
            )
        except errors.PackmanErrorFileNotFound:
            # treat it as a package with no version (since label was not found):
            package_name = name
    # we are now ready to locate the package
    return _locate_package(
        package_name, package_version, remote_names, remote_configs, exclude_local, exclude_remote
    )


@sentry.transaction
def resolve_cmd(
    name,
    package_version=None,
    remotes=None,
    project_path=None,
    exclude: Optional[str] = None,
    **kwargs,
):
    exclude_remote = False
    exclude_local = False
    if exclude:
        if exclude == "remote":
            exclude_remote = True
        elif exclude == "local":
            exclude_local = True
        else:
            raise errors.PackmanError(
                f"Resolve command option 'exclude' can only accept 'remote' or 'local' as arguments; '{exclude}' was given"
            )
    ret = resolve(name, package_version, remotes, project_path, exclude_local, exclude_remote)
    if not exclude_local:
        try:
            print(ret["local_path"])
        except KeyError:
            pass
    if not exclude_remote:
        try:
            print(ret["remote_url"])
        except KeyError:
            pass
    if not ret:
        if package_version:
            msg = f"Package '{name}' at version '{package_version}' not found"
        else:
            msg = f"Label '{name}' not found"
        raise errors.PackmanErrorFileNotFound(msg)


def resolve_dependency(
    name: str,
    project_path: str,
    platform: str = None,
    tokens: Mapping[str, str] = None,
    remotes: Iterable[str] = None,
    exclude_local: bool = False,
    exclude_remote: bool = False,
) -> Dict[str, str]:
    """Returns a dict with resolved locations for the dependency named `name` from project `project_path` for
    platform 'platform' (if provided) and tokens replaced using mapping in `tokens` (if provided).
    By default the dict contains keys `local_path` and `remote_url` with values that specify locations for where
    the package was found. If the
    package is not found locally no `local_path` is provided, similarly for `remote_url`. Either search can be excluded
    by setting the `exclude_local` and `exclude_remote` booleans.
    The iterable `remotes` can be used to explicitly
    specify the remotes to search. If not provided the default search order from the project file and environment is used.
    """
    project = main.parse_project_file(project_path, None, tokens, platform)
    remote_names, remote_configs = main.get_remote_names_and_configs_with_parsed_project(
        remotes, project
    )
    deps = project.get_dependencies(platform)
    try:
        dep = deps[name]
    except KeyError:
        raise errors.PackmanError(
            f"Dependency '{name}' not found in project '{project_path}' - cannot resolve!"
        )
    child = dep.children[0]
    if hasattr(child, "remotes") and child.remotes:
        if remotes:
            remote_names.extend(child.remotes)
        else:
            new_order = child.remotes.copy()
            new_order.extend(remote_names)
            remote_names = new_order
    if isinstance(child, schemaparser.Label):
        main.raise_if_remote_names_empty(remote_names)
        package_name, package_version = main.process_label(
            child.name, remote_names=remote_names, remotes=remote_configs, cache_expiration=0
        )
    elif isinstance(child, schemaparser.Package):
        package_name = child.name
        package_version = child.version
    elif isinstance(child, schemaparser.Source):
        if exclude_local:
            return {}
        else:
            return {"local_path": child.path}
    else:
        raise errors.PackmanError(
            f"Dependency '{name}' resolves to {type(child)} which is not supported for this operation!"
        )

    return _locate_package(
        package_name, package_version, remote_names, remote_configs, exclude_local, exclude_remote
    )


def resolve_dependency_on_remote(
    name: str,
    project_path: str,
    remote_config: schemaparser.Remote,
    platform: str = None,
    tokens: Mapping[str, str] = None,
) -> Union[str, None]:
    """Returns a path to the resolved location for the dependency named `name` from project `project_path` for
    platform 'platform' (if provided) and tokens replaced using mapping in `tokens` (if provided) on remote
    `remote_config`.
    If the dependency is *not* found on the provided remote a None object is returned.
    """
    project = main.parse_project_file(project_path, None, tokens, platform)
    deps = project.get_dependencies(platform)
    try:
        dep = deps[name]
    except KeyError:
        raise errors.PackmanError(
            f"Dependency '{name}' not found in project '{project_path}' - cannot resolve!"
        )
    child = dep.children[0]
    if isinstance(child, schemaparser.Label):
        remote_configs = {remote_config.name: remote_config}
        remote_names = [remote_config.name]
        package_name, package_version = main.process_label(
            child.name, remote_names=remote_names, remotes=remote_configs, cache_expiration=0
        )
    elif isinstance(child, schemaparser.Package):
        package_name = child.name
        package_version = child.version
    else:
        raise errors.PackmanError(
            f"Dependency '{name}' resolves to {type(child)} - only package and label types are supported!"
        )
    tp = main.create_transport(remote_config)
    if not tp:
        raise errors.PackmanError(
            f"Could not resolve path for remote '{remote_config.name}' because proper transport could not be created!"
        )
    else:
        return tp.get_package_url(package_name, package_version)
