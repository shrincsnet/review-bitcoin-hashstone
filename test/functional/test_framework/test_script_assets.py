#!/usr/bin/env python3
# Copyright (c) 2026 The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Unit tests for the index checks in AssetDump.add."""

import os
import sys
import unittest
from types import SimpleNamespace

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from script_assets import AssetDump  # noqa: E402


class _Prevout:
    def serialize(self):
        return b"\x00"


def _make_tx(num_vin, num_wit):
    vin = [SimpleNamespace(scriptSig=b"") for _ in range(num_vin)]
    vtxinwit = [SimpleNamespace(scriptWitness=SimpleNamespace(stack=[b"\x01"])) for _ in range(num_wit)]
    return SimpleNamespace(
        vin=vin,
        wit=SimpleNamespace(vtxinwit=vtxinwit),
        serialize_without_witness=lambda: b"\x02",
    )


class AssetDumpIndexTest(unittest.TestCase):
    def add(self, tx, index):
        dump = AssetDump(None)
        dump.add(tx, [_Prevout()], index, "P2SH", "comment", None, [])
        return dump

    def test_valid_indices_are_recorded(self):
        tx = _make_tx(2, 2)
        for index in (0, 1):
            dump = self.add(tx, index)
            self.assertEqual(dump.entries[0]["index"], index)

    def test_negative_index_rejected(self):
        tx = _make_tx(2, 2)
        for index in (-1, -2, -3):
            with self.assertRaises(ValueError):
                self.add(tx, index)

    def test_too_large_index_rejected(self):
        tx = _make_tx(2, 2)
        with self.assertRaises(ValueError):
            self.add(tx, 2)

    def test_index_beyond_shorter_list_rejected(self):
        tx = _make_tx(3, 1)
        self.add(tx, 0)
        with self.assertRaises(ValueError):
            self.add(tx, 1)

    def test_non_int_index_rejected(self):
        tx = _make_tx(2, 2)
        for index in (True, 0.0, "0", None):
            with self.assertRaises(ValueError):
                self.add(tx, index)


if __name__ == "__main__":
    unittest.main()
