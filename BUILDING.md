# Updating

## Tracking CPython

Use CPython's `main` branch as the baseline for shared behavior. Review changes to [Modules/unicodedata.c](https://github.com/python/cpython/commits/main/Modules/unicodedata.c), [Tools/unicode/makeunicodedata.py](https://github.com/python/cpython/commits/main/Tools/unicode/makeunicodedata.py), [Objects/unicodectype.c](https://github.com/python/cpython/commits/main/Objects/unicodectype.c) and [Lib/test/test_unicodedata.py](https://github.com/python/cpython/commits/main/Lib/test/test_unicodedata.py) together. The Unicode 18 update used [CPython ba61370](https://github.com/python/cpython/tree/ba6137010ab7c9b65231da2ed90558d90abd2403) as its baseline.

Keep upstream code intact where possible. Preserve the additional properties and Unihan numeric values, and isolate compatibility code for older Python versions and PyPy. When comparing the full database checksum with CPython, account for `kTayNumeric`, `kVietnameseNumeric` and `kZhuangNumeric`. The Unicode 3.2 checksum should match directly.

Check [CPython release status](https://devguide.python.org/versions/), [PyPy releases](https://pypy.org/download.html) and [cibuildwheel coverage](https://cibuildwheel.pypa.io/en/stable/) when updating the build matrix. Verify installation from the source distribution as well as wheel builds.

## Bumping Unicode version

1. Set `UNIDATA_VERSION` in `makeunicodedata.py` and the package version in `pyproject.toml`.
2. Check for new named ranges in `UnicodeData.txt`. Add any new naming conventions to `derived_name_range_names`. The generator reads range boundaries directly from the data.
3. Run `python makeunicodedata.py` from the repository root. It caches the source files under `data/`. Commit the five generated `*_db.h` headers.
4. In a fresh virtual environment, run `python -m pip install -e .`. Repeat after editing C sources or regenerating headers.
5. Add tests for new characters and changed properties. Verify the results against the release files before updating the checksum in `tests/test_unicodedataplus.py`.

Run `python -m unittest` for the offline suite. To include the conformance tests, supply the matching UCD and Unihan archives. CI runs these tests once on Linux before publication. The wheel tests remain offline.

```sh
mkdir -p data
version=$(python -c 'import unicodedataplus as u; print(u.unidata_version)')
curl -fL "https://www.unicode.org/Public/$version/ucd/UCD.zip" -o "data/UCD-$version.zip"
curl -fL "https://www.unicode.org/Public/$version/ucd/Unihan.zip" -o "data/Unihan-$version.zip"
UCD_ZIP="data/UCD-$version.zip" UNIHAN_ZIP="data/Unihan-$version.zip" python -m unittest
```

For the optional Unicode 3.2 normalization check, also set `UCD_3_2_NORMALIZATION` to the path of `Lib/test/NormalizationTest-3.2.0.txt` in a CPython checkout.

## Building and publishing distributions

Run these commands in a clean checkout and a fresh virtual environment.

```sh
python -m pip install build twine
python -m build
python -m twine check --strict dist/*
```

The default build creates a source distribution and builds a wheel from it.
When updating upstream sources, check `LICENSE.cpython` against the pinned
CPython revision and `LICENSE.unicode` against the Unicode release.

The Tests workflow runs on pull requests, pushes to `master` and tag pushes.
It checks Unicode conformance from the source distribution, builds and tests
wheels, then checks the collected distributions with Twine. Linux ARM64 builds
use a native runner. The macOS runner tests Intel wheels under Rosetta.

**Pushing a tag triggers publication to PyPI.** Verify the package version,
changelog and CI results before tagging the reviewed commit (for example,
`v18.0.0`). Only the publish step uses the `PYPI_PASSWORD` repository secret,
which holds a PyPI API token. It uploads the same artifacts checked by CI.

## Rebuilding `unicodedata.c.h`

`unicodedata.c.h` (and `unicodedata.3.12.c.h`) are built using `cpython`'s Argument Clinic. 

To generate them, make sure the `cpython` repo is cloned somewhere, and run `./generate_headers.sh path_to_cpython_repo`

