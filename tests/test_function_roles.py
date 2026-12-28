"""The role index follows the authored sources, including moves and new work."""
import csv
import io
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import function_roles as roles  # noqa: E402


SOURCE = """/* RAC5 role
 * Symbol: func_A
 * Name: ReadCursor
 * Kind: descriptive
 * Subsystem: Tables
 * Confidence: high
 * Behavior: Reads the
 *   current cursor.
 * Evidence: Returns the cursor field.
 * Scope: USA, level A
 */
static int helper(int n) { return n; }
int func_A(void) { return helper(1); }
"""


class FunctionRoleTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve()
        self.source = self.root / "nonmatching/levels/body.c"
        self.source.parent.mkdir(parents=True)
        self.source.write_text(SOURCE, encoding="utf-8")
        self.enterContext(patch.object(roles, "ROOT", self.root))

    def git(self, *args):
        return subprocess.check_output(["git", *args], cwd=self.root, text=True).strip()

    def test_comments_and_helpers(self):
        self.assertEqual(roles.roles(self.source)[0]["Behavior"], "Reads the current cursor.")
        self.source.write_text('char *text = "/* RAC5 role */";\n', encoding="utf-8")
        self.assertEqual(roles.roles(self.source), [])

    def test_cxx_source_needs_the_role_of_its_entry_only(self):
        body = """struct Cursor { int value; int Get() const { return value; } };
template <class T> inline T Twice(T n) { return n + n; }
extern "C" { int func_A(Cursor *c) { return Twice(c->Get()); } }
"""
        self.source = self.source.with_suffix(".cc")
        self.source.write_text(SOURCE[:SOURCE.index("static int")] + body, encoding="utf-8")
        self.assertEqual([item["Symbol"] for item in roles.roles(self.source)], ["func_A"])
        self.source.write_text(SOURCE[:SOURCE.index("static int")].replace("func_A", "Twice") + body,
                               encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "role symbol"):
            roles.roles(self.source)

    def test_invalid_or_ambiguous_entry(self):
        for source, error in (
            (SOURCE.replace("high", "unsure"), "Confidence"),
            (SOURCE.replace("descriptive", "accepted"), "Kind"),
            (SOURCE.replace(" * Name: ReadCursor\n", ""), "Name"),
            (SOURCE.replace("Symbol: func_A", "Symbol: helper"), "role symbol"),
            (SOURCE + SOURCE, "duplicate role"),
            (SOURCE + "int other(void) { return 2; }\n", "missing role for other"),
        ):
            with self.subTest(error=error):
                self.source.write_text(source, encoding="utf-8")
                with self.assertRaisesRegex(ValueError, error):
                    roles.roles(self.source)

    def test_changed_sources_only_and_promotion(self):
        self.git("init", "-q")
        legacy = self.root / "src/boot/legacy.c"
        legacy.parent.mkdir(parents=True)
        legacy.write_text("void old(void) {}\n", encoding="utf-8")
        self.git("add", "src")
        base = self.git("write-tree")
        self.git("add", "nonmatching")
        table = roles.generate(base)
        rows = list(csv.DictReader(io.StringIO(table), delimiter="\t"))
        self.assertEqual([r["source"] for r in rows], ["nonmatching/levels/body.c"])
        legacy.write_text("void old(void) { return; }\n", encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "legacy.c: missing RAC5 role"):
            roles.generate(base)
        self.git("restore", "--worktree", "src")
        data = self.root / "src/data/boot/tables.c"
        data.parent.mkdir(parents=True)
        data.write_text("u32 table[1] = {0};\n", encoding="utf-8")
        self.git("add", "src/data")
        self.assertEqual(roles.generate(base), table)
        self.git("mv", "nonmatching/levels/body.c", "src/boot/body.c")
        self.assertEqual(roles.generate(base), table.replace("nonmatching/levels", "src/boot"))
        self.source = self.root / "src/boot/body.c"
        self.source.write_text(SOURCE.replace("ReadCursor", "GetCursor"), encoding="utf-8")
        self.assertIn("GetCursor", roles.generate())
        self.source.unlink()
        self.assertEqual(len(roles.generate().splitlines()), 1)
