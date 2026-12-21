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
