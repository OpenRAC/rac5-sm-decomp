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

The code can name an address inside an array or record. A named address
is a candidate boundary. A reviewed block keeps the label of its first
fragment across placements, even when its length varies. Labels normally
give the module and USA offset, such as `D_L01_00204968` (`weapon_grid_items`).
PAL-only labels start with `D_PAL_`. Look up the containing interval in the
release's boot or level `data_blocks.tsv` and use its label in
`config/data_in_c.tsv`. Names and types describe observed uses. Some objects
still span several blocks, and unclassified trailing fields can include
storage beyond the object.

### Object classes

The [class registry](../research/level-data-tables.md#class-registration-and-callbacks)
contains pairs of keys and descriptor pointers. The loader searches across
the `ClassEntry` arrays up to a separate count. Each descriptor has one
104-byte [ObjectClass](../../include/data/classes.h) definition. For example,
`thresher_a_class` points to `thresher_a_class_name` and the optional
`thresher_a_class_fields` text. The loader hashes that text and checks the
revision. The hook fields record addresses without assigning prototypes.
Repeated resource names after a descriptor are outside the record.

Look under `src/data/*/classes*.c`. The stem comes from the name reached
through the descriptor. Distinct versions of a part use the lowest module
that references each version as a class part, such as `bolt_class_name_l01`
and `bolt_class_name_l22`. A registry fragment named `class_registry_from_`
followed by a class starts with that class in each of its placements.
The [USA callback catalogue](../../config/levels/class_callbacks.tsv) requires
a matching name hash. The LEVEL_16 robot torso entry has a different key.
Its descriptor name follows the pointer. Two additional descriptors belong
to the alternate LEVEL_03 torso and the LEVEL_08 animated piece outside
the registry.

### Review boundaries

[`config/data_cuts.tsv`](../../config/data_cuts.tsv) refines the initial
fragments before joins. A dash in the first column means to split the
fragment at the positive decimal byte offset and give its remainder the
specified label. This separates unrelated tails, including text adjacent
to class descriptors. An offset of zero requires a specific preceding
fragment in the same section. It gives a distinct label to that occurrence
of an ambiguous fragment without moving the boundary.

[`config/data_joins.tsv`](../../config/data_joins.tsv) gives each pair
of fragments and the reason to join them. Run `python3 tools/data_places.py --join`
to apply changes without gate objects or discs. Each pair must be adjacent
in order in one section wherever both labels occur. A missing successor
ends the chain unless another listed successor is present. The placement
tables keep interior addresses and labels in `# interior` comments so
`--check` can replay the joins. The tables retain the refined fragments.
To remove or move an existing cut, regenerate from the gate objects.
Update affected definitions and the catalogue together, then verify both
releases.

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
Sources group related objects by subsystem. For new labels the split tool
uses the subsystem in the function role index when available.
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
