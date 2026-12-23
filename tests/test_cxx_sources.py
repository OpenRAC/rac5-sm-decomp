"""C++ bodies reach the level and boot gates on their own compiler, and leave one function."""

from __future__ import annotations

import csv
import dataclasses
import json
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import boot_c_campaign  # noqa: E402
import boot_promotion_audit  # noqa: E402
import cflags  # noqa: E402
import level_c_gate as gate  # noqa: E402
from level_body_link import BodyLinkError, require_cxx_object  # noqa: E402


def section(name: str, size: int = 0, flags: int = 2) -> dict:
    return {"name": name, "size": size, "flags": flags}


def symbol(name: str, shndx: int = 1, value: int = 0, kind: int = 2) -> dict:
    return {"name": name, "shndx": shndx, "value": value, "size": 8, "bind": 1, "type": kind}


def compiled(*symbols: dict, sections: tuple[dict, ...] = ()) -> dict:
    return {"sections": [section(".text", 8), section(".data"), section(".bss"),
                         section(".mdebug", 400, 0), *sections], "symbols": list(symbols)}


class CxxObjectTests(unittest.TestCase):
    def test_one_function_and_its_constants_are_accepted(self) -> None:
        require_cxx_object(compiled(symbol("func_000100"), symbol("func_000200", 0, kind=0),
                                    symbol("SND_Play__FUi", 0, kind=0),
                                    sections=(section(".rodata", 16),)), "func_000100")

    def test_anything_else_that_is_loaded_is_refused(self) -> None:
        entry = symbol("func_000100")
        for name in (".data", ".bss", ".sdata", ".ctors", ".gcc_except_table", ".eh_frame",
                     ".gnu.linkonce.t.Min__H1Zf_RCX01"):
            with self.subTest(name=name), self.assertRaisesRegex(BodyLinkError, "loaded sections"):
                require_cxx_object(compiled(entry, sections=(section(name, 4),)), "func_000100")

    def test_the_entry_is_the_only_function_and_comes_first(self) -> None:
        for symbols in ((), (symbol("other"),), (symbol("func_000100", value=8),),
                        (symbol("func_000100"), symbol("_GLOBAL_$I$table", value=8))):
            with self.subTest(symbols=symbols), \
                 self.assertRaisesRegex(BodyLinkError, "at offset 0 and no other function"):
                require_cxx_object(compiled(*symbols), "func_000100")

    def test_unwind_sections_need_the_compiler_of_the_runtime(self) -> None:
        obj = compiled(symbol("func_000100"),
                       sections=(section(".gcc_except_table", 20), section(".data", 72)))
        with self.assertRaisesRegex(BodyLinkError, "loaded sections"):
            require_cxx_object(obj, "func_000100")
        require_cxx_object(obj, "func_000100", unwind=True)
        obj["sections"].append(section(".ctors", 4))
        with self.assertRaisesRegex(BodyLinkError, "function: .ctors"):
            require_cxx_object(obj, "func_000100", unwind=True)

    def test_a_mangled_address_name_is_explained(self) -> None:
        with self.assertRaisesRegex(BodyLinkError, 'extern "C": func_000200__Fi'):
            require_cxx_object(compiled(symbol("func_000100"), symbol("func_000200__Fi", 0, kind=0)),
                               "func_000100")


