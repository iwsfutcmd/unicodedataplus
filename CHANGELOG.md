# Changelog

## 18.0.0
 - Add wheels for Linux ARM64 (thanks to Tamir Duberstein) and Intel macOS.
 - Include the CPython and Unicode license notices in wheels and source distributions.
 - Include Tày numeric values from Unihan in `numeric()`.
 - Upgrade the Unicode database, Unihan, emoji and grapheme segmentation rules to Unicode 18.0.0.
 - Generate character name ranges from the database. Support Tangut, Jurchen and Small Seal names and case-insensitive lookup for derived names and Hangul syllables.
 - Return Hangul decomposition mappings, Unicode bidirectional defaults and block names for reserved code points where applicable.
 - Preserve Unicode line break, vertical orientation and age values for reserved code points and noncharacters. Accept names returned by `block()` in `property_value_aliases["block"]`.
 - Backport CPython’s faster normalization for long runs of combining marks and fixes to memory handling in normalization and the Unicode name C API.
 - Build wheels for current CPython and PyPy releases and prevent direct construction of internal types on PyPy.
 - Make grapheme segment bounds read-only and fix garbage collection of grapheme iterators and segments.
 - Add nine binary Unicode properties including default ignorables, ideographs, controls and whitespace.
 - Expose joining type and joining group with property value aliases.
 - Add bidirectional paired brackets, bracket types and mirroring glyphs.
 - Expose character name aliases and their types with `name_aliases()`.
 - Expose all Unihan radical and residual stroke counts, with optional radical variants.
 - Expose Hangul syllable types and their aliases.
 - Add property value aliases for age, grapheme, word, sentence and line breaks, vertical orientation and the three Indic properties.
 - Fix ownership of the alias dictionaries on `ucd_3_2_0`. Its existing extension methods now read the same current tables as the module.
 - Correct historical numeric values in `ucd_3_2_0`. Keep `iter_graphemes`, `isxidstart`, `isxidcontinue`, `grapheme_cluster_break`, `indic_conjunct_break` and `extended_pictographic` on the module only.

## 17.0.0
 - Upgrade to Unicode 17.0.0
 - Incorporate updates from unicodedata from Python 3.15

## 16.0.0-1
 - Added word, sentence, and line break properties
 - Made compatible with Python 3.13

## 16.0.0
 - Upgrade to Unicode 16.0.0
 - Fixed total_strokes() to allow selection by source (currently just 'G' and 'T')

## 15.1.0
 - Upgrade to Unicode 15.1.0
 - Add indic_conjunct_break property

## 15.0.0-2
 - Add age property

## 15.0.0-1
 - Add vertical orientation property

## 15.0.0
 - Upgrade to Unicode 15.0.0

## 14.0.0-2
 - Added Emoji properties
## 14.0.0-1
 - Added Python3.10 and PyPy support
## 14.0.0
 - Upgrade to Unicode 14.0.0
## 13.0.0-2
 - Added grapheme cluster break property

## 13.0.0-1
 - Fixed pre-Python 3.8 compatibility problems

## 13.0.0
 - Upgrade to Unicode 13.0.0

## 12.1.0
 - Upgrade to Unicode 12.1.0
 - Added property value alias lookup
 - Added script extensions, indic positional categories, and indic syllabic categories lookup.

## 12.0.0
 - Forked from unicodedata2
 - Added script, block and total strokes lookup

## 11.0.0
 - Upgrade to Unicode 11.0.0
 - Remove Python 3.3 support as wheel no longer supports Python 3.3.

## 10.0.0-2
 - Wheel for Python 3.6

## 10.0.0
 - Upgrade to Unicode 10.0.0
 - Remove Python 2.6 support as wheel no longer supports Python 2.6.

## 9.0.0-4
 - Re-releasing 9.0.0-3 because pypi doesn't handle bad internet connections well.

## 9.0.0-3
 - Add binary packages for all platforms. Patch by Cosimo Lupo (anthrotype).

## 9.0.0-2
 - Python 3 support
 - Fix incorrect digitification caused by using the underlying Python's Unicode tables.

## 9.0.0
 - Upgrade to Unicode 9.0.0

## 8.0.0
 - Upgrade to Unicode 8.0.0

## 7.0.0-2
 - Compiles under Python 2.6 (and older 2.7). Patch by John Vandenberg. Fixes #2
 - Runs regular Unicodedata tests. Adds travis and appveyor CI. Patch by John Vandenberg (jayvdb).

## 7.0.0
 - Initial release
