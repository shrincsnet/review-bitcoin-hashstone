#!/usr/bin/env python3
# Copyright (c) 2026 The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Check that the P-521 Python helper rejects memoryviews that are not plain byte views."""

import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from test_framework import p521  # noqa: E402


class P521InputValidationTest(unittest.TestCase):
    def test_wide_view_rejected(self):
        # Eight 4-byte items: len() is 8 but there are 32 bytes underneath.
        wide = memoryview(bytes(32)).cast("I")
        self.assertEqual(len(wide), 8)
        with self.assertRaises(ValueError):
            p521.frame(wide)
        with self.assertRaises(ValueError):
            p521.sign(wide, p521.bytes_from_int(1))

    def test_two_dimensional_view_rejected(self):
        # 4 rows of 66 bytes: len() is 4 but there are 264 bytes underneath.
        view = memoryview(bytes(264)).cast("B", shape=[4, 66])
        with self.assertRaises(ValueError):
            p521.pubkey_gen(view)
        with self.assertRaises(ValueError):
            p521.int_from_bytes(view)

    def test_plain_byte_views_accepted(self):
        seckey = p521.bytes_from_int(1)
        self.assertEqual(p521.pubkey_gen(memoryview(seckey)), p521.pubkey_gen(seckey))
        self.assertEqual(p521.pubkey_gen(bytearray(seckey)), p521.pubkey_gen(seckey))


if __name__ == "__main__":
    unittest.main()
