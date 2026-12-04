"""Class names and callback roles read from the level class registries."""

from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import level_class_callbacks as callbacks  # noqa: E402


class ClassCallbackTests(unittest.TestCase):
    def test_key_is_crc32_of_uppercase_name(self) -> None:
        # The documented LEVEL_01 example: the Acidbomb record key.
        self.assertEqual(callbacks.key_of("Acidbomb"), 0xE70C9C6C)
        self.assertEqual(callbacks.key_of("acidbomb"), callbacks.key_of("ACIDBOMB"))

    def test_class_name_needs_a_terminated_identifier(self) -> None:
        data = b"\0\0\0\0Acidbomb\0\xff\xfe\0"
        self.assertEqual(callbacks.class_name(data, 4), "Acidbomb")
        self.assertIsNone(callbacks.class_name(data, 13))
        self.assertIsNone(callbacks.class_name(data, 0))
        self.assertIsNone(callbacks.class_name(b"\0" + b"A" * 80, 1))

    def test_committed_table_is_consistent(self) -> None:
        table = callbacks.check()
        rows = {(row["module"], row["role"], row["callback"])
                for row in table if row["class"] == "Acidbomb" and row["module"] == "LEVEL_01.REL"}
        self.assertEqual(rows, {("LEVEL_01.REL", "activate", "0x1366F0"),
                                ("LEVEL_01.REL", "deactivate", "0x136708"),
                                ("LEVEL_01.REL", "update", "0x136740"),
                                ("LEVEL_01.REL", "level_setup", "0x137C80")})

    def test_check_rejects_a_key_that_does_not_match_its_name(self) -> None:
        text = callbacks.TABLE.read_text(encoding="utf-8")
        lines = text.splitlines()
        fields = lines[2].split("\t")
        fields[2] = f"0x{callbacks.key_of(fields[4]) ^ 1:08X}"
        lines[2] = "\t".join(fields)
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "class_callbacks.tsv"
            path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
            with mock.patch.object(callbacks, "TABLE", path):
                with self.assertRaises(ValueError):
                    callbacks.check()


if __name__ == "__main__":
    unittest.main()
