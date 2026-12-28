# Initialised data in C

Each label has one array definition under `src/data/`. For example, a block
whose length varies between placements can look like this.

```c
f32 run_speed[] = {
#include "data_inc/D_L01_001F3FAC.inc"
};
```

The include file is private. The values come from the contributor's own
[disc dump](building.md). A successful comparison shows that the compiled
symbol with the recorded name and element type reproduces every byte at
the recorded places and sizes. Different C types can represent the same
bytes. The comparison cannot recover original names or prove that the
values were found independently of the disc. The program gates still take
their data from the disc.

## Reproduce the comparison

Dump the [two releases](versions.md) with `tools/versions.py`. Checking
one release needs only that dump and the public tables and sources. Use
the [level gate tools](../contributing/toolchain.md). Set the environment
variables below to the pinned GNU EE preprocessor, ProDG 2.95.3 C compiler,
GNU EE assembler and Windows loader respectively.

```sh
python3 tools/data_in_c.py verify --version us \
  --cpp "$CPP" --cc1 "$CC1" --as "$AS" --windows-runner "$WIBO"
python3 tools/data_in_c.py verify --version pal \
  --cpp "$CPP" --cc1 "$CC1" --as "$AS" --windows-runner "$WIBO"
python3 tools/gen_progress_report.py
```

Omit `--version` to compare both releases. On Windows, add `--wsl DISTRO`
and optionally `--wsl-user USER` with absolute Linux tool paths to write
the many small files locally and run the tools in WSL. The loader is
optional on hosts that can start the Windows compiler directly.

The tool checks the program hashes and the compiler trial pins. For each
program it selects its definitions, writes the includes under
`build/data/<version>/<program>/data_inc/`, expands them for the preprocessor
and compiles one translation unit with size checks. Each global object's
bytes and size must agree with the disc before relocation. A differing
block gets no credit and the command fails. The other release's rows in
`progress/data.tsv` survive a single-release run.

## Names

A block starts at an address that the code or another block names and runs
to the next one, so an object whose middle has a name of its own is two
blocks. One object has one label in every module and in both releases: the
module and USA offset of its first place, such as `D_L01_00204968`
(`weapon_grid_items`). Readable names, record types and comments come from
the functions that use the block. A block that keeps its label has no use
that says what it is. The code itself still names data by address:
`config/data_in_c.tsv` and the two `data_blocks.tsv` tables lead from an
offset in a module to the label and its name.

## Edit a definition

`config/data_in_c.tsv` maps a stable label to its element type, C source
and name. Use the label in the first column for edits. For example, given
evidence of a speed array, the command would be

```sh
python3 tools/data_in_c.py set D_L01_001F3FAC --type f32 --name run_speed --comment "Running speed by state."
```

Use several labels to apply one type or comment. A name must be unique.
Keep comments in words and above the definition. Never put disc values
in comments, sources or the catalogue. After editing names in the table,
run `python3 tools/data_in_c.py rewrite` to refresh the declarations and
keep their comments. Reverify both releases after edits.

The scalar types are `s8`, `u8`, `s16`, `u16`, `s32`, `u32`, `f32` and
`char`. Pointers occupy a word. For a known record layout put a plain
struct or typedef struct declaration in `include/data/*.h`. Give each
field its own declaration. Named nested records, pointers and arrays
with positive decimal bounds are supported. Use explicit fields for
nonzero padding. The layout reader checks alignment, bounds and padding
at every placement and the compiler checks element and array sizes.

## Refresh placements and sources

After both level gates, regenerate the placements and private declaration
evidence with `tools/data_places.py` and run `python3 tools/data_in_c.py split`.
The split uses both releases together. A declaration must fit every
placement. Where evidence is missing or ambiguous the tool recognises
terminated text and otherwise uses the widest aligned unsigned scalar.
A block of zeros everywhere has an explicit zero initializer. A private
size macro supplies the bound when such a block varies in length.

A shared label keeps one definition across releases. Blocks used by
several modules live in `shared/`. Other folders follow the owning program.
File names follow the subsystem in the function role index when available.
Repeated splits retain existing names, types and comments. Reconcile
conflicting edits before rerunning the split.

## Scope and public checks

Boot counts `.data`, `.rodata` and `.gcc_except_table`. The linker names,
VU overlays and register metadata are excluded. Each SNR2 module counts
the interval from the end of code up to the inferred start of zero-filled
storage, including the alignment before that boundary. The stored BSS,
symbol names and relocation tables are excluded. LEVEL_21 repeats the
code and layout of LEVEL_15 but has different initialised data. Both
files are compiled and compared separately. Each block counts once
through LEVEL_15 and must match in both. Shared blocks count at each retained
placement. Both ByteMatch reports have the sums, separately from code, for
the release and for each category.

| Release | Retained programs | Counted bytes | Matching bytes |
| --- | ---: | ---: | ---: |
| NTSC-U | 21 | 5,750,456 | 5,750,456 |
| PAL | 21 | 5,486,136 | 5,486,136 |

The [section measurements](../../progress/data.tsv) give the breakdown.

```sh
python3 tools/data_places.py --check
python3 tools/data_in_c.py check
python3 tools/gen_progress_report.py --check
```

These checks use public metadata and declarations only. They validate
coverage, names, sizes, source forms and report consistency. Only a
private verification run compares the compiled bytes.
