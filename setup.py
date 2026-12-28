import sys

from setuptools import Extension, setup

module_sources = ["unicodedataplus/unicodedata.c", "unicodedataplus/unicodectype.c"]
if hasattr(sys, "pypy_version_info"):
    module_sources.append("unicodedataplus/pypy_ctype.c")

setup(ext_modules=[Extension("unicodedataplus", sources=module_sources)])
