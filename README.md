[![Github CI Status](https://github.com/iwsfutcmd/unicodedataplus/workflows/Tests/badge.svg)](https://github.com/iwsfutcmd/unicodedataplus/actions?query=workflow%3A%22Tests%22)
[![PyPI](https://img.shields.io/pypi/v/unicodedataplus.svg)](https://pypi.org/project/unicodedataplus/)

unicodedataplus
============

Drop-in replacement for `unicodedata` with extensions for additional Unicode properties.

The package uses [Unicode 18.0.0](https://www.unicode.org/versions/Unicode18.0.0/) independently of the Python runtime. It backports CPython’s `iter_graphemes()`, `isxidstart()`, `isxidcontinue()` and `extended_pictographic()` functions.

```python
>>> import unicodedataplus as u
>>> [(str(s), s.start, s.end) for s in u.iter_graphemes("a\u0301b")]
[('á', 0, 2), ('b', 2, 3)]
>>> u.lookup("jurchen character-18e00") == chr(0x18E00)
True
```

### Supported Unicode properties

* Script: `script(chr)`
* Script Extensions: `script_extensions(chr)`
* Block: `block(chr)`
* Indic Conjunct Break: `indic_conjunct_break(chr)`
* Indic Positional Category: `indic_positional_category(chr)`
* Indic Syllabic Category: `indic_syllabic_category(chr)`
* Grapheme Cluster Break: `grapheme_cluster_break(chr)`
* Word Break: `word_break(chr)`
* Sentence Break: `sentence_break(chr)`
* Line Break: `line_break(chr)`
* Vertical Orientation: `vertical_orientation(chr)`
* Age: `age(chr)`
* Total Strokes (CJK): `total_strokes(chr, source='G')`
  * source='G' = Simplified stroke count. source='T' = Traditional stroke count.
* Emoji: `is_emoji(chr)`
* Emoji Presentation: `is_emoji_presentation(chr)`
* Emoji Modifier: `is_emoji_modifier(chr)`
* Emoji Modifier Base: `is_emoji_modifier_base(chr)`
* Emoji Component: `is_emoji_component(chr)`
* Extended Pictographic: `is_extended_pictographic(chr)`

Additionally, two dictionaries (`property_value_aliases` and `property_value_by_alias`) are provided for Property Value Alias lookup.
The dictionaries cover bidirectional class, category, East Asian width, script, block, age, grapheme cluster break, word break, sentence break, line break, vertical orientation, Indic conjunct break, Indic positional category and Indic syllabic category.

Use the function name and its result to find the corresponding Unicode aliases.

```python
>>> u.property_value_aliases["word_break"][u.word_break("A")]
['LE']
>>> u.property_value_by_alias["word_break"]["LE"]
'ALetter'
>>> u.property_value_by_alias["age"]["NA"]
'Unassigned'
```

For blocks, `property_value_aliases["block"]` accepts both the name returned by `block()` and the Unicode property value spelling. For example, `"Basic Latin"` and `"Basic_Latin"` both give `["ASCII"]`. The reverse lookup for `"ASCII"` still returns `"Basic_Latin"`.

Package versions match Unicode releases. For example, `unicodedataplus==18.0.0` uses Unicode 18.0.0. The `numeric()` function also includes Tày, Vietnamese and Zhuang numeric values from Unihan.

### Unicode 3.2 compatibility

Use `ucd_3_2_0` for CPython's legacy Unicode database API. The extra methods already available on this object, such as `script()`, `block()` and `total_strokes()`, use the current package data. Its two alias dictionaries also use current data. For example, a character added after 3.2 can have a script even when `ucd_3_2_0.category()` reports it as unassigned.

Forked from https://github.com/mikekap/unicodedata2
