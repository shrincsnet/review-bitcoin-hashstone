#!/usr/bin/env python3
# Copyright (c) 2026 The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Check that AssetDump.write never damages an existing dump file.

Run directly: python3 script_assets_selftest.py
"""

import json
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from test_framework.script_assets import AssetDump  # noqa: E402


class AssetDumpWriteTest(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.dir.cleanup)
        self.path = os.path.join(self.dir.name, "assets.json")

    def dump(self):
        d = AssetDump(self.path)
        d.entries = [{"new": 1}]
        return d

    def read_bytes(self):
        with open(self.path, "rb") as f:
            return f.read()

    def test_none_path_is_a_no_op(self):
        AssetDump(None).write()

    def test_missing_file_is_created(self):
        self.dump().write()
        with open(self.path, encoding="utf8") as f:
            self.assertEqual(json.load(f), [{"new": 1}])
        self.assertFalse(os.path.exists(self.path + ".tmp"))

    def test_array_file_is_appended_to(self):
        with open(self.path, "w", encoding="utf8") as f:
            f.write('[{"old": 0}]')
        self.dump().write()
        with open(self.path, encoding="utf8") as f:
            self.assertEqual(json.load(f), [{"old": 0}, {"new": 1}])

    def test_object_file_is_left_unchanged(self):
        content = b'{"old": 0}'
        with open(self.path, "wb") as f:
            f.write(content)
        with self.assertRaisesRegex(ValueError, "dict"):
            self.dump().write()
        self.assertEqual(self.read_bytes(), content)

    def test_empty_file_is_left_unchanged(self):
        with open(self.path, "wb"):
            pass
        with self.assertRaises(json.JSONDecodeError):
            self.dump().write()
        self.assertEqual(self.read_bytes(), b"")

    def test_invalid_json_file_is_left_unchanged(self):
        content = b"[1, 2"
        with open(self.path, "wb") as f:
            f.write(content)
        with self.assertRaises(json.JSONDecodeError):
            self.dump().write()
        self.assertEqual(self.read_bytes(), content)


if __name__ == '__main__':
    unittest.main()
