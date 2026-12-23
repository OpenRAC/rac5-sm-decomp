"""The boot zero padding table belongs to the current interval catalogue."""

from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import boot_zero_padding  # noqa: E402


class BootZeroPaddingTests(unittest.TestCase):
    def test_committed_table_agrees_with_the_catalogues(self) -> None:
        padding = boot_zero_padding.read()
        self.assertEqual(sum(padding.values()), 2760)
        self.assertEqual(padding[boot_zero_padding.TEXT_START], 8)
        self.assertTrue(all(size % 4 == 0 for size in padding.values()))

    def test_a_stale_or_inconsistent_table_is_rejected(self) -> None:
        text = boot_zero_padding.OUTPUT.read_text(encoding="utf-8")
        with tempfile.TemporaryDirectory() as directory:
            stale = Path(directory) / "stale.tsv"
            stale.write_text(text.replace(text.split(": ")[-1].split()[0], "0" * 64, 1),
                             encoding="utf-8", newline="\n")
            with patch.object(boot_zero_padding, "OUTPUT", stale):
                with self.assertRaisesRegex(ValueError, "stale"):
                    boot_zero_padding.read()
            wrong = Path(directory) / "wrong.tsv"
            wrong.write_text(text.replace("0x01E62500\t8", "0x01E62500\t12"),
                             encoding="utf-8", newline="\n")
            with patch.object(boot_zero_padding, "OUTPUT", wrong):
                with self.assertRaisesRegex(ValueError, "invalid"):
                    boot_zero_padding.read()

    def test_interior_alignment_follows_accepted_bodies(self) -> None:
        padding = boot_zero_padding.read()
        interior = boot_zero_padding.interior_alignment(padding)
        self.assertTrue(interior)
        self.assertTrue(all(size > 0 and size % 4 == 0 for size in interior.values()))
        lines = boot_zero_padding.INTERIOR.read_text(encoding="utf-8").splitlines()
        for changed, message in ((lines[:2] + lines[3:], "missing"),
                                 (lines + ["0x01E62504\t4"], "follows no accepted body"),
                                 ([lines[0], lines[1], lines[2] + "00", *lines[3:]], "invalid"),
                                 (["# other", *lines[1:]], "stale")):
            with self.subTest(message=message), tempfile.TemporaryDirectory() as directory:
                path = Path(directory) / "interior.tsv"
                path.write_text("\n".join(changed) + "\n", encoding="utf-8", newline="\n")
                with patch.object(boot_zero_padding, "INTERIOR", path):
                    with self.assertRaisesRegex(ValueError, message):
                        boot_zero_padding.interior_alignment(padding)


if __name__ == "__main__":
    unittest.main()
