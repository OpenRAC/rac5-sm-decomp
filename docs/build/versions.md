# USA and European releases

USA (SCUS_976.15) is the default. Europe (SCES_550.19, `--version pal`) uses the
same accepted sources and compiler routes wherever possible. The two releases
have separate positions, links, whole-program comparisons and progress reports.
See [building](building.md) for disc verification and [the toolchain](../contributing/toolchain.md)
for the private compiler and linker arguments.

## Inputs and placement

Run `tools/versions.py dump` for both discs. Keep the USA programs under
`baserom/` and the European ones under `baserom/pal/`. The tools check the
extracted programs against the hashes under `config/versions/`. No disc bytes
belong in a tracked file.

```sh
python tools/carry.py --version pal
python tools/carry.py --version pal --check
```

The first command regenerates `config/versions/pal/levels/bodies.tsv` and
`addresses.tsv`. The second compares them with a fresh measurement. The
search masks the fields the SNR2 loader relocates. Long matches establish
local shifts. Short matches must fit between neighbors. Where the same short
code stands more than once in a gap, the order of the module and the shift of
the addresses that each copy refers to decide. A gap with the same
shift on both sides can suggest an address without qualifying a body.
Local call targets and signed high/low pairs give additional address pairs.
Each run includes its first and last USA addresses. The shift is constant
at the observed points. A lookup outside the runs fails. No search result
earns C credit by itself.

Keep unchanged C in its USA file. A changed source follows the same path
under `src/pal/`. List each of its placements in
`config/versions/pal/levels/placements.tsv`, with a tab between fields.

| Field | Meaning |
| --- | --- |
| module | Filename including .REL |
| offset | European module offset, decimal or with a 0x prefix |
| size | Compiled body length in bytes, excluding alignment |
| source | Path under src/pal/levels |
| us_offset | USA counterpart in this module, empty for a European addition |
| like | Accepted USA source selecting the compiler route, empty to use the counterpart |
| flags (optional column) | Space-separated replacement for the extra flags of that route |

Prefer a `like` source whose route has the wanted flags. Two flag sets have no
such source and are named in the column, each with its reason in the gate's list:
`-fopt-stack -g -mno-check-zero-division` with `-fno-sched-interblock` for the
language grid renderer (656 bytes; the usual route schedules across blocks and gives
668), or with `-fno-rerun-loop-opt` for the two font renderers with a fifth glyph byte
(the second loop pass keeps another value in a register). Rows for a shared source
must agree.

For a European variant shared across modules, the optional
`levels/bindings.tsv` in the same configuration directory records
`module`, `source`, `symbol`, `offset` in that order. Each row gives a
module-local offset for an address name used by that source. Explicit
bindings cannot replace an import or export. The linker verifies the
reference at each use. `levels/absolute_symbols.tsv` holds the two names that stand for
the size of an embedded image, in the format of the USA table of that name. Keep the placement and binding tables free of
compiler output and game bytes.

Address names in C retain their USA meaning. European-only names take
the form `func_PAL_L01_123456` or `D_PAL_L01_00123456`, with `FE` for the
frontend. Imports keep their names even when all their link values are zero.

The boot has a separate pairing table in `config/versions/pal/boot/bodies.tsv`.
Both address columns are hexadecimal, lengths are decimal. The USA start
identifies the accepted object even if its source filename differs from
its symbol. `addresses.tsv` records the named and relocation-derived pairs.
The added BinkSetSoundTrack uses the BinkSetSoundSystem route.

## Rebuild

Run the USA boot trial gate to produce the checked objects under
`build/boot-compiled-objects/`. Use separate private work directories for
PAL. The shell variables below stand for the same pinned tool arguments
as the corresponding USA gate. `BOOT_COMPILERS` includes `--cpp`, `--cc1`,
`--as`, the extra compiler and assembler directories and any loader options.
`LEVEL_COMPILERS` includes the three base tools, `--extra-cc1`, `--extra-as`
and any loader options. The program gate accepts `--windows-runner` too.

```sh
python tools/pal_boot_gate.py --version pal $BOOT_COMPILERS --output-dir "$BOOT_WORK"
python tools/pal_level_gate.py --version pal baserom/pal/SCES_550.19.iso \
  $LEVEL_COMPILERS --linker "$LD" --output-dir "$LEVEL_WORK" --batch-link-size 25
python tools/pal_program_gate.py --version pal --assembler "$SN_AS" --linker "$LD"
```

Use distinct working directories from the USA run. When a native Windows
assembler runs under WSL it needs working Windows interop and a Windows-visible
export directory. The Linux compilers need a native Linux work directory.

The boot compiler prepares the variants present in `src/pal/boot/`.
The level compiler builds one object per source. The original placement
provides the reviewed local aliases and compiler helper names. The linker
uses European addresses, accounts for symbol addends and verifies every
named import call. Read-only tables have their own linked sections and
dispatch checks. A differing body, pool or literal fails the gate.

The program gate assembles every code interval with the measured SN tools,
links boot objects, inserts checked C ranges and compares every file byte.
Non-code data and ELF packaging come from the verified input. Code without
a C replacement stays in the assembly baseline. `--assembly-only` checks
that baseline independently and cannot produce a C progress receipt.
The gates check file bytes. USA runtime load addresses are specific to USA.

## Count and check

```sh
python tools/progress_status.py --version pal --write
python tools/progress_status.py --version pal --check
python tools/gen_progress_report.py --version pal
python tools/gen_progress_report.py --version pal --check
```

The write pass needs the complete program receipt and rebuilt files under
`build/pal/programs/`. It measures boot intervals from European symbols
and compiled extents, excludes linker residue and zero alignment, and keeps
branch delay slots. For levels, calls, exports and pointers suggest entries
outside compiled spans. The code of LEVEL_21 must equal LEVEL_15 before
the duplicate is omitted. The USA shape counter groups relocation-masked
pieces, using the largest multiplicity in any one module. These are
candidate functions. Unresolved boundaries can change the estimate.
Only the code that [`config/handwritten_asm.tsv`](../../config/handwritten_asm.tsv) lists
for USA counts as original assembly here. Its instructions and registers must be
the same in PAL. A jump target or the halves of an address may have moved.
Assembly fallback earns no credit.

The snapshot consists of `status.json` and `shape_units.tsv` under
`config/versions/pal/`. Both commands accept `--pal-dir` for a private
snapshot. The report defaults to `progress/pal/report.json` and accepts
`--output`. Without `--version` it writes the reports of both releases.
