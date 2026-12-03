"""Reject lookalike exception wrappers that load or invoke another target."""
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from exception_handlers import dispatch_slot, setter_slot


class ExceptionHandlerLayoutTests(unittest.TestCase):
    def test_dispatch_reads_one_slot_and_calls_the_loaded_register(self):
        fields = (0x3C020011, 0x27BDFFF0, 0x8C438020, 0xFFBF0000, 0x0060F809, 0)
        self.assertEqual(dispatch_slot(struct.pack("<6I", *fields)), 0x108020)
        with self.assertRaises(ValueError):
            dispatch_slot(struct.pack("<6I", *fields[:4], 0x0080F809, 0))

    def test_setter_reads_and_replaces_the_same_slot(self):
        self.assertEqual(setter_slot(struct.pack("<4I", 0x3C030011, 0x8C628020,
                                                 0x03E00008, 0xAC648020)), 0x108020)
        with self.assertRaises(ValueError):
            setter_slot(struct.pack("<4I", 0x3C030011, 0x8C628020, 0x03E00008, 0xAC648024))
