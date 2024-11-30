import sys

try:
    from packman._vendor import chardet
except ImportError:
    import warnings

    import charset_normalizer as chardet

    warnings.filterwarnings("ignore", "Trying to detect", module="charset_normalizer")

# This code exists for backwards compatibility reasons.
# I don't like it either. Just look the other way. :)

for package in ("urllib3", "idna", "chardet"):
    vendored_package = f"packman._vendor.{package}"
    locals()[package] = __import__(vendored_package)
    # This traversal is apparently necessary such that the identities are
    # preserved (requests.packages.urllib3.* is urllib3.*)
    for mod in list(sys.modules):
        if mod == package or mod.startswith(f"{package}."):
            sys.modules[f"requests.packages.{mod}"] = sys.modules[mod]
        if mod == vendored_package or mod.startswith(f"{vendored_package}."):
            unprefixed_mod = mod[len("packman._vendor."):]
            sys.modules["packman._vendor.requests.packages.{unprefixed_mod}"] = sys.modules[mod]

# Kinda cool, though, right?
