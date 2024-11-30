# Alias the silly Windows cp65001 codepage to utf-8
import codecs

codecs.register(lambda name: codecs.lookup("utf-8") if name == "cp65001" else None)

import locale

try:
    CONSOLE_ENCODING = locale.getdefaultlocale()[1]  # cp1252 for windows, utf8 for linux and mac
except ValueError:
    CONSOLE_ENCODING = "utf8"  # this is to handle macOS shenanigans
if not CONSOLE_ENCODING:
    CONSOLE_ENCODING = "utf8"
