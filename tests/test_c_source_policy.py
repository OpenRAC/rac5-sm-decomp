"""Assembly must not become C evidence through a source or preprocessor shortcut."""
import json
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from c_source_policy import cxx_definitions, cxx_entry, policy_errors, require_source
import compile_boot_trial as boot
import level_c_gate as level


class SourcePolicyTests(unittest.TestCase):
    def test_retired_padding_probe_is_not_public_c_even_when_disabled(self):
        source = '#ifdef RAC5_WITNESS_PADDING\nint RAC5_padding_sentinel(int x) { return x; }\n#endif'
        self.assertTrue(any("alignment probes" in error for error in policy_errors(source)))

    def test_fast_path_still_sees_names_joined_by_line_continuations(self):
        # The substring pre-filter runs after continuations are joined.
        self.assertEqual(len(policy_errors('void f(void) { as\\\nm("nop"); }\n')), 1)
        self.assertEqual(len(policy_errors('void f(void) { __as\\\r\nm__("nop"); }\n')), 1)
        self.assertEqual(len(policy_errors('int RAC5_\\\nWITNESS_PADDING;\n')), 1)
        self.assertEqual(policy_errors('int plain(int a) { return a + 1; }\n'), [])

    def test_comments_literals_and_symbol_only_labels_are_allowed(self):
        source = '''#include "header.h"
// asm("nop") and register bindings in explanatory text do not emit code.
void ctor(void) __asm__("_GLOBAL_$I$unit.cppabc");
# 1 "unit.c"
extern int data __asm__("retail.data");
const char *description = "asm(\\\"syscall\\\")";
void f(void) { char brace = '}'; }
'''
        self.assertEqual(policy_errors(source), [])

    def test_rejects_instruction_assembly_and_register_pins(self):
        for source in (
            'void f(void) { __asm__ volatile("syscall"); }',
            'void f(void) { asm(".word 0x40026000"); }',
            'void f(void) { __asm__("" ::: "memory"); }',
            'asm(".text\\nnop");',
            'register int state __asm__("$2");',
            'int state __asm__("$2");',
            '#define HIDDEN __asm__\nvoid f(void) { HIDDEN("nop"); }',
            'void f(void) { __a\\\nsm__("nop"); }',
        ):
            with self.subTest(source=source):
                self.assertTrue(policy_errors(source))

    # GCC longlong.h's __mips__ umul_ppmm, as upstream writes it.
    UMUL_PPMM = (
        '#define umul_ppmm(w1, w0, u, v) \\\n'
        '  __asm__ ("multu %2,%3"\t\t\t\t\t\t\\\n'
        '\t   : "=l" ((USItype) (w0)),\t\t\t\t\t\\\n'
        '\t     "=h" ((USItype) (w1))\t\t\t\t\t\\\n'
        '\t   : "d" ((USItype) (u)),\t\t\t\t\t\\\n'
        '\t     "d" ((USItype) (v)))\n'
        '#define UMUL_TIME 10\n')

    def test_upstream_runtime_primitive_is_allowed_in_source_and_expansion(self):
        expanded = ('UDItype f(USItype u, USItype v) { DIunion w; '
                    '__asm__ ("multu %2,%3" : "=l" ((USItype) (w.s.low)), '
                    '"=h" ((USItype) (w.s.high)) : "d" ((USItype) (u)), '
                    '"d" ((USItype) (v))); return w.ll; }\n')
        self.assertEqual(policy_errors(self.UMUL_PPMM), [])
        self.assertEqual(policy_errors(expanded), [])

    def test_rejects_every_other_form_of_the_runtime_primitive(self):
        operands = ': "=l" (lo), "=h" (hi) : "d" (a), "d" (b)'
        for statement in (
            f'__asm__ __volatile__ ("multu %2,%3" {operands});',
            f'__asm__ ("mult %2,%3" {operands});',
            f'__asm__ ("multu %2,%3\\n\\tnop" {operands});',
            f'__asm__ ("multu %2,%3" {operands} : "memory");',
            '__asm__ ("multu %2,%3" : "=h" (hi), "=l" (lo) : "d" (a), "d" (b));',
            '__asm__ ("multu %2,%3" : "=l" (lo), "=h" (hi) : "d" (a), "r" (b));',
            '__asm__ ("multu %2,%3" : "=l" (lo), "=h" (hi) : "d" (a));',
            '__asm__ ("multu %2,%3" : "=l" (lo), "=h" (hi) : "d" (a), "d" ("b"));',
            '__asm__ ("multu %2,%3" : "=l" (lo), "=h" (hi) : '
            '"d" (({ __asm__ ("nop"); a; })), "d" (b));',
        ):
            with self.subTest(statement=statement):
                self.assertTrue(policy_errors(f'void f(void) {{ {statement} }}'))
        # The primitive does not excuse other assembly beside it.
        self.assertTrue(policy_errors(
            f'void f(void) {{ __asm__ ("multu %2,%3" {operands}); __asm__ ("nop"); }}'))
        self.assertTrue(policy_errors(self.UMUL_PPMM.replace('"multu', '"nop\\n\\tmultu')))

    CXX = '''/* int comment(void) { return 0; } */
# 1 "unit.cc"
struct Item { int count; Item() : count(0) {} bool Empty() const { return !count; } };
enum Kind { FIRST, SECOND };
static const int table[] = { 1, 2 };
template <class T> inline const T &Min(const T &a, const T &b) { return a < b ? a : b; }
extern "C" {
extern int func_000200(int);
static __inline__ bool Off(const Item &item) { return item.Empty(); }
int func_000100(int value) { Item item; { if (Off(item)) return func_000200(value); } return table[0]; }
}
'''

    def test_cxx_reader_finds_the_one_external_function(self):
        self.assertEqual([(item.name, item.internal, item.c_linkage)
                          for item in cxx_definitions(self.CXX)],
                         [("Min", True, False), ("Off", True, True), ("func_000100", False, True)])
        self.assertEqual(cxx_entry(self.CXX), "func_000100")
        require_source(self.CXX, "a/unit.cc", "unit")
        single = 'extern "C" __attribute__((noreturn)) void func_000100(void) { for (;;) ; }'
        self.assertEqual(cxx_entry(single), "func_000100")
        self.assertEqual(cxx_entry('extern "C" { int func_000100(int); }\nint func_000100(int a) { return a; }'),
                         "func_000100")
        self.assertEqual(cxx_entry("namespace n { static int a() { return 1; } }\n" + single),
                         "func_000100")

    def test_cxx_source_has_one_entry_with_the_retail_symbol(self):
        for source, message in (
            ("int func_000100(void) { return 1; }", 'needs extern "C"'),
            ("int Item::Count() const { return count; }", 'needs extern "C"'),
            ('extern "C" int Count(); int Item::Count() { return 1; }', 'needs extern "C"'),
            ('extern "C" { int a(void) { return 1; } int b(void) { return 2; } }', "found a, b"),
            ("struct Item { int Count() { return 1; } };", "found none"),
            ('extern "C" { int a(void) { return 1; }', "unbalanced braces"),
            ('extern "C" int a(void) { __asm__("nop"); return 1; }', "assembly"),
        ):
            with self.subTest(source=source), self.assertRaisesRegex(ValueError, message):
                require_source(source, "unit.cc", "unit")
        # The rule belongs to C++ only: a C source may define local helpers without static.
        require_source("int a(void) { return 1; } int b(void) { return a(); }", "unit.c", "unit")

    def test_boot_gate_rejects_preprocessed_assembly_before_cc1(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "unit.c"
            source.write_text('void f(void) { HIDDEN(); }\n')
            item = SimpleNamespace(name="unit", source_sha256=boot.normalized_digest(source))
            profile = {"id": "synthetic", "flags": {"cpp": [], "cc1": [], "as": []}}
            def fake_cpp(command, cwd, log, stdout=None):
                stdout.write_text('void f(void) { __asm__("nop"); }\n')
            with patch.object(boot, "check_profile", return_value=profile), \
                 patch.object(boot.cflags, "load", return_value={}), \
                 patch.object(boot, "REPLACEMENTS", (item,)), \
                 patch.object(boot, "source_path", return_value=source), \
                 patch.object(boot, "run", side_effect=fake_cpp) as run:
                with self.assertRaisesRegex(ValueError, "preprocessed input"):
                    boot.compile_objects(Path("cpp"), Path("cc1"), Path("as"), root / "out", None)
                self.assertEqual(run.call_count, 1)

    def test_level_gate_rejects_preprocessed_assembly_before_cc1(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "unit.c").write_text('void f(void) { HIDDEN(); }\n')
            profile = root / "profile.json"
            profile.write_text(json.dumps({"flags": {"cc1": []}}))
            def fake_cpp(command, cwd, log, stdout=None):
                stdout.write_text('void f(void) { __asm__("nop"); }\n')
            with patch.object(level, "ROOT", root), patch.object(level, "OUTPUT", root / "export"), \
                 patch.object(level, "BASE_PROFILE", profile), \
                 patch.object(level, "run", side_effect=fake_cpp) as run:
                with self.assertRaisesRegex(ValueError, "preprocessed input"):
                    level.compile_sources({}, [{"source": "unit.c"}], Path("cpp"), Path("cc1"),
                                          Path("as"), root / "out")
                self.assertEqual(run.call_count, 1)

    def test_profile_cannot_silently_keep_an_obsolete_witness_count(self):
        profile = json.loads(boot.PROFILE.read_text())
        profile["expected_function_witnesses"] = 20
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "profile.json"
            path.write_text(json.dumps(profile))
            with patch.object(boot, "PROFILE", path):
                with self.assertRaisesRegex(ValueError, "witness counts"):
                    boot.check_profile(Path("cpp"), Path("cc1"), Path("as"))
