"""Verify name and placement queries against tracked metadata, without a disc."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from lookup_address import Catalogue


class LookupAddressTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.catalogue = Catalogue()

    def test_function_extent_and_accepted_owner_stay_distinct(self):
        row, = self.catalogue.query("LEVEL_21:0x0ED5E8")
        name, = [name for name in row["names"] if name["name"].startswith("WAD_OffsetsToPointers")]
        self.assertIn("LEVEL_15.REL", name["evidence"])
        self.assertEqual(name["end"] - name["address"], 284)
        self.assertEqual(row["owner"]["end"] - row["owner"]["start"], 512)
        self.assertIn(("LEVEL_15.REL", 0x0ED5E8), row["related"])

    def test_linker_alias_is_reported_with_its_provenance(self):
        row, = self.catalogue.query("ps2fio_get_handle")
        self.assertEqual((row["module"], row["address"]), ("BOOT", 0x01EBB8C0))
        self.assertEqual(row["names"][0]["evidence"], "boot linker alias")

    def test_unknown_module_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "unknown USA module"):
            self.catalogue.query("LEVEL_99:0x100")
