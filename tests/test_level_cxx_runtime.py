"""Names that the C++ compiler writes itself bind to reviewed addresses of each level module."""

from __future__ import annotations

import csv
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import level_cxx_runtime as runtime  # noqa: E402

MODULE, END = "LEVEL_01.REL", 0x1000
SOURCE = "src/levels/shared/__builtin_new.cc"


class RuntimeTableTests(unittest.TestCase):
    def setUp(self) -> None:
        self.names = {name: ("0x001000" if runtime.DATA_SYMBOL.fullmatch(name) else "0x000200")
                      for name in runtime.CXX_RUNTIME_SYMBOLS}
        self.rows = [{"module": MODULE, "offset": 0x200, "source": "src/levels/shared/a.c", "profile": "pinned"},
                     {"module": MODULE, "offset": 0x300, "source": SOURCE, "profile": runtime.RUNTIME_COMPILER}]

    def read(self, twins=None, frames=None):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "cxx_runtime.tsv"
            path.write_text("\t".join(runtime.FIELDS) + "\n" + "\t".join((MODULE, *self.names.values())) + "\n",
                            encoding="utf-8")
            return runtime.read_cxx_runtime(path, self.rows, {MODULE: END},
                                            {MODULE: 0x1100} if frames is None else frames, twins or {})

    def test_the_names_reach_the_placements_of_the_compiler(self) -> None:
        found = self.read()
        self.assertEqual(list(found), [(MODULE, SOURCE)])
        self.assertEqual(found[MODULE, SOURCE].addresses["__throw"], 0x200)
        self.assertEqual(found[MODULE, SOURCE].frames, 0x1100)

    def test_a_function_is_an_accepted_body_or_the_boot_twin(self) -> None:
        self.names["__throw"] = "0x000400"
        with self.assertRaisesRegex(ValueError, "__throw is neither an accepted body nor the boot twin"):
            self.read()
        self.read(twins={(MODULE, "__throw"): 0x400})
        self.names["__throw"] = "0x000200"      # an accepted body, but the catalogue knows better
        with self.assertRaisesRegex(ValueError, "__throw is neither"):
            self.read(twins={(MODULE, "__throw"): 0x400})

    def test_modules_with_the_same_code_share_their_boot_twins(self) -> None:
        rows = [{"module": "LEVEL_15.REL", "symbol": "__throw", "offset": "0x000400"}]
        code = {"LEVEL_15.REL": "same", "LEVEL_21.REL": "same", "LEVEL_16.REL": "other"}
        self.assertEqual(runtime.boot_twins(rows, code),
                         {("LEVEL_15.REL", "__throw"): 0x400, ("LEVEL_21.REL", "__throw"): 0x400})

    def test_code_and_data_names_keep_to_their_sections(self) -> None:
        for name, address in (("__throw", "0x001000"), ("_vt$9exception", "0x000200"), ("__new_handler", "0x001002")):
            with self.subTest(name=name), patch.dict(self.names, {name: address}), \
                 self.assertRaisesRegex(ValueError, "not in its kind of section"):
                self.read()

    def test_a_placement_needs_its_module_row_and_frame_table(self) -> None:
        with self.assertRaisesRegex(ValueError, "without its module row"):
            self.read(frames={})
        self.rows[1]["module"] = "LEVEL_02.REL"
        with self.assertRaisesRegex(ValueError, "without its module row"):
            self.read()

    def test_the_committed_table_has_every_module(self) -> None:
        with (ROOT / "config/levels/cxx_runtime.tsv").open(encoding="utf-8", newline="") as stream:
            rows = list(csv.DictReader(stream, delimiter="\t"))
        self.assertEqual(tuple(rows[0]), runtime.FIELDS)
        self.assertEqual(len({row["module"] for row in rows}), 21)
        absent = {row["module"]: {name for name in runtime.CXX_RUNTIME_SYMBOLS if row[name] == runtime.ABSENT}
                  for row in rows}
        self.assertEqual({module for module, names in absent.items() if names}, {"FRONTEND.REL"})


class VirtualTableTests(unittest.TestCase):
    TABLE, TYPE, DESTRUCTOR, TEXT = 0x100, 0x40, 0x80, 0x140

    def setUp(self) -> None:
        self.module = bytearray(0x200)
        struct.pack_into("<4I", self.module, self.TABLE, 0, self.TYPE, 0, self.DESTRUCTOR)
        struct.pack_into("<I", self.module, self.TYPE + 0x10, 0x03E00008)
        self.module[self.TEXT:self.TEXT + 11] = b"9bad_alloc\0"
        self.words, self.pairs = {self.TABLE + 4, self.TABLE + 12}, {self.TYPE + 4: self.TEXT}
        self.addresses = {"_vt$9bad_alloc": self.TABLE, "__tf9bad_alloc": self.TYPE,
                          "_$_9bad_alloc": self.DESTRUCTOR}

    def check(self) -> None:
        with patch.object(runtime, "local_references", return_value=(self.words, self.pairs)):
            runtime.check_virtual_table("_vt$9bad_alloc", self.addresses, bytes(self.module))

    def test_the_table_of_the_class_is_accepted(self) -> None:
        self.check()

    def test_the_table_of_another_class_is_refused(self) -> None:
        self.module[self.TEXT:self.TEXT + 11] = b"8bad_cast\0\0"
        with self.assertRaisesRegex(ValueError, "not the virtual table of its class"):
            self.check()

    def test_its_functions_are_the_reviewed_ones(self) -> None:
        for name in ("__tf9bad_alloc", "_$_9bad_alloc"):
            with self.subTest(name=name), patch.dict(self.addresses, {name: 0x20}), \
                 self.assertRaisesRegex(ValueError, "not the virtual table of its class"):
                self.check()
        self.words.remove(self.TABLE + 12)
        with self.assertRaisesRegex(ValueError, "not the virtual table of its class"):
            self.check()


if __name__ == "__main__":
    unittest.main()
