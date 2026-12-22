"""Tests for the module-only additions to unicodedataplus."""

import unittest

import unicodedataplus as u


class PropertyTest(unittest.TestCase):
    def check_api(self, *funcs):
        for func in funcs:
            with self.subTest(func=func.__name__):
                self.assertFalse(hasattr(u.ucd_3_2_0, func.__name__))
                for invalid in ('', 'ab', b'a', 65, None):
                    self.assertRaises(TypeError, func, invalid)

    def test_binary_properties(self):
        examples = (
            (u.is_default_ignorable, 0x2065),
            (u.is_variation_selector, 0xe0100),
            (u.is_diacritic, 0x301),
            (u.is_ideographic, 0x3007),
            (u.is_unified_ideograph, 0x4e00),
            (u.is_noncharacter, 0x10ffff),
            (u.is_bidi_control, 0x202e),
            (u.is_join_control, 0x200d),
            (u.is_white_space, 0xa0),
        )
        self.check_api(*(func for func, _ in examples))
        for func, cp in examples:
            with self.subTest(func=func.__name__):
                self.assertIs(func(chr(cp)), True)
                self.assertIs(func('A'), False)
                forward = u.property_value_aliases[func.__name__]
                reverse = u.property_value_by_alias[func.__name__]
                self.assertEqual(forward[True], ['Y', 'Yes', 'T', 'True'])
                self.assertEqual(forward[False], ['N', 'No', 'F', 'False'])
                for flag, aliases in forward.items():
                    for alias in aliases:
                        self.assertIs(reverse[alias], flag)
        self.assertTrue(u.is_default_ignorable('\ufe0f'))
        self.assertTrue(u.is_variation_selector('\ufe0f'))
        self.assertFalse(u.is_unified_ideograph('〇'))
        self.assertFalse(u.is_white_space('\x1c'))
        self.assertFalse(u.is_noncharacter('\u0378'))

    def test_joining(self):
        self.check_api(u.joining_type, u.joining_group)
        self.assertEqual(u.joining_type('ب'), 'Dual_Joining')
        self.assertEqual(u.joining_group('ب'), 'Beh')
        self.assertEqual(u.joining_type('ا'), 'Right_Joining')
        self.assertEqual(u.joining_type('\u0301'), 'Transparent')
        self.assertEqual(u.joining_type('\u200d'), 'Join_Causing')
        self.assertEqual(u.joining_type('A'), 'Non_Joining')
        self.assertEqual(u.joining_group('A'), 'No_Joining_Group')
        self.assertEqual(u.joining_group('\U00010ee0'), 'Crown_Seen')
        self.assertEqual(u.property_value_by_alias['joining_type']['D'], 'Dual_Joining')
        self.assertEqual(u.property_value_by_alias['joining_group']['Hamza_On_Heh_Goal'],
                         'Teh_Marbuta_Goal')

    def test_bidi_mappings(self):
        self.check_api(u.bidi_paired_bracket, u.bidi_paired_bracket_type,
                       u.bidi_mirroring_glyph)
        self.assertEqual(u.bidi_paired_bracket('('), ')')
        self.assertEqual(u.bidi_paired_bracket('】'), '【')
        self.assertEqual(u.bidi_paired_bracket_type('('), 'Open')
        self.assertEqual(u.bidi_paired_bracket_type(')'), 'Close')
        self.assertEqual(u.bidi_paired_bracket_type('≤'), 'None')
        self.assertEqual(u.property_value_by_alias['bidi_paired_bracket_type']['n'],
                         'None')
        self.assertIsNone(u.bidi_paired_bracket('≤'))
        self.assertEqual(u.bidi_mirroring_glyph('≤'), '≥')
        self.assertIsNone(u.bidi_mirroring_glyph('A'))
        self.assertTrue(u.mirrored('∫'))
        self.assertIsNone(u.bidi_mirroring_glyph('∫'))

    def test_name_aliases(self):
        self.check_api(u.name_aliases)
        self.assertEqual(u.name_aliases('\0'),
                         [('NULL', 'control'), ('NUL', 'abbreviation')])
        self.assertEqual(u.name_aliases('\u01a2'),
                         [('LATIN CAPITAL LETTER GHA', 'correction')])
        self.assertEqual(u.name_aliases('\U000e01ef'), [('VS256', 'abbreviation')])
        for char in ('A', '\U000f0000', '\U0010ffff'):
            self.assertEqual(u.name_aliases(char), [])
        for char in ('\t', '\ufeff', '\ufe0f'):
            for alias, kind in u.name_aliases(char):
                self.assertEqual(u.lookup(alias), char)

    def test_radical_strokes(self):
        self.check_api(u.radical_strokes)
        self.assertEqual(u.radical_strokes('楊'), [(75, 9)])
        self.assertEqual(u.radical_strokes('㚇'), [(35, 6), (66, 6)])
        self.assertEqual(u.radical_strokes('王'), [(96, -1)])
        self.assertEqual(u.radical_strokes('A'), [])
        self.assertEqual(u.radical_strokes('\u4336', include_variants=True),
                         [(120, 3, 1)])
        self.assertEqual(u.radical_strokes('\u4e80', include_variants=True),
                         [(5, 10, 0), (213, 0, 2)])
        self.assertEqual(u.radical_strokes('\U00031de5', include_variants=True),
                         [(117, 6, 0), (212, 0, 3)])
        self.assertRaises(TypeError, u.radical_strokes, '楊', True)

    def test_hangul_syllable_type(self):
        self.check_api(u.hangul_syllable_type)
        for char, value in (('ᄀ', 'L'), ('ᅡ', 'V'), ('ᆨ', 'T'), ('가', 'LV'),
                            ('각', 'LVT'), ('힣', 'LVT'), ('\ua960', 'L'),
                            ('\ud7b0', 'V'), ('\ud7cb', 'T'), ('ㄱ', 'NA'),
                            ('A', 'NA')):
            self.assertEqual(u.hangul_syllable_type(char), value)
        self.assertEqual(u.property_value_aliases['hangul_syllable_type']['LV'],
                         ['LV_Syllable'])
        self.assertEqual(u.property_value_by_alias['hangul_syllable_type']['Not_Applicable'],
                         'NA')
