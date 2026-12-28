import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from p2mr_validation import check_leaf_version, check_path  # noqa: E402


class LeafVersionTests(unittest.TestCase):
    def test_valid_versions(self):
        for v in (0, 2, 0xc0, 0xc2, 254):
            self.assertEqual(check_leaf_version(v), v)

    def test_rejects_out_of_range(self):
        for v in (256, 1000, -2, -1):
            with self.assertRaises(ValueError):
                check_leaf_version(v)

    def test_rejects_odd(self):
        for v in (1, 0xc1, 255):
            with self.assertRaises(ValueError):
                check_leaf_version(v)

    def test_rejects_bool_and_non_int(self):
        for v in (True, False, 1.0, "192", None, b"\xc0"):
            with self.assertRaises(ValueError):
                check_leaf_version(v)


class PathTests(unittest.TestCase):
    def test_valid_paths(self):
        for depth in range(0, 8):
            self.assertEqual(check_path(0, depth), 0)
            if depth:
                self.assertEqual(check_path((1 << depth) - 1, depth), (1 << depth) - 1)

    def test_rejects_negative(self):
        for p in (-1, -2, -3):
            with self.assertRaises(ValueError):
                check_path(p, 2)

    def test_rejects_oversized(self):
        for depth in (0, 1, 2, 5):
            with self.assertRaises(ValueError):
                check_path(1 << depth, depth)
        for p in (4, 8, 100, 2 ** 64):
            with self.assertRaises(ValueError):
                check_path(p, 2)

    def test_depth_zero_accepts_only_zero(self):
        self.assertEqual(check_path(0, 0), 0)
        with self.assertRaises(ValueError):
            check_path(1, 0)

    def test_rejects_bool_and_non_int(self):
        for p in (True, False, 1.0, None):
            with self.assertRaises(ValueError):
                check_path(p, 2)


if __name__ == "__main__":
    unittest.main()
