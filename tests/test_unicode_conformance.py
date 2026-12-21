"""Compare the compiled extension with independent UCD and Unihan archives."""

from collections import defaultdict
import os
import unittest
from zipfile import ZipFile

import unicodedataplus as u


def records(archive, filename):
    for line in archive.read(filename + '.txt').decode('utf-8').splitlines():
        line = line.partition('#')[0].strip()
        if line:
            yield [field.strip() for field in line.split(';')]


def codepoints(span):
    start, _, last = span.partition('..')
    return range(int(start, 16), int(last or start, 16) + 1)


@unittest.skipUnless(os.environ.get('UCD_ZIP'), 'set UCD_ZIP to the Unicode archive')
class UnicodeConformanceTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.archive = ZipFile(os.environ['UCD_ZIP'])
        cls.addClassCleanup(cls.archive.close)
        header = cls.archive.read('PropertyValueAliases.txt').splitlines()[0]
        if u.unidata_version.encode() not in header:
            raise ValueError('UCD archive does not match the extension')

    def check_values(self, func, expected):
        for cp, value in enumerate(expected):
            actual = func(chr(cp))
            if actual != value:
                self.fail(f'{func.__name__} U+{cp:04X}: expected {value!r}, got {actual!r}')

    def test_binary_properties(self):
        properties = {
            'DerivedCoreProperties': {
                'Default_Ignorable_Code_Point': u.is_default_ignorable,
            },
            'PropList': {
                'Variation_Selector': u.is_variation_selector,
                'Diacritic': u.is_diacritic,
                'Ideographic': u.is_ideographic,
                'Unified_Ideograph': u.is_unified_ideograph,
                'Noncharacter_Code_Point': u.is_noncharacter,
                'Bidi_Control': u.is_bidi_control,
                'Join_Control': u.is_join_control,
                'White_Space': u.is_white_space,
            },
            'emoji/emoji-data': {
                'Emoji': u.is_emoji,
                'Emoji_Presentation': u.is_emoji_presentation,
                'Emoji_Modifier': u.is_emoji_modifier,
                'Emoji_Modifier_Base': u.is_emoji_modifier_base,
                'Emoji_Component': u.is_emoji_component,
                'Extended_Pictographic': u.is_extended_pictographic,
            },
        }
        for filename, funcs in properties.items():
            values = {prop: bytearray(0x110000) for prop in funcs}
            for span, prop, *_ in records(self.archive, filename):
                if prop in values:
                    for cp in codepoints(span):
                        values[prop][cp] = 1
            for prop, func in funcs.items():
                with self.subTest(prop=prop):
                    self.assertIn(1, values[prop])
                    self.check_values(func, values[prop])

    def test_enumerated_properties(self):
        aliases = list(records(self.archive, 'PropertyValueAliases'))
        joining = {short: long for tag, short, long, *_ in aliases if tag == 'jt'}
        scripts = {long: short for tag, short, long, *_ in aliases if tag == 'sc'}
        for filename, func, default in (
            ('Scripts', u.script, 'Unknown'),
            ('IndicPositionalCategory', u.indic_positional_category, 'NA'),
            ('IndicSyllabicCategory', u.indic_syllabic_category, 'Other'),
            ('DerivedCoreProperties', u.indic_conjunct_break, 'None'),
            ('auxiliary/GraphemeBreakProperty', u.grapheme_cluster_break, 'Other'),
            ('auxiliary/WordBreakProperty', u.word_break, 'Other'),
            ('auxiliary/SentenceBreakProperty', u.sentence_break, 'Other'),
            ('extracted/DerivedJoiningType', u.joining_type, 'Non_Joining'),
            ('extracted/DerivedJoiningGroup', u.joining_group, 'No_Joining_Group'),
            ('HangulSyllableType', u.hangul_syllable_type, 'NA'),
        ):
            expected = [default] * 0x110000
            for span, value, *fields in records(self.archive, filename):
                if filename == 'DerivedCoreProperties':
                    if value != 'InCB':
                        continue
                    value, = fields
                if filename == 'extracted/DerivedJoiningType':
                    value = joining[value]
                for cp in codepoints(span):
                    expected[cp] = value
            self.check_values(func, expected)
            if filename == 'Scripts':
                extensions = [scripts[value] for value in expected]
        for span, value in records(self.archive, 'ScriptExtensions'):
            for cp in codepoints(span):
                extensions[cp] = value
        self.check_values(u.script_extensions, map(str.split, extensions))

    def test_bidi_mappings(self):
        pairs = [None] * 0x110000
        kinds = ['None'] * 0x110000
        for cp, partner, kind in records(self.archive, 'BidiBrackets'):
            pairs[int(cp, 16)] = chr(int(partner, 16))
            kinds[int(cp, 16)] = {'o': 'Open', 'c': 'Close'}[kind]
        self.check_values(u.bidi_paired_bracket, pairs)
        self.check_values(u.bidi_paired_bracket_type, kinds)
        mirrors = [None] * 0x110000
        for cp, glyph in records(self.archive, 'BidiMirroring'):
            mirrors[int(cp, 16)] = chr(int(glyph, 16))
        self.check_values(u.bidi_mirroring_glyph, mirrors)

    def test_value_aliases(self):
        properties = {
            'age': 'age', 'GCB': 'grapheme_cluster_break', 'WB': 'word_break',
            'SB': 'sentence_break', 'lb': 'line_break', 'vo': 'vertical_orientation',
            'InCB': 'indic_conjunct_break', 'InPC': 'indic_positional_category',
            'InSC': 'indic_syllabic_category', 'jt': 'joining_type',
            'jg': 'joining_group', 'bpt': 'bidi_paired_bracket_type',
            'hst': 'hangul_syllable_type', 'DI': 'is_default_ignorable',
            'VS': 'is_variation_selector', 'Dia': 'is_diacritic',
            'Ideo': 'is_ideographic', 'UIdeo': 'is_unified_ideograph',
            'NChar': 'is_noncharacter', 'Bidi_C': 'is_bidi_control',
            'Join_C': 'is_join_control', 'WSpace': 'is_white_space',
        }
        for tag, *names in records(self.archive, 'PropertyValueAliases'):
            if tag not in properties:
                continue
            prop = properties[tag]
            forward = u.property_value_aliases[prop]
            reverse = u.property_value_by_alias[prop]
            if prop.startswith('is_'):
                key = names[0] == 'Y'
            else:
                keys = set(names).intersection(forward)
                self.assertEqual(len(keys), 1, (prop, names))
                key = keys.pop()
                names.remove(key)
            self.assertEqual(forward[key], names)
            for alias in names:
                self.assertEqual(reverse[alias], key)

    def test_name_aliases(self):
        aliases = defaultdict(list)
        for cp, name, kind in records(self.archive, 'NameAliases'):
            aliases[int(cp, 16)].append((name, kind))
            self.assertEqual(u.lookup(name), chr(int(cp, 16)))
        self.check_values(u.name_aliases, (aliases.get(cp, []) for cp in range(0x110000)))


