"""Checks for reviewed local calls through the strict level resolver."""

from __future__ import annotations

import csv
import hashlib
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from level_c_gate import resolved_body_mapping  # noqa: E402
from level_local_call_graph import ModuleCode, compare_callee  # noqa: E402
from level_local_symbols import (ANCHORED_DATA_FIELDS, ANCHORED_DATA_FORMAT, CONTENT_DATA_FIELDS,
                                 CONTENT_DATA_FORMAT, DATA_FIELDS, DATA_FORMAT, FIELDS, FORMAT,
                                 CallBinding, DataAnchors, check_call_controls, check_data_controls,
                                 read_local_calls, read_local_data)  # noqa: E402
from rel import HEADER, RELOCATION  # noqa: E402


class CalleeGraphTests(unittest.TestCase):
    def module(self, start, *, increment=1, edges=()):
        raw = bytearray(0x200)
        struct.pack_into("<4I", raw, start, 0x0C000000 | ((start + 0x20) >> 2),
                         0, 0x03E00008, 0x24420000 | increment)
        header = [0] * 15
        header[1], header[13] = 0x180, 0x190
        HEADER.pack_into(raw, 0, *header)
        struct.pack_into("<BI", raw, 0x190, 2, start)
        with patch("level_local_call_graph.control_flow", return_value=(set(), set(), edges)):
            return ModuleCode(bytes(raw), 0x180)

    def test_local_target_must_be_checked_as_a_dependency(self):
        modules = self.module(0x80), self.module(0x100)
        self.assertEqual(compare_callee(modules, (0x80, 0x100), 16, self.fail),
                         {(0xA0, 0x120)})

    def test_changed_instruction_and_external_entry_fail(self):
        reference = self.module(0x80)
        with self.assertRaisesRegex(ValueError, "instruction differs"):
            compare_callee((reference, self.module(0x100, increment=2)),
                           (0x80, 0x100), 16, self.fail)
        with self.assertRaisesRegex(ValueError, "unresolved control flow"):
            compare_callee((reference, self.module(0x100, edges=((0x90, 0x108),))),
                           (0x80, 0x100), 16, self.fail)

    def test_indirect_call_requires_a_preserved_receiver_field_load(self):
        module = self.module(0x80)
        raw = bytearray(module.raw)
        struct.pack_into("<3I", raw, 0xA0, 0x8C820004, 0x24050001, 0x0040F809)
        module.raw = bytes(raw)
        self.assertTrue(module.checked_dispatch(0xA0, 0xA8))
        struct.pack_into("<I", raw, 0xA4, 0x24020001)
        module.raw = bytes(raw)
        self.assertFalse(module.checked_dispatch(0xA0, 0xA8))


