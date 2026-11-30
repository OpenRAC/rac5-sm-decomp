"""Synthetic controls for capacity checks ahead of private gate runs."""
from pathlib import Path
import sys
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import gate_preflight as preflight


class GatePreflightTests(unittest.TestCase):
    def test_requirements_share_one_budget_for_a_shared_volume(self):
        scratch = Mock()
        export = Mock()
        scratch.stat.return_value.st_dev = export.stat.return_value.st_dev = 1
        self.assertEqual(preflight.capacity_requirements(scratch, export, 10, 20, 2),
                         [(scratch, 2198, 2)])

    def test_compiler_and_link_outputs_can_use_separate_volumes(self):
        scratch = Mock()
        export = Mock()
        scratch.stat.return_value.st_dev = 1
        export.stat.return_value.st_dev = 2
        self.assertEqual(preflight.capacity_requirements(scratch, export, 10, 20, 2),
                         [(scratch, 1104, 2), (export, 1094, 0)])

    def test_free_bytes_do_not_hide_exhausted_inodes(self):
        scratch = Mock()
        scratch.stat.return_value.st_dev = 1
        with patch.object(preflight.shutil, "disk_usage",
                          return_value=SimpleNamespace(free=8 * preflight.GIB)), patch.object(
            preflight.os, "statvfs", create=True,
            return_value=SimpleNamespace(f_files=1000, f_favail=0),
        ), patch("builtins.print"):
            with self.assertRaisesRegex(ValueError, "free inodes"):
                preflight.check_capacity(scratch, scratch, 10, 20, 2)
