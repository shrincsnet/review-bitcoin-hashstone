#!/usr/bin/env python3
# Copyright (c) 2026 The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Check that AssetDump.write replaces its destination atomically.

Run directly: python3 test/functional/test_framework/script_assets_selftest.py
"""

import json
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from test_framework.script_assets import AssetDump  # noqa: E402


class AssetDumpWriteTest(unittest.TestCase):
    def test_appends_to_existing(self):
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, "assets.json")
            with open(path, "w", encoding="utf8") as f:
                json.dump([{"old": 1}], f)
            dump = AssetDump(path)
            dump.entries = [{"new": 2}]
            dump.write()
            with open(path, encoding="utf8") as f:
                self.assertEqual(json.load(f), [{"old": 1}, {"new": 2}])
            self.assertEqual(os.listdir(d), ["assets.json"])

    def test_creates_missing_file(self):
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, "assets.json")
            dump = AssetDump(path)
            dump.entries = [{"new": 2}]
            dump.write()
            with open(path, encoding="utf8") as f:
                self.assertEqual(json.load(f), [{"new": 2}])
            self.assertEqual(os.listdir(d), ["assets.json"])

    def test_serialization_error_keeps_original(self):
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, "assets.json")
            original = '[\n {"old": 1}\n]\n'
            with open(path, "w", encoding="utf8") as f:
                f.write(original)
            dump = AssetDump(path)
            dump.entries = [object()]  # not JSON serializable
            with self.assertRaises(TypeError):
                dump.write()
            with open(path, encoding="utf8") as f:
                self.assertEqual(f.read(), original)
            self.assertEqual(os.listdir(d), ["assets.json"])

    def test_no_path_is_a_noop(self):
        AssetDump(None).write()


if __name__ == "__main__":
    unittest.main()