@unittest.skipUnless(os.environ.get('UNIHAN_ZIP'), 'set UNIHAN_ZIP to the Unihan archive')
class UnihanConformanceTest(unittest.TestCase):
    def test_strokes(self):
        with ZipFile(os.environ['UNIHAN_ZIP']) as archive:
            lines = archive.read('Unihan_IRGSources.txt').decode('utf-8').splitlines()
        self.assertIn('# Unicode Version ' + u.unidata_version, lines[:10])
        radicals = {}
        strokes = {}
        for line in lines:
            if not line.startswith('U+'):
                continue
            code, field, value = line.split('\t')
            cp = int(code[2:], 16)
            if field == 'kTotalStrokes':
                counts = list(map(int, value.split()))
                strokes[cp] = (counts[0], counts[-1])
            elif field == 'kRSUnicode':
                entries = []
                for token in value.split():
                    radical, residual = token.split('.')
                    entries.append((int(radical.split("'")[0]), int(residual),
                                    radical.count("'")))
                radicals[cp] = entries
        self.assertTrue(radicals and strokes)
        for cp in range(0x110000):
            char = chr(cp)
            expected = radicals.get(cp, [])
            if u.radical_strokes(char, include_variants=True) != expected:
                self.fail(f'kRSUnicode variants differ at U+{cp:04X}')
            if u.radical_strokes(char) != [entry[:2] for entry in expected]:
                self.fail(f'kRSUnicode differs at U+{cp:04X}')
            actual = (u.total_strokes(char, 'G'), u.total_strokes(char, 'T'))
            if actual != strokes.get(cp, (0, 0)):
                self.fail(f'kTotalStrokes differs at U+{cp:04X}')
