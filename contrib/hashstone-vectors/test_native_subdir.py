#!/usr/bin/env python3
"""Regression test: snapshot() must archive the whole repository even when
the checkout path is a subdirectory, and must honour a relative work dir."""

import os
import subprocess
import sys
import tarfile
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import native  # noqa: E402


def git(repo, *args):
    subprocess.run(
        ["git", "-C", str(repo),
         "-c", "user.name=test", "-c", "user.email=test@example.com",
         *args],
        check=True,
        stdout=subprocess.DEVNULL,
    )


class SnapshotSubdirectoryTests(unittest.TestCase):
    def test_subdirectory_checkout_and_relative_work(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp).resolve()
            repo = tmp / "repo"
            sub = repo / "sub"
            sub.mkdir(parents=True)
            (repo / "top.txt").write_text("top\n")
            (sub / "inner.txt").write_text("inner\n")
            git(repo, "init", "-q")
            git(repo, "add", ".")
            git(repo, "commit", "-q", "-m", "init")

            cwd = os.getcwd()
            try:
                os.chdir(tmp)
                work = Path("work")
                work.mkdir()
                native.snapshot(work, sub)
            finally:
                os.chdir(cwd)

            archive = tmp / "work" / "core.tar"
            self.assertTrue(archive.exists(), "archive must be in the work dir")
            self.assertFalse((sub / "work" / "core.tar").exists())
            with tarfile.open(archive) as tar:
                names = tar.getnames()
            self.assertIn("top.txt", names)
            self.assertIn("sub/inner.txt", names)


if __name__ == "__main__":
    unittest.main()
