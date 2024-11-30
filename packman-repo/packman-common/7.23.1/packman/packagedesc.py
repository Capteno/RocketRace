import utils


from _vendor import tomli as toml


class PackageDesc:
    def __init__(self) -> None:
        self.runtime = None
        self.linktime = None
        self.compiletime = None
