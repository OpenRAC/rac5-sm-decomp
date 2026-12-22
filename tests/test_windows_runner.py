"""The optional loader starts Windows tools only, under its own pin."""

from __future__ import annotations

import hashlib
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import compile_boot_trial  # noqa: E402
import tool_pins  # noqa: E402
import windows_runner  # noqa: E402


class WindowsRunnerTests(unittest.TestCase):
    def setUp(self) -> None:
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.addCleanup(tool_pins.allow, False)
        self.addCleanup(windows_runner.configure, None, {})
        root = Path(folder.name)
        self.loader, self.windows, self.linux = root / "wibo", root / "as.exe", root / "as"
        self.loader.write_bytes(b"\x7fELF loader")
        self.windows.write_bytes(b"MZ assembler")
        self.other = root / "other.exe"
        self.other.write_bytes(b"MZ assembler with a host-dependent object")
        self.linux.write_bytes(b"\x7fELF assembler")
        self.pin = {"windows_runner": {"sha256": hashlib.sha256(b"\x7fELF loader").hexdigest(),
                                       "tools": {"as.exe": hashlib.sha256(b"MZ assembler").hexdigest()}}}

    def test_without_the_option_every_tool_starts_directly(self) -> None:
        windows_runner.configure(None, self.pin)
        self.assertEqual(windows_runner.command([str(self.windows), "x.s"]), [str(self.windows), "x.s"])
        self.assertEqual(windows_runner.arguments(), [])
        self.assertEqual(windows_runner.report_fields(), {"windows_runner": None})

    def test_only_qualified_windows_tools_go_through_the_loader(self) -> None:
        windows_runner.configure(self.loader, self.pin)
        loader = str(self.loader.resolve())
        self.assertEqual(windows_runner.command([str(self.windows), "x.s"]),
                         [loader, str(self.windows), "x.s"])
        self.assertTrue(windows_runner.serves(self.windows))
        extra = {"host": "windows", "driver": self.windows}
        with patch.object(compile_boot_trial, "windows_path", return_value="C:\\x"):
            self.assertEqual(compile_boot_trial.tool_path(extra, Path("/x")), str(Path("/x")))
            self.assertEqual(compile_boot_trial.tool_path({**extra, "driver": self.other}, Path("/x")),
                             "C:\\x")
        for tool in (self.other, self.linux):
            self.assertEqual(windows_runner.command([str(tool), "x.s"]), [str(tool), "x.s"])
        self.assertEqual(windows_runner.arguments(), ["--windows-runner", loader])
        self.assertEqual(windows_runner.report_fields()["windows_runner"],
                         {"path": "wibo", "sha256": self.pin["windows_runner"]["sha256"]})

    def test_another_loader_is_refused_or_recorded(self) -> None:
        self.loader.write_bytes(b"\x7fELF other loader")
        tool_pins.allow(False)
        with self.assertRaisesRegex(ValueError, "loader differs"):
            windows_runner.configure(self.loader, self.pin)
        self.assertIsNone(windows_runner.RUNNER)
        with self.assertRaisesRegex(ValueError, "pins no Windows loader"):
            windows_runner.configure(self.loader, {})
        tool_pins.allow(True)
        windows_runner.configure(self.loader, self.pin)
        self.assertFalse(tool_pins.report_fields()["qualifying_tools"])


if __name__ == "__main__":
    unittest.main()