class CxxGateTests(unittest.TestCase):
    SOURCE = 'extern "C" int func_000100(void) { return 1; }\n'

    def compile(self, root: Path, name: str, profile: str, text: str) -> list[list[str]]:
        """Run the body compiler with recorded commands instead of real tools."""
        path = f"src/levels/shared/{name}"
        (root / path).parent.mkdir(parents=True, exist_ok=True)
        (root / path).write_text(text, encoding="utf-8")
        row = {"source": path, "profile": profile, "as": gate.BODY_ASSEMBLER,
               "source_sha256_lf": gate.normalized_digest(root / path), "object_sha256": "0" * 64}
        args = SimpleNamespace(output_dir=root / "build/work", cpp=Path("cpp"), cc1=Path("cc1"),
                               gnu_as=Path("as"), jobs=1, refresh_bodies=True)
        commands: list[list[str]] = []

        def run(command, cwd, log, stdout=None):
            commands.append([Path(command[0]).name, *command[1:]])
            if stdout is not None:
                stdout.write_text(text, encoding="utf-8")
            elif "-o" in command:
                (cwd / command[command.index("-o") + 1]).write_bytes(b"")
        base = {"flags": {"cc1": ["-quiet"]}, "extra_compilers": {
            "prodg2953": {}, "prodg2953cxx": {"language": "c++"}}}
        extra = {"prodg2953": Path("cc1.exe"), "prodg2953cxx": Path("cc1plus.exe")}
        with patch.object(gate, "ROOT", root), patch.object(gate, "OUTPUT", root / "build/out"), \
             patch.object(gate, "require_private_output", side_effect=lambda value: value), \
             patch.object(gate.cflags, "load", return_value={
                 path: cflags.Entry("pinned", ("-fbyte-bool",))}), \
             patch.object(gate.cflags, "ROOT", root.resolve()), \
             patch.object(gate, "read_object", return_value=compiled(symbol("func_000100"))), \
             patch.object(gate, "run", side_effect=run):
            gate.compile_body_sources([row], args, extra, {}, base, {})
        return commands

    def test_a_cxx_body_uses_the_cxx_preprocessor_and_compiler(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            commands = self.compile(Path(directory), "UNIT.cc", "prodg2953cxx", self.SOURCE)
        self.assertEqual(commands, [
            ["cpp", "-lang-c++", "-D__cplusplus", "UNIT.cc"],
            ["cc1plus.exe", "-quiet", "-fbyte-bool", "UNIT.ii", "-o", "UNIT.s"],
            ["as", "-o", "UNIT.o", "UNIT.s"]])

    def test_languages_cannot_be_crossed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            with self.assertRaisesRegex(ValueError, r"prodg2953 does not compile C\+\+"):
                self.compile(root, "UNIT.cc", "prodg2953", self.SOURCE)
            with self.assertRaisesRegex(ValueError, "prodg2953cxx does not compile C sources"):
                self.compile(root, "UNIT.c", "prodg2953cxx", "int func_000100(void) { return 1; }\n")
            with self.assertRaisesRegex(ValueError, 'needs extern "C"'):
                self.compile(root, "UNIT.cc", "prodg2953cxx", "int func_000100(void) { return 1; }\n")

    def test_a_restricted_compiler_takes_its_listed_sources_only(self) -> None:
        profile = {"extra_compilers": {"runtime": {"accepted_sources": ["src/levels/shared/A.cc"]}, "free": {}}}
        cflags.require_accepted_source("src/levels/shared/A.cc", "runtime", profile)
        for compiler in ("free", "pinned"):
            cflags.require_accepted_source("src/levels/shared/B.cc", compiler, profile)
        cflags.require_accepted_source(cflags.ROOT / "src/levels/shared/A.cc", "runtime", profile)
        for source in ("src/levels/shared/B.cc", cflags.ROOT / "src/levels/shared/B.cc", Path("/tmp/A.cc")):
            with self.assertRaisesRegex(ValueError, "not an accepted source of compiler runtime"):
                cflags.require_accepted_source(source, "runtime", profile)

    def test_sources_that_select_a_restricted_compiler_are_listed(self) -> None:
        profile = json.loads(cflags.PROFILE.read_text(encoding="utf-8"))
        listed = {name: set(pin["accepted_sources"]) for name, pin in profile["extra_compilers"].items()
                  if "accepted_sources" in pin}
        self.assertEqual(set(listed), {"sdk991111cxx"})
        with (ROOT / "config/levels/body_sources.tsv").open(encoding="utf-8", newline="") as stream:
            chosen = {(row["profile"], row["source"]) for row in csv.DictReader(stream, delimiter="\t")}
        chosen |= {(entry.compiler, source) for source, entry in cflags.load().items()}
        self.assertEqual([item for item in chosen if item[0] in listed and item[1] not in listed[item[0]]], [])

    def test_a_boot_owner_can_have_a_cxx_source(self) -> None:
        name = "ps2fioClose"
        self.assertEqual(boot_c_campaign.source_path(name).name, "ps2fioClose.c")
        with patch.object(boot_c_campaign, "CXX_SOURCES", frozenset({name})):
            self.assertEqual(boot_c_campaign.source_path(name).name, "ps2fioClose.cc")
            # The owner is accepted, so the renamed source has to exist.
            with self.assertRaisesRegex(ValueError, "accepted boot source is missing"):
                boot_c_campaign.accepted_replacements()

    def test_boot_unwind_data_are_compared_and_not_linked(self) -> None:
        plain = boot_c_campaign.REPLACEMENTS[0]
        unwinding = dataclasses.replace(boot_c_campaign.REPLACEMENTS[1], unwind=True)
        with patch.object(boot_c_campaign, "REPLACEMENTS", (plain, unwinding)):
            script = boot_c_campaign.linker_script([])
        discard = next(line for line in script.splitlines() if "/DISCARD/" in line)
        self.assertIn(f"{unwinding.name}.o(.gcc_except_table) {unwinding.name}.o(.data)", discard)
        self.assertNotIn(f"{plain.name}.o(.data)", discard)
        row = {"symbol": unwinding.name, "exit": "jr_ra"}
        self.assertTrue(boot_promotion_audit.reviewed_exit(row, unwinding))
        for observed in ("call", "loop", "landing_pad"):
            self.assertFalse(boot_promotion_audit.reviewed_exit({**row, "exit": observed}, unwinding))
        looping = dataclasses.replace(unwinding, never_returns="loop")
        self.assertTrue(boot_promotion_audit.reviewed_exit({**row, "exit": "loop"}, looping))
        self.assertFalse(boot_promotion_audit.reviewed_exit(row, looping))

    def test_a_cxx_body_has_no_pool_and_no_terminal_jump(self) -> None:
        body = dataclasses.replace(boot_c_campaign.REPLACEMENTS[1], unwind=True, pool=None)
        with patch.object(boot_c_campaign, "REPLACEMENTS", (body,)):
            boot_c_campaign.validate_replacements()
        for change in ({"pool": boot_c_campaign.RODATA_ADDRESS}, {"terminal_jump": "EIntr"}):
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, "way out of a C"), \
                    patch.object(boot_c_campaign, "REPLACEMENTS", (dataclasses.replace(body, **change),)):
                boot_c_campaign.validate_replacements()


if __name__ == "__main__":
    unittest.main()
