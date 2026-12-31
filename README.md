[![Github CI Status](https://github.com/iwsfutcmd/unicodedataplus/workflows/Tests/badge.svg)](https://github.com/iwsfutcmd/unicodedataplus/actions?query=workflow%3A%22Tests%22)
[![PyPI](https://img.shields.io/pypi/v/unicodedataplus.svg)](https://pypi.org/project/unicodedataplus/)

unicodedataplus
============

Drop-in replacement for `unicodedata` with extensions for additional Unicode properties.

Install with `python -m pip install unicodedataplus` on CPython or PyPy 3.10 or later.
Building from source requires a C compiler and Python development headers.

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

### Binary properties

These predicates take one character and return a boolean.

* `is_default_ignorable(chr)` tests `Default_Ignorable_Code_Point`.
* `is_variation_selector(chr)` tests `Variation_Selector`.
* `is_diacritic(chr)` tests `Diacritic`.
* `is_ideographic(chr)` tests `Ideographic`.
* `is_unified_ideograph(chr)` tests `Unified_Ideograph`.
* `is_noncharacter(chr)` tests `Noncharacter_Code_Point`.
* `is_bidi_control(chr)` tests `Bidi_Control`.
* `is_join_control(chr)` tests `Join_Control`.
* `is_white_space(chr)` tests `White_Space`.

`is_white_space()` uses the Unicode White_Space property. For example,
U+001C passes Python’s `str.isspace()` but fails `is_white_space()`.
`is_default_ignorable()` includes reserved code points. Characters such as
variation selectors and joiners can affect rendering even when this returns true.

### Joining properties

`joining_type(chr)` and `joining_group(chr)` return the long Unicode values.
For example, `ب` has type `Dual_Joining` and group `Beh`. The defaults are
`Non_Joining` and `No_Joining_Group`.

### Bidirectional mappings

`bidi_paired_bracket(chr)` and `bidi_mirroring_glyph(chr)` return a single
character or Python `None` when there is no mapping. For example, `≤` has
mirroring glyph `≥` and no paired bracket. `bidi_paired_bracket_type(chr)`
returns the string `"Open"`, `"Close"` or `"None"`.

### Character name aliases

`name_aliases(chr)` returns a list of `(alias, type)` pairs in the order
specified by `NameAliases.txt`, or an empty list when no alias exists.
For example, `name_aliases("\0")` returns
`[("NULL", "control"), ("NUL", "abbreviation")]`.

### Radical and stroke counts

`radical_strokes(chr)` returns every `(Kangxi radical number, residual strokes)`
pair from Unihan `kRSUnicode` in source order. For example, `radical_strokes("㚇")`
returns `[(35, 6), (66, 6)]`. Residual counts can be negative. Characters with
no entry return an empty list.

Pass `include_variants=True` to include the number of apostrophes in the Unihan
radical notation as a third integer. For example, the entry `120'.3` becomes
`(120, 3, 1)`. Zero indicates the traditional radical.

### Hangul syllable type

`hangul_syllable_type(chr)` returns `L`, `V` or `T` for conjoining jamo,
`LV` or `LVT` for precomposed Hangul syllables, and `NA` otherwise.

### Property value aliases

The nine binary properties listed above use `True` and `False` as keys. For example,
`property_value_by_alias["is_diacritic"]["Y"]` returns `True`.

The dictionaries `property_value_aliases` and `property_value_by_alias` also cover Hangul syllable type, paired bracket type, joining type, joining group, bidirectional class, category, East Asian width, script, block, age, grapheme cluster break, word break, sentence break, line break, vertical orientation, Indic conjunct break, Indic positional category and Indic syllabic category.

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

### Sources and licenses

This [Apache-2.0](https://github.com/iwsfutcmd/unicodedataplus/blob/master/LICENSE)
project was forked from [unicodedata2](https://github.com/mikekap/unicodedata2).
It adapts [CPython](https://github.com/iwsfutcmd/unicodedataplus/blob/master/LICENSE.cpython)'s
Unicode extension and table generator to support multiple Python versions and
PyPy, expose additional properties, and incorporate Unihan numeric values.
The generated tables use [Unicode data](https://www.unicode.org/license.txt).
The distributions include the notices in `LICENSE`, `LICENSE.cpython` and
`LICENSE.unicode`.