class LocalCallTests(unittest.TestCase):
    def setUp(self) -> None:
        self.row = {"module": "LOCAL.REL", "source": "caller.c", "offset": 0x130, "size": 32}
        self.symbol = "func_000080"
        self.obj = {
            "text": struct.pack("<I", 3 << 26),
            "symbols": [{"name": self.symbol, "shndx": 0, "bind": 1}],
            "relocs": [{"offset": 0, "type": 4, "sym": 0, "addend": 0}],
        }
        self.module = bytearray(0x200)
        header = [0] * 15
        header[1], header[13] = 0x180, 0x190
        HEADER.pack_into(self.module, 0, *header)
        struct.pack_into("<I", self.module, self.row["offset"], (3 << 26) | (0xA0 // 4))
        struct.pack_into("<BI", self.module, 0x190, 2, self.row["offset"])
        self.calls = {("LOCAL.REL", "caller.c"): [CallBinding(self.symbol, 0xA0, (0,))]}

    def resolve(self, imports=None, calls=None, row=None):
        return resolved_body_mapping(
            self.row if row is None else row, self.obj, "unused", bytes(self.module), 0x180,
            imports or {}, {}, {}, source_calls=self.calls if calls is None else calls)

    def test_targets_come_from_reviewed_call_and_preserve_default(self) -> None:
        self.assertEqual(self.resolve(calls={})[0], {self.symbol: 0x80})
        self.assertEqual(self.resolve(), ({self.symbol: 0xA0},
                                          {self.symbol: "qualified-local-c-call"}))
        struct.pack_into("<I", self.module, self.row["offset"], (3 << 26) | (0xB0 // 4))
        with self.assertRaisesRegex(ValueError, "pinned packed relocation"):
            self.resolve()

    def test_rejects_imports_named_sites_and_object_addends(self) -> None:
        with self.assertRaisesRegex(ValueError, "collides"):
            self.resolve(imports={self.symbol: 0})
        self.obj["relocs"][0]["addend"] = 4
        with self.assertRaisesRegex(ValueError, "object relocations"):
            self.resolve()
        self.obj["relocs"][0]["addend"] = 0
        struct.pack_into("<I", self.module, 8, 1)
        RELOCATION.pack_into(self.module, 0x180, self.row["offset"], 4, 0)
        with self.assertRaisesRegex(ValueError, "pinned packed relocation"):
            self.resolve()

    def test_table_checks_control_source_and_site_bounds(self) -> None:
        rows = [self.row, dict(self.row, module="REF.REL"),
                {"module": "REF.REL", "source": "reference.c", "offset": 0x80, "size": 8},
                {"module": "LOCAL.REL", "source": "local.c", "offset": 0xA0, "size": 8}]
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "reference.c").write_text("int func_000080(void) { return 3; }\n", encoding="utf-8")
            local = root / "local.c"
            local.write_text("/* Placement. */ int func_0000A0(void) { return 3; }\n", encoding="utf-8")
            path = root / "calls.tsv"

            def write_table(sites):
                with path.open("w", encoding="utf-8", newline="") as file:
                    file.write(FORMAT + "\n")
                    writer = csv.writer(file, delimiter="\t", lineterminator="\n")
                    writer.writerow(FIELDS)
                    writer.writerow(["LOCAL.REL", "caller.c", self.symbol, "REF.REL",
                                     "reference.c", "local.c", "", "", sites])

            write_table("0x0")
            self.assertEqual(read_local_calls(path, rows, root), self.calls)
            second = dict(self.row, offset=0x160, size=16)
            calls = read_local_calls(path, [*rows, second], root)
            self.assertEqual(calls, self.calls)
            site = second["offset"]
            struct.pack_into("<I", self.module, site, (3 << 26) | (0xA0 // 4))
            struct.pack_into("<BI", self.module, 0x195, 2, site)
            self.assertEqual(self.resolve(calls=calls)[0], {self.symbol: 0xA0})
            self.assertEqual(self.resolve(calls=calls, row=second)[0], {self.symbol: 0xA0})
            struct.pack_into("<I", self.module, site, (3 << 26) | (0xB0 // 4))
            with self.assertRaisesRegex(ValueError, "pinned packed relocation"):
                self.resolve(calls=calls, row=second)
            write_table("0x10")
            with self.assertRaisesRegex(ValueError, "sites"):
                read_local_calls(path, [*rows, second], root)
            write_table("0x0")
            with self.assertRaisesRegex(ValueError, "placements"):
                read_local_calls(path, [*rows, dict(rows[-1], offset=0xB0)], root)
            write_table("0x20")
            with self.assertRaisesRegex(ValueError, "sites"):
                read_local_calls(path, rows, root)
            write_table("0x0")
            local.write_text("int func_0000A0(void) { return 4; }\n", encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "controls differ"):
                read_local_calls(path, rows, root)

    def test_adjacent_callee_requires_its_own_neighbour(self):
        reference = "REF.REL"
        peer = self.row["module"]
        rows = [
            dict(self.row, module=reference), self.row,
            {"module": reference, "source": "previous-ref.c", "offset": 0x60, "size": 32},
            {"module": peer, "source": "previous-peer.c", "offset": 0x80, "size": 32},
            {"module": reference, "source": "callee.c", "offset": 0x80, "size": 8},
            {"module": peer, "source": "callee.c", "offset": 0xA0, "size": 8},
            {"module": peer, "source": "callee.c", "offset": 0xB0, "size": 8},
        ]
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "calls.tsv"

            def write(target):
                values = [peer, "caller.c", self.symbol, reference, "previous-ref.c",
                          "previous-peer.c", "after", target, "0"]
                path.write_text(FORMAT + "\n" + "\t".join(FIELDS) + "\n" +
                                "\t".join(values) + "\n", encoding="utf-8")

            write("func_0000A0")
            self.assertEqual(read_local_calls(path, rows, Path(tmp)), self.calls)
            write("func_0000B0")
            with self.assertRaisesRegex(ValueError, "does not follow"):
                read_local_calls(path, rows, Path(tmp))

    def test_accepted_caller_anchors_its_compiled_packed_call(self) -> None:
        local_symbol = "func_0000A0"
        rows = [self.row, dict(self.row, module="REF.REL"),
                {"module": "REF.REL", "source": "reference.c", "offset": 0x110, "size": 16},
                {"module": "LOCAL.REL", "source": "local.c", "offset": 0x150, "size": 16}]
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for path, name in (("reference.c", self.symbol), ("local.c", local_symbol)):
                (root / path).write_text(f"int control(void) {{ return {name}(); }}\n", encoding="utf-8")
            table = root / "calls.tsv"
            def write_table(ref_module, ref_source, anchor_offset):
                table.write_text(FORMAT + "\n" + "\t".join(FIELDS) + "\n" + "\t".join(
                    ["LOCAL.REL", "caller.c", self.symbol, ref_module, ref_source, "local.c",
                     anchor_offset, local_symbol, "0x0"]) + "\n", encoding="utf-8")

            write_table("REF.REL", "reference.c", "0x4")
            calls = read_local_calls(table, rows, root)
            write_table("", "", "0x4")
            self.assertEqual(read_local_calls(table, rows, root), calls)
            with self.assertRaisesRegex(ValueError, "placements"):
                read_local_calls(table, rows[:-1], root)
            write_table("", "reference.c", "0x4")
            with self.assertRaisesRegex(ValueError, "placements"):
                read_local_calls(table, rows, root)
            write_table("", "", "")
            with self.assertRaisesRegex(ValueError, "callee control"):
                read_local_calls(table, rows, root)
        struct.pack_into("<I", self.module, 0x154, (3 << 26) | (0xA0 // 4))
        struct.pack_into("<BI", self.module, 0x195, 2, 0x154)
        control = {"text": struct.pack("<II", 0, 3 << 26),
                   "symbols": [{"name": local_symbol}],
                   "relocs": [{"sym": 0, "offset": 4, "type": 4, "addend": 0}]}
        check_call_controls(calls, {"local.c": (Path("local.o"), control, "digest")})
        self.assertEqual(self.resolve(calls=calls)[0], {self.symbol: 0xA0})
        struct.pack_into("<I", self.module, 0x154, (3 << 26) | (0xB0 // 4))
        with self.assertRaisesRegex(ValueError, "accepted caller control"):
            self.resolve(calls=calls)
        control["relocs"][0]["addend"] = 4
        with self.assertRaisesRegex(ValueError, "does not reference"):
            check_call_controls(calls, {"local.c": (Path("local.o"), control, "digest")})

    def test_data_links_require_paired_packed_fixups_and_reviewed_target(self) -> None:
        symbol = "D_000150"
        row = dict(self.row, offset=0x100)
        module = bytearray(0x200)
        header = [0] * 15
        header[1], header[13] = 0x180, 0x190
        HEADER.pack_into(module, 0, *header)
        struct.pack_into("<II", module, row["offset"], 0x3C020000, 0x24420160)
        struct.pack_into("<BIBI", module, 0x190, 1, 0x100, 0, 0x104)
        obj = {"symbols": [{"name": symbol, "shndx": 0, "bind": 1}],
               "text": struct.pack("<II", 0x3C020000, 0x24420000),
               "relocs": [{"offset": offset, "type": kind, "sym": 0, "addend": 0}
                          for offset, kind in ((0, 5), (4, 6))]}
        key = row["module"], row["source"]
        def resolve(target, content=()):
            data = {key: [(symbol, target, "ref.c", "local.c", "D_000160", *content)]}
            return resolved_body_mapping(row, obj, "unused", bytes(module),
                                         0x140, {}, {}, {}, source_data=data)
        self.assertEqual(resolve(0x160), ({symbol: 0x160}, {symbol: "qualified-local-c-data"}))
        self.assertEqual(resolve(0x160, (DataAnchors("D_000158", "D_000168"),))[0],
                         {symbol: 0x160})
        with self.assertRaisesRegex(ValueError, "anchor lies outside"):
            resolve(0x160, (DataAnchors("D_000158", "D_000180"),))
        with self.assertRaisesRegex(ValueError, "LO16 differs"):
            resolve(0x164)
        words = struct.pack("<4I", 7, 11, 25, 3)
        module[0x160:0x170] = words
        content = (16, hashlib.sha256(words).hexdigest())
        self.assertEqual(resolve(0x160, (content,))[0], {symbol: 0x160})
        with self.assertRaisesRegex(ValueError, "content differs"):
            resolve(0x160, ((16, "0" * 64),))
        module[0x170:0x180] = words
        with self.assertRaisesRegex(ValueError, "content is not unique"):
            resolve(0x160, (content,))
        obj["relocs"][1]["type"] = 4
        with self.assertRaisesRegex(ValueError, "HI16 and LO16"):
            resolve(0x160)

    def test_data_links_add_the_compiled_offset_from_the_symbol(self) -> None:
        symbol = "D_000150"
        row = dict(self.row, offset=0x100)
        module = bytearray(0x200)
        header = [0] * 15
        header[1], header[13] = 0x180, 0x190
        HEADER.pack_into(module, 0, *header)
        # The object addresses the symbol plus 0x34, a field of a structure.
        struct.pack_into("<II", module, row["offset"], 0x3C020000, 0x24420194)
        struct.pack_into("<BIBI", module, 0x190, 1, 0x100, 0, 0x104)
        obj = {"symbols": [{"name": symbol, "shndx": 0, "bind": 1}],
               "text": struct.pack("<II", 0x3C020000, 0x24420034),
               "relocs": [{"offset": offset, "type": kind, "sym": 0, "addend": 0}
                          for offset, kind in ((0, 5), (4, 6))]}

        def resolve(target):
            data = {(row["module"], row["source"]):
                    [(symbol, target, "ref.c", "local.c", "D_000160")]}
            return resolved_body_mapping(row, obj, "unused", bytes(module),
                                         0x140, {}, {}, {}, source_data=data)[0]

        self.assertEqual(resolve(0x160), {symbol: 0x160})
        with self.assertRaisesRegex(ValueError, "LO16 differs"):
            resolve(0x164)
        obj["text"] = struct.pack("<II", 0x3C020001, 0x24420034)
        with self.assertRaisesRegex(ValueError, "HI16 differs"):
            resolve(0x160)

    def test_relative_data_role_uses_both_compiled_anchors(self):
        reference = "REF.REL"
        local = self.row["module"]
        rows = [self.row, dict(self.row, module=reference),
                dict(self.row, module=reference, source="ref.c"),
                dict(self.row, source="local.c")]
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for path, name in (("ref.c", "D_000158"), ("local.c", "D_000168")):
                (root / path).write_text(f"unsigned *get(void) {{ return &{name}; }}\n",
                                         encoding="utf-8")
            path = root / "data.tsv"

            def write(target):
                row = [local, "caller.c", "D_000150", reference, "ref.c", "local.c",
                       target, "", "", "D_000158", "D_000168"]
                path.write_text(ANCHORED_DATA_FORMAT + "\n" + "\t".join(ANCHORED_DATA_FIELDS) +
                                "\n" + "\t".join(row) + "\n", encoding="utf-8")

            write("D_000160")
            data = read_local_data(path, rows, root)
            self.assertEqual(data[local, "caller.c"][0][-1], DataAnchors("D_000158", "D_000168"))
            objects = {
                name: (None, {"symbols": [{"name": anchor}],
                              "relocs": [{"type": kind, "sym": 0} for kind in (5, 6)]}, "digest")
                for name, anchor in (("ref.c", "D_000158"), ("local.c", "D_000168"))
            }
            check_data_controls(data, objects)
            objects["local.c"][1]["symbols"][0]["name"] = "D_000160"
            with self.assertRaisesRegex(ValueError, "does not reference"):
                check_data_controls(data, objects)
            write("D_000164")
            with self.assertRaisesRegex(ValueError, "displacement differs"):
                read_local_data(path, rows, root)

    def test_data_relocations_can_bind_a_reviewed_function_address(self) -> None:
        symbol = "func_000080"
        row = dict(self.row, offset=0x100)
        module = bytearray(0x200)
        header = [0] * 15
        header[1], header[13] = 0x180, 0x190
        HEADER.pack_into(module, 0, *header)
        struct.pack_into("<II", module, 0x100, 0x3C020000, 0x244200A0)
        struct.pack_into("<BIBI", module, 0x190, 1, 0x100, 0, 0x104)
        obj = {"symbols": [{"name": symbol, "shndx": 0, "bind": 1}],
               "text": struct.pack("<II", 0x3C020000, 0x24420000),
               "relocs": [{"offset": offset, "type": kind, "sym": 0, "addend": 0}
                          for offset, kind in ((0, 5), (4, 6))]}

        def resolve(target):
            data = {(row["module"], row["source"]):
                    [(symbol, target, "ref.c", "local.c", "func_0000A0")]}
            return resolved_body_mapping(row, obj, "unused", bytes(module),
                                         0x140, {}, {}, {}, source_data=data)[0]

        self.assertEqual(resolve(0xA0), {symbol: 0xA0})
        with self.assertRaisesRegex(ValueError, "outside its module interval"):
            resolve(0x160)

    def test_content_proof_includes_the_canonical_and_local_placements(self) -> None:
        placements = [self.row, dict(self.row, module="REF.REL")]
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            path = root / "proofs.tsv"
            digest = "1" * 64
            reference = ["REF.REL", "caller.c", "D_000158", "REF.REL", "", "", "D_000158", "16", digest]
            local = ["LOCAL.REL", "caller.c", "D_000158", "REF.REL", "", "", "D_000160", "16", digest]

            def write_table(values):
                with path.open("w", encoding="utf-8", newline="") as file:
                    file.write(CONTENT_DATA_FORMAT + "\n")
                    writer = csv.writer(file, delimiter="\t", lineterminator="\n")
                    writer.writerow(CONTENT_DATA_FIELDS)
                    writer.writerows(values)
                return read_local_data(path, placements, root)

            actual = write_table([reference, local])
            self.assertEqual(actual[("LOCAL.REL", "caller.c")][0][-1], (16, digest))
            with self.assertRaisesRegex(ValueError, "every placement"):
                write_table([local])
            with self.assertRaisesRegex(ValueError, "every placement"):
                write_table([reference, [*local[:-1], "0" * 64]])

    def test_data_control_requires_corresponding_named_role(self) -> None:
        rows = [self.row, dict(self.row, module="REF.REL"),
                {"module": "REF.REL", "source": "reference.c", "offset": 0x80, "size": 8},
                {"module": "LOCAL.REL", "source": "local.c", "offset": 0xA0, "size": 8}]
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            code = "extern int {}; extern int {}; int g(void) {{ return {} - {}; }}"
            ref = ("D_000150", "D_000154")
            local = ("D_000160", "D_000164")
            (root / "reference.c").write_text(code.format(*ref, *ref), encoding="utf-8")
            (root / "local.c").write_text(code.format(*local, *local), encoding="utf-8")
            path = root / "data.tsv"

            def table(symbol, placements=rows):
                with path.open("w", encoding="utf-8", newline="") as file:
                    file.write(DATA_FORMAT + "\n")
                    writer = csv.writer(file, delimiter="\t", lineterminator="\n")
                    writer.writerow(DATA_FIELDS)
                    writer.writerow(["LOCAL.REL", "caller.c", ref[0], "REF.REL",
                                     "reference.c", "local.c", symbol])
                return read_local_data(path, placements, root)

            self.assertEqual(table(local[0])[("LOCAL.REL", "caller.c")][0][:2], (ref[0], 0x160))
            self.assertEqual(table(local[0], [*rows, dict(self.row, offset=0x160)]),
                             table(local[0]))
            with self.assertRaisesRegex(ValueError, "placement"):
                table(local[0], [*rows, dict(rows[-1], offset=0xB0)])
            with self.assertRaisesRegex(ValueError, "data role differs"):
                table(local[1])


if __name__ == "__main__":
    unittest.main()
