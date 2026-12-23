# SNR2 function-boundary and shared-code audit

[`tools/level_function_inventory.py`](../../tools/level_function_inventory.py)
analyzes all 21 hash-pinned USA `LVL/*.REL` modules. It gathers possible
function starts from direct `jal` targets, the exported `lib_main` entry and
code addresses in packed local pointer relocations. It partitions every
candidate code interval between those starts, checks `jr $ra` return/delay
slots and zero tails, and rejects a clean boundary when a direct branch or
jump enters its interior from another interval. This is a **candidate-entry
inventory**, not a declaration that every row is a real function. Pointer
tables can contain jump-table basic blocks; valid instructions can also occur
in embedded data.

The pinned private run produced:

| Classification | Candidate intervals |
| --- | ---: |
| Direct-call/export start with bounded return and zero tail | 74,051 |
| Relocated pointer start with bounded return and zero tail | 22,321 |
| No return before the next candidate start | 19,510 |
| Nonzero bytes after the last observed return | 8,474 |
| **All candidate entry intervals** | **124,356** |

The 74,051 stronger bounded candidates cover **26,702,516 body bytes by
placement**. The full candidate code intervals cover **36,341,888 bytes by
placement**. Their gap is not automatically unimplemented code: it includes
uncertain function bodies, alignment and possible embedded data.

For every bounded candidate, the tool records a raw body SHA-256 and a second
SHA-256 after masking only fields at measured relocation sites. The masked
hash also includes each site's offset, relocation kind, named symbol and
addend. This exposes code that moves between levels without publishing code
bytes. **Masked equality is only a review lead**: two different globals or
callees may have the same masked instructions. Groups containing multiple
occurrences in one module are especially ambiguous and are not collapsed in
the conservative lead measure.

Raw, byte-identical bounded bodies account for **23,765,324 distinct candidate
bytes**, compared with 26,702,516 placement bytes. The strictly exact audit
also drops the complete identical code interval of `LEVEL_21.REL` after
keeping `LEVEL_15.REL`, then deduplicates non-overlapping raw-identical
bounded bodies only when a group occurs at most once per retained module.
That leaves an **upper bound of 33,168,892 candidate interval bytes**. It is
still an upper bound because relocated addresses can hide more shared code,
and the input intervals may contain data. The much smaller **4,106,316-byte
relocation-masked conservative lead** applies only to the stronger bounded
bodies and is *not* a proven lower bound or a report denominator.

For placement review, the deduplicated intervals can still transfer naming
evidence to the omitted module. The USA `LEVEL_15.REL` and `LEVEL_21.REL`
code bytes agree at the same offsets. Their code relocation descriptors,
packed high/low pairings and named call imports also agree. On `a4d7103c8`,
184 catalogue labels from `LEVEL_15` carried evidence to `LEVEL_21`,
including 37 named starts outside all accepted C ranges on that revision. Check the
catalogue function and placement extents separately. For example,
`WAD_OffsetsToPointers` at `0x0ED5E8` is a 284-byte catalogue function at
the start of a 512-byte accepted range covering two functions. Linking a
C source at either module still requires validated local data and call
targets and a complete module check.

With your lawful pinned USA disc, run:

```sh
python tools/level_function_inventory.py --write baserom/SCUS_976.15.iso
python tools/level_function_inventory.py --check
python tools/progress_status.py --write
```

The tracked [`function_inventory_summary.json`](../../config/levels/function_inventory_summary.json)
contains metadata and counts only. Detailed per-module TSVs and
`exact_duplicate_groups.tsv` / `masked_review_leads.tsv` stay under ignored
`build/level-functions/` because they are large, generated research worklists.
`--check` validates the public snapshot and its source-catalogue hashes without
the game; the private `--write` run is needed to reverify the analysis itself.

Before a game-wide [ByteMatch objdiff report](https://github.com/Veradictus/ByteMatch/blob/master/docs/getting-started.md)
is published, the uncertain rows need function/control-flow review and masked
families need target-equivalence checks. No exact unique-code denominator or
game-wide percentage is claimed from this audit.

## Independent function-boundary cross-check

A separate private Ghidra 12.1.3 project imported all 21 pinned candidate
code slices at module offset `0x80` with an R5900 language extension. The
authored [`ExportFunctionBounds.java`](../../tools/ghidra/ExportFunctionBounds.java)
exports only entry/body metadata. The
[`level_ghidra_crosscheck.py`](../../tools/level_ghidra_crosscheck.py) tool
requires the Ghidra body to be contiguous from the same candidate entry and
to end at the independently inferred return boundary. A nonzero tail after
that boundary stays unclassified but does not invalidate the agreed body.
The identical
`LEVEL_15`/`LEVEL_21` code intervals produced identical Ghidra export hashes,
an additional repeatability control.

Across all modules, **91,350 candidate boundaries** and **25,823,716 body
bytes by placement** agree exactly between the two methods. Ghidra alone
proposed **2,689** entries; the static call/pointer audit alone proposed
**27,692**. Of the agreeing bodies, **7,891** have a nonzero tail beyond the
return and are kept in a separate review class. The differences are private
review worklists. Ghidra's raw-code
import excludes module data and can miss calls or misclassify embedded data;
agreement is corroboration, not proof that every other address is non-code.
Among 1,655 shared entries with no return before the next candidate start,
**1,634** have a Ghidra body that is noncontiguous or crosses that next start.
These cannot be sized correctly by a simple next-entry rule; they need a
control-flow/body-range review. The remaining 21 appear as short terminal
call/tail forms and are also left unaccepted.
An optional body-range export now records Ghidra's actual address sets rather
than only minimum and maximum addresses.
[`level_flow_ranges.py`](../../tools/level_flow_ranges.py) finds **32,805,452
bytes by placement** assigned to Ghidra function bodies and **1,590 static
candidate starts inside another Ghidra body**. Of these, **1,209** also have a
direct non-call branch/jump from that same Ghidra body to the candidate start.
This independently supports an internal-block interpretation; the other **381**
have no such direct edge and remain particularly important for indirect-flow
and table review. Neither class is automatically removed from the candidate
inventory. A code-only
Ghidra import can also leave real address-taken code unowned; the range pass
does not prove an exhaustive function inventory.
See [`tools/ghidra/README.md`](../../tools/ghidra/README.md) for reproducing the
analysis with a lawful image and local Ghidra installation.

### Full-module flow review

An isolated second Ghidra pass imported each **complete pinned REL** while
marking only the known code interval executable. Unlike the code-only import,
this exposes data pointers and some computed jump/call references. The
[`level_full_module_flow.py`](../../tools/level_full_module_flow.py) audit verifies
the pinned module hash and relocation sites, checks computed-flow instruction
forms, and assigns all **1,590** previously inside-body candidate starts to
review categories:

| Full-module evidence | Candidate starts |
| --- | ---: |
| New Ghidra function entry with a cross-body call | 21 |
| Packed data pointer and same-body computed jump | 1,285 |
| Same-body direct control-flow edge | 34 |
| Inside the newly identified called function's body | 21 |
| Contiguous predecessor with no terminating transfer | 229 |

Among the **381** starts that lacked a direct edge in the first pass, the
corresponding counts are **21, 110, 0, 21 and 229**. The 21 called entries are
one per module; they were hidden by the code-only function grouping. These
categories settle which evidence to review for each disagreement, but do not
promote Ghidra's auto-analysis to accepted retail function boundaries. The
229 linear cases still lack a recovered indirect reference and need particular
care before any function split. The full import also invented **21** synthetic
header entries and **5** functions in non-executable data; these 26 are
excluded. The full-module function and reference exports for identical
`LEVEL_15`/`LEVEL_21` intervals have identical hashes, a repeatability check.
All complete REL files and detailed worklists remain private. The tracked
[`full_module_flow_summary.json`](../../config/levels/full_module_flow_summary.json)
contains only counts and hashes, never program bytes. See the
[reproduction commands](../../tools/ghidra/README.md#full-module-flow-review).

### Boundary coverage before a function total

The pinned full-module Ghidra export proposes **101,769 in-code function
entries** across the 21 modules. The independent
[`level_boundary_coverage.py`](../../tools/level_boundary_coverage.py) pass checks
those exports against the pinned code slices and counts owners for each byte.
It finds **35,297,840 singly owned bytes** and **1,044,048 unowned bytes** in
the 36,341,888-byte placement scope, with no overlapping Ghidra ranges.
Among the unowned bytes, **555,123 are nonzero**, spread over **12,384 gaps**;
89 of those gaps contain a static direct-call candidate and 3,544 contain a
relocated-pointer candidate. These are review priorities, not 12,384 newly
declared functions: embedded data and missed code both remain possible.

All 21 `called_function_lead` cases belong to the historical GNU C++ exception
runtime. Each pinned module contains five adjacent relocated frame-description
entries that share one CIE and give these body sizes in order: 24 bytes for
`std::terminate`, 16 for `__default_unexpected`, 16 for `std::set_terminate`,
16 for `std::set_unexpected` and 24 for `std::unexpected`. The 32-byte
Ghidra region combines the default wrapper and the following setter. The
wrapper calls the preceding terminate dispatcher, whose initial handler
reaches the named `abort` import. The unexpected dispatcher initially reaches
the wrapper through a relocated handler slot. The direct-edge scan found
zero incoming direct transfers to the wrapper in the 21 placements.
The setter has its own frame-description entry and returns the previous
terminate handler. The separate extents agree with the accepted setter
placements. The historical GNU implementation corroborates these roles.
See [exception.cc](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/exception.cc#L36-L79)
and [libgcc2.c](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/libgcc2.c#L3037-L3052).

A wider scan on `782bce7a` found 586 frame-description entries covering
49,568 code bytes across the 21 USA modules. All 399 entries that overlap
accepted C agree with its extent. The static inventory marks the remaining
187 as having no return before the next candidate start. In 61 of those,
a relocated exception-region pointer cuts the provisional interval before
a return still inside the described frame. The other 126 contain no
`jr ra` within their frame. These are boundary observations.

The second measured legacy CIE layout has an empty augmentation. Its
2,052 frame-description entries cover 191,432 bytes. On `ca63e300`, 1,907
agree exactly with accepted extents and 145 have no accepted overlap. The
empty CIE layout supplies range evidence. Exception-table cut annotations
apply to the measured `eh` layout.

With Rabbitizer 1.16.2, run
`python tools/level_unwind_boundaries.py baserom/SCUS_976.15.iso` to reproduce
the return-cut classifications. The command validates the disc and module
pins and prints a JSON review report. Each positive row records the
candidate start, inventory limit and frame end.

At commit
`d7f99c0b`, the 33,620 accepted C placements occupy only 1,649 masked static
shapes. One 56-byte shape occurs 416 times in a single module, so one masked
hash cannot stand for one distinct function.

After regenerating the private candidate inventory and full-module Ghidra
exports, run `python tools/level_boundary_coverage.py --write`; its detailed
`build/level-functions/unowned_code_gaps.tsv` remains ignored. The tracked
[`boundary_coverage_summary.json`](../../config/levels/boundary_coverage_summary.json)
contains only counts and input hashes, and CI runs the public `--check` mode.
A game-wide function denominator still requires classifying the unresolved
boundaries and code/data gaps, reviewing cross-level source identity and
mapping accepted C to the same canonical identities. Until that catalogue is
qualified, the ByteMatch function count uses candidate functions instead: the
candidate boot code intervals and the relocation-masked level shape units of
[`config/levels/shape_units.tsv`](../../config/levels/shape_units.tsv), as the
[progress notes](../../progress/README.md) explain.

### Relocation-backed entries missed by Ghidra

The [called-boundary audit](../../tools/level_called_boundaries.py) checks the
nonzero uncovered gaps that contain a statically decoded direct call. It
requires the call site to have a pinned local 26-bit jump relocation to the
candidate entry, then verifies the returning body's bytes, reachable control
flow, delay slots and extent against the pinned USA module. It also rejects an
external direct edge or relocated code pointer into a reviewed body's interior.
Ghidra does not
own these callers or entries, so its absence is not treated as evidence that
the relocated calls are data.

The private run found **93 relocation-backed candidate entries at 99 call
sites**. **92 entries** have closed returning body witnesses covering **15,456
placement bytes**, with no overlap; one `FRONTEND.REL` entry at `0x22C0` has
unresolved indirect flow and no return before the next static entry. At commit
`c391953a`, 58 of the 92 returning placements already had accepted C, leaving
**34 newly corroborated boundary placements** (10,964 placement bytes). The
tracked [boundary table](../../config/levels/called_boundary_witnesses.tsv) and
[summary](../../config/levels/called_boundary_summary.json) contain metadata only;
the detailed caller and flow review remains ignored.

These witnesses establish entry and returning body evidence at those
placements. They do not establish that all placements with one masked hash
share a source function: some shapes recur more than once in a module and
local data targets can differ. They add no C match credit or game-wide
function denominator. Reproduce them after the private inventory and gap
audit with `python tools/level_called_boundaries.py --write
baserom/SCUS_976.15.iso`; CI checks the public pins without the disc.

### Reviewed source-role identities across levels

The [family-identity audit](../../tools/level_family_identity.py) records a first,
deliberately narrow set of cross-level identities. Its
[specifications](../../config/levels/family_identity_specs.tsv) select two
collision-free masked shapes, and its
[C controls](../../config/levels/family_identity_controls.tsv) name previously
accepted source placements. The private pass checks every selected boundary
against accepted C or a relocation-backed witness; it also requires a caller
context unique within each module and common to every family member. It
compares normalized C control logic, local data targets, named relocations and
unique callee roles. One family requires a unique matching 64-byte data window
at each placement; the other uses two matching target windows at fixed
body-relative offsets, one independently unique per module.

The first two families cover **29 placements**: a 64-byte body in 13 modules
with four accepted C controls, and a 96-byte body in 16 modules with fifteen
accepted C controls. A further strict pass selected **150 families at 1,980
placements** for which every masked-shape placement already has accepted C,
the normalized C logic agrees, and no shape repeats within its module. Of
those families, 92 have no local data target, 57 have independently unique
matching data windows, and one meets the paired-target rule. The resulting
[placement map](../../config/levels/reviewed_family_placements.tsv) also admits
**15 further families** whose 204 accepted C controls anchor 66 other
placements with exact full-module Ghidra boundaries and the same caller,
callee and data-role checks. Two candidate families with only three C controls
were held back. These steps established 167 source-role identities under the
explicit rule at 2,279 placements, with 2,203 fixed accepted C controls.

For shapes that recur within one module, the specification can instead select
one unique 64-byte caller context. A further **115 context-partitioned
families at 1,106 accepted C placements** meet the same C, data and callee
checks. A shape is never grouped wholesale: every selected context occurs
once in each member module and has no conflicting accepted C logic or extra
placement admitted by the same strict context rule. The scoped map now
contains **282 identities at 3,385 placements**, with 3,309 fixed C controls
(265 families fully accepted C, 17 still partial). The
[summary](../../config/levels/family_identity_summary.json) pins
the evidence without publishing game bytes. Callees are checked for role and
boundary; the audit does not assert that each callee is itself one shared
source function.

These are scoped identities, not a complete function catalogue.
They add neither C credit nor a game-wide denominator; the overall function
measure remains `0/0`. Future families need the same explicit source-role
review, and masked shapes repeated inside one module remain excluded from
automatic identity grouping. Reproduce the private pass with
`python tools/level_family_identity.py --write baserom/SCUS_976.15.iso` after
the boundary inventory; CI checks the public evidence pins without the disc.

## Structural translation leads

[`level_translation_families.py`](../../tools/level_translation_families.py)
filters masked groups to one placement per module, requires every boundary
to agree with Ghidra, preserves named relocation symbols and addends, and
requires local HI16/LO16 data references to move by one consistent
module-specific delta when the body has HI16 data references. If two data
regions move by different offsets, an alternate review path requires an
identical **64-byte data window unique within each module payload** at every
corresponding HI16 target; unpaired LO16 values must follow one of the
verified low-half shifts. With no HI16 targets, the data shift is zero and
unpaired LO16 values must still agree. A further
closed local-callgraph pass requires each
J/JAL target either to be the same relative offset within the body or to
identify a Ghidra-corroborated callee family already accepted by those rules.
Unknown code targets, 32-bit pointers, differing target families and open
callgraph dependencies remain excluded. The audit also considers pointer-only
and nonzero-tail bodies when their complete body boundary agrees with Ghidra;
their uncertain surrounding bytes are not included. **2,415 groups** passed
the combined structural checks, including **958** closed local-callgraph
groups, **496** groups involving a pointer-only or nonzero-tail placement, and
**36** groups requiring unique data windows. They contain **8,146,612**
placement body bytes but only **687,372** body bytes
when one representative per group is counted. Their additional candidate
savings beyond raw-identical groups are **5,444,816 bytes**, giving a
**27,724,076-byte conditional structural-lead scenario** over the original
candidate intervals. It assumes those leads really share code; this number is
*not* a proved upper bound on unique game code or a progress denominator.
The saving uses connected components of exact and structural body links, so
overlapping evidence cannot subtract a placement twice.

The largest lead has a **32,796-byte** body in all twenty numbered levels.
Ghidra agrees with its boundary in every placement. Each placement has the
same 82 named call relocations, while all 47 local HI16 data references
translate by one consistent offset for that level; the remaining unpaired
low reference follows the same offset modulo 16 bits. This strongly supports
one shared code template, while the game-level role and source identity still
require review. Local code targets that do not satisfy the callgraph closure,
nonuniform data translations and uncertain function ownership remain in the
unresolved worklists. This pass narrows disagreements; it does not finish the
game-wide function catalogue.

## Splitting oversized candidate intervals

Some static next-entry intervals appear to contain several functions. The
[`level_split_dedupe.py`](../../tools/level_split_dedupe.py) review only splits an
interval, including pointer-only and nonzero-tail parents, at each selected
sub-body for which the code-only and full-module
Ghidra analyses agree, its end contains `jr $ra` plus the delay slot, and any
gap *inside that sub-body* contains only zero bytes with no relocation site.
Bytes outside selected sub-bodies are left unique even if they look similar.
The pinned private pass found **3,729 parent intervals by placement**
(6,813,016 body bytes) with **6,245** qualifying segments spanning 6,518,180
bytes; the other **294,836 body bytes** stay uncollapsed. Reference/translation and
callgraph checks closed **176** split-segment families plus **243** existing
static families whose calls now resolve to those segments. Another 131 raw-
identical split groups served as target controls. Detailed addresses remain
in ignored worklists.

For relocations into initialized data, the split audit also accepts the
unique, matching 64-byte windows used by the static audit. All-zero windows
need different evidence: a target within 32 bytes must have two distinct
already accepted families pointing to it at the same relative sites in both
modules, each edge must identify just one target per module, and the full
span between target and anchor must remain zero. This additional conditional
rule resolves **80 groups** spanning **915,944 placement bytes**. It uses
earlier structural families only as anchors; neither the anchors nor these
new groups are certified source-level equivalents. The private
`split_translation_review_leads.tsv` lists every newly closed family.

When some placements in a masked family have different data objects, the
audit tries a pairwise-compatible subgroup instead of rejecting all of them.
The local-callgraph closure then requires the callee to be corroborated in
**every module occupied by its caller**. Of 162 provisional subgroup leads,
31 pass this closure, covering 455,924 placement bytes. One 796-byte family
closes in 15 levels; its 9,196-byte caller closes in 13 of those levels. The
other five callee placements remain outside that subgroup. This keeps the
partial family from being treated as a shared source in levels where its data
identity still differs.

The audit removes each selected parent from exact duplicate grouping before
adding its disjoint verified segments, while leaving the residual bytes
unique. It then recomputes connected components of exact and structural links.
Exact candidate savings rise from **1,846,532** to **3,019,468 bytes** and
combined candidate savings from **7,291,348** to **11,543,440 bytes**. This
yields a **23,471,984-byte conditional candidate scenario**, 4,252,092 bytes
below the prior scenario. The calculation never counts a parent and its split
segments at the same time. Ghidra-derived starts and structural equivalence
remain review leads, so this is **not** a qualified unique-code denominator or
a ByteMatch percentage. The compact
[`split_dedupe_summary.json`](../../config/levels/split_dedupe_summary.json)
records counts and input hashes only.

## Contiguous switch-body review

For an entry-screened shortlist, generate a local review and pass it to the
candidate report.

```sh
python tools/level_entry_review.py --programs baserom \
    --out build/level-functions/entry_review.tsv
python tools/level_candidate_report.py --inventory build/level-functions/entry_review.tsv
```

The review uses the pinned USA modules, accepted C extents, reviewed call
boundaries, packed direct calls, exports and registered class callbacks.
A call or export with a stack frame and closed return flow can corroborate an
extent. `--ghidra` adds independent contiguous bounds and `--switch-review`
uses the private worklist after checking its committed digest. The review
records interior labels, conflicting entry evidence and unresolved extents.
The shortlist requires a compatible extent at the representative placement.
Use `--include-unresolved` to see additional leads while retaining the
interior-label exclusions. The review leaves the progression denominator
and placement counts unchanged.

Some statically labelled `no_return` entries are dispatchers for pointer-only
case labels rather than separate tiny functions. The
[`level_switch_bodies.py`](../../tools/level_switch_bodies.py) audit accepts a
contiguous full-module Ghidra body only when it starts at a direct-call entry,
ends in `jr $ra` and its delay slot, contains only pointer-labelled static
entries, and has no competing Ghidra function, external direct edge into an
interior block, or overlap with a selected split parent. Any code-only Ghidra
body at the start must agree on the full outer range. The pinned private pass
finds **1,117 placements** comprising **1,784,320 body bytes**. Ninety-eight
relocation-masked groups recur between modules, with 1,539,908 possible
placement-byte savings before data and callgraph checks. Their private
worklist is pinned by [`switch_body_summary.json`](../../config/levels/switch_body_summary.json).
This is function-ownership evidence, not a counted C match.

### Functions cut at their labels

[`level_function_bounds.py`](../../tools/level_function_bounds.py) measures the
same defect from the pinned modules alone, without Ghidra, and records the
result in
[`function_bounds.tsv`](../../config/levels/function_bounds.tsv). The inventory
starts a candidate at every relocated code pointer. The entries of a jump
table and the handler addresses of an exception table are such pointers, so a
function with a `switch` or a handler is cut at its first label. Its last piece
ends with the epilogue of the whole function and looks like a small function
that restores registers it never saved.

The tool separates labels from entries. A computed jump names its table with a
HI16/LO16 pair, and the `sltiu` before it gives the number of cases. The
unwind records name the exception tables. Every other pointer, relocated
`jal`, export, unwind start or code address starts a function. The code reached
from that entry, through the jump tables, gives the end.

At the 22 December 2026 snapshot the table lists **1,854 functions**
(2,735,336 bytes) in the 21 USA modules. **19,565 candidate starts** are labels
inside them. 1,716 functions have at least one jump table; 124 have only
exception handlers; the other 14 have no interior candidate, but code after the
last return of their interval. The table contains the 1,117 contiguous switch
bodies above, with the same ranges. Two checks run before the table is
written: every interior candidate is a label of the function's own tables, and
no branch, jump or call from other code enters the function after its start.

`--check` needs no disc. It also refuses accepted C that covers only part of a
listed function. Seven sources of an earlier snapshot did: six matched the
pieces of the function at `FRONTEND.REL` `0x021240`, one the last piece of the
function at `0x011E30`. The whole function replaces the pieces of the first;
the second is open again.

The inventory itself keeps its candidates, and the shape scenario below keeps
its units: both are pinned inputs of later audits. The progress map uses the
whole functions.

### Words left of removed functions

Between many functions lie short runs such as `addiu sp,sp,32; nop; swc1
f0,252(v1); nop`: one instruction and a zero word per doubleword, no return and
no reference. They are what remains of functions that the linker removed because
nothing uses them.

The SN linker of the ProDG 3.01 tools (`ps2ld` 2.3.7.513) reproduces them with
`-strip-unused`. It removes a multiple of the alignment of the code section,
8 bytes. An unused function of 8n + 4 bytes keeps its last word, the delay slot
of its final return, and the next function is aligned with a zero word. An unused
function of 8n bytes disappears. The kept word loses its relocation, which
explains instructions such as `addiu v0,v0,0`.

Measured on the 20 distinct modules at the 23 December 2026 snapshot:

- **14,653 words in 7,984 runs.** All lie at multiples of 8, behind an
  unconditional return or jump or, once, at the start of the code. No branch,
  call, relocated pointer, jump table, symbol or unwind record refers to them,
  none carries a relocation, and none of the 251,672 LO16 fixups can form one of
  their addresses. The boot `.text` holds 531 more.
- **The other modules keep some of these functions.** Between two functions that
  a pair of modules shares, the last words of the 8n + 4 byte functions and the
  leftover words form the same sequence in both modules. That holds for 14,233 of
  the words. For **5,026** of them, another module still holds the function that
  ends in this word. As a control, 26,024 stretches of code where one module lacks
  a function of the other were compared: this rule gives equal sequences in 20,147,
  a word for every removed function in 10,787, and no word at all in 6,467.
- **Accepted C gives the same words.** For 983 accepted functions that one module
  keeps and another lost, `ps2ld -strip-unused` leaves the retail words in 968
  cases: 644 leftover words, and nothing for 324 functions of 8n bytes. In seven
  other cases the instruction agrees and the source names the field of a
  structure by its own address, so the offset is missing. Six objects of the older
  assembler align their code to 4 bytes and leave nothing. Two functions whose own
  data refers to them stay whole.
- Two other explanations fail. The assembler writes zero, not old buffer contents,
  behind a function: all 42,581 alignment words behind accepted C of 8n + 4 bytes
  are zero. The words are not copies of the function before them: 84% do not occur
  in it.

[`linker_residue.py`](../../tools/linker_residue.py) records the ranges for which
the retail file proves this, all 14,653 words of the 20 modules and, in
179 ranges of the boot, 531 such words and the ends of two functions described
below, and the progress map leaves them out of the code. Without
being told where accepted C lies, the rule selects no byte of the 34,215,660
placement bytes it covers in these modules or of the 449,956 in the boot. The
boot has no relocations, so some of its ranges need a rule of their own:

- **An address in straight-line code.** No call or symbol names the routine at
  `0x01EBDAE8`, but `func_01EBDB10` forms its address with `lui` and `addiu`, and no
  branch or return stands between the two. Such a pair marks the start of a
  function in the boot, as a relocated pair does in a module. That proves the 17
  words (136 bytes) at `0x01EBDA60` in front of the routine. No other range changes.
  The routine itself is [accepted C](../../src/boot/func_01EBDAE8.c) since the same day.
- **Microcode is not a pointer.** Every data word of the boot counts as a possible
  pointer. An instruction word of the VU1 microcode happens to equal the address of
  the pair at `0x01E939B8`. The programs lie between their start and end symbols, so
  their words no longer count.
- **The end of a function in a section aligned to 16 bytes.** The linker then removes
  multiples of 16, so a function of 16n + 12 bytes leaves its last three
  instructions, the return among them, and a zero word. The RAD library has two such
  ends: `div.s f0,f0,f1; jr ra; add.s f0,f0,f6` at `0x01EB0B00` behind `radsin` and
  `mov.s f0,f1; jr ra; nop` at `0x01EB0C88` behind `radfsqrt`. The boot file of Secret
  Agent Clank (`SCUS_976.23`) holds the same library with both functions whole, at the
  same places between the same neighbors: `0x001282B0`, 956 bytes, and `0x001287E8`,
  172 bytes. Both sizes are 16n + 12, and their last 12 bytes are these instructions.
  The function of 192 bytes behind the second one left nothing, and every kept function
  of the group has the same address modulo 16 in both files. The tool does not need the
  other game: it takes such an end only when its first instruction reads one of `$f0` to
  `$f11`. They carry no parameter and no value that a function saves for its caller, so
  the code that set the register is gone. The rule selects these two ends and nothing else in
  the boot and the 21 modules.

Five routines in
[`config/handwritten_asm.tsv`](../../config/handwritten_asm.tsv) had such words
behind them; their rows are 56 bytes shorter.

## Optimistic relocation-masked shape scenario

The separate [`level_shape_scenario.py`](../../tools/level_shape_scenario.py)
audit answers how low the candidate-byte count could go if every body with
the same relocation-masked instructions and fixup descriptors shared a code
shape. It rehashes every static, selected split and reviewed switch body
directly from the pinned private ISO. A parent or switch case label is removed
before its disjoint replacement is added. Of **35,015,424** retained
candidate-interval bytes, **33,594,892** are represented by 103,037 body
units; the other **1,420,532** stay unique.

The 103,037 units yield **9,388 masked shapes**. Keeping as many instances of
each shape as the maximum present in any one module gives an optimistic
**5,756,360-byte scenario**. Counting only one instance per masked shape would
give **5,637,892 bytes**, but 337 shapes repeat within a module, so that lower
figure may collapse distinct placements. Using raw bytes instead of masked
relocations gives 31,627,388 bytes under the same maximum-per-module rule.
These are alternative *shape-counting assumptions*, not bounds that prove
source equivalence. Matching masked code can still refer to different data,
contain uncertain boundaries or require distinct C definitions. The
[`shape_scenario_summary.json`](../../config/levels/shape_scenario_summary.json)
is deliberately separate from the conditional structural review and from
qualified C progress; none supplies a ByteMatch denominator yet.

The provisional ByteMatch report nevertheless divides by the 5,756,360-byte
scenario, so its numerator must use the same rule.
[`level_accepted_shapes.py`](../../tools/level_accepted_shapes.py) rehashes every
accepted level-body placement in the 20 measured modules with the same
relocation mask and credits each masked shape once, at its largest accepted
multiplicity in one module:
[`accepted_shape_summary.json`](../../config/levels/accepted_shape_summary.json)
records, at the 27 November 2026 snapshot, **1,225,640 bytes in 8,140 shape
units** for 79,425 accepted placements (the 3,346 accepted `LEVEL_21.REL`
placements repeat `LEVEL_15.REL`). Counting by source gives far more, because
the address-variant copies of one function in several levels are separate
sources: on 11 November 2026, the then 49,491 placements gave 694,544 shape
bytes but 5,586,376 bytes by source.
The same pass counts **11,499 candidate shape units** under the maximum-per-module
rule; the report uses them, with the 1,315 candidate boot code intervals, as its
provisional candidate-function counts. Fifty-seven accepted shapes (16,360 bytes)
do not coincide with a candidate unit because their accepted boundaries differ;
they are still counted once each.

## Repeated shapes with code context and data anchors

The [context-translation audit](../../tools/level_context_translation.py)
examines functions whose masked instruction shape recurs within a level. It
replaces reviewed split parents with their segments and contiguous switch
bodies with one function unit, preserving exact-hash gap markers for unselected
bytes, then compares a candidate's immediate preceding and
following code shapes across modules. A context must occur once per module.
Static bodies normally need the code-only Ghidra boundary. When that pass
has no function at a direct-call entry, the audit also accepts a matching
full-module Ghidra body; a contradictory code-only function still rejects the
candidate. It also admits called `nonzero_tail` bodies when full-module Ghidra
confirms the precise body, leaving their trailing bytes separate. This
hash-pinned second path admits 2,144 candidate placements
(356,256 body bytes) across the retained modules before data and call checks.
Split segments and switch bodies inherit their separate code-flow and
full-module Ghidra reviews. Both
placements need
the same local-call shape; every external local callee must already have an
accepted placement in both modules or be independently paired in the same
context graph. A placement pair is admitted only after all of its callee pairs
close, so a caller cannot borrow a callee from a different level. Data targets
encoded as local HI/LO pairs into code are treated as function dependencies:
both halves must lie inside the body, the target must be a reviewed function
entry, and the final global component must contain both target placements.
Other HI/LO pairs are checked as data targets. An exact 64-byte window may be
unique after the target or centered on it. A short zero run can be identified
by its unique matching nonzero flanks and the target's offset inside it. When
the following bytes differ, one uniquely mapped reference within the same
short run can also fix the target's offset if at least two independent accepted
families support that reference. For larger zero regions, two distinct
accepted-family references within 1 KiB
must uniquely map with the same shift, use at least two independent families,
and have only zero bytes between each reference and the target in both modules.
Otherwise, a target needs an unambiguous accepted-family reference or matching
shifts bracketed within 64 KiB by two independent accepted families.
For 38 retained sites, the loader's HI16 lookup crosses a function boundary;
the audit uses a local `lui`/delay-slot `addiu` pair only when both sites carry
the expected relocations, the register matches, and the local low immediate
equals the low immediate selected by the packed loader stream.

Using levels 01, 16 and 08 as independent references across the **19 retained
numbered levels**, the callgraph closes 5,919 provisional context families.
The global union rejects 138 that would connect two distinct placements from
the same module. Removing those links can invalidate callers: five further
passes remove 1,959 caller placements and 150 families whose callees no longer
share a final component. The result is **5,631 conditional families**, of
which 62 include reviewed switch bodies, spanning **18,604,584 bytes by
placement**. Independent audits find no remaining same-module collision or
uncovered local callee or code pointer. Of 96,341 context/data candidate pairs, 62,676
initially close in the callgraph; 31,430 of those
need a paired callee first. The data
window cache is keyed by module as well as address, so reused offsets in
different levels cannot share a signature accidentally. Unioning these links
with exact and previously accepted structural groups avoids double counting.
It adds **6,614,624 bytes of candidate savings** and reduces the conditional
scenario from 23,471,984 to **16,857,360 bytes**. These links remain
conditional until shared source and the full denominator are qualified.
The private worklist and pinned ISO/Ghidra exports allow the pairings to be
reproduced. Code context and data anchors still do not establish shared C
source for every placement; this is not a qualified denominator.

## Site-paired code-role review

The [role-graph audit](../../tools/level_role_graph.py) tests a broader form of
structural sharing across the 20 retained modules. The 13 reference modules
listed in the summary reproduce the same candidate savings as a private run
using all 20, while reducing the cost of regeneration. Each proposed pair has
the same relocation-masked
body and an independently reviewed boundary. Its data targets require the
previously accepted data witnesses; internal J/JAL targets must have identical
body-relative offsets, and external code-relocation sites must correspond.
Matched callees of the same body shape close recursively, including mutually
dependent pairs. A callee with different code may occupy the same **call
role** only when both boundaries are reviewed. Noncontiguous called roles need
matching relative ranges and agreement between code-only and full-module
Ghidra exports. Code pointers into an unresolved static interval must identify
the same offset within a parent of the same masked shape.

A global union rejects 473 pairs that would join two placements from one
module. It then removes 11 pairs with ambiguous code-role mappings and 1,048
callers whose dependencies lose their final component over seven rounds. The
remaining **141,319 site-paired leads** add **6,768,700 bytes** of conditional
candidate savings beyond the stricter context audit, yielding a
**10,088,660-byte role-mapped scenario**. An independent private audit rehashes
24,781 participating placements from the pinned modules and checks their data,
code edges, roles and final union. The generated private worklist and public
summary retain the input hashes for reproduction.

These are normalized machine-code relationships, not proof that variant
callees have the same source. The game-wide function catalogue, source
equivalence and C gates remain incomplete. Neither this scenario nor the
5,756,360-byte optimistic shape scenario is a qualified ByteMatch denominator
or percentage.

## Cross-module function identification

The USA census compared 97,872 non-overlapping function placements from
accepted C ranges and the stronger static boundaries in all 21 pinned RELs.
This includes the frontend and multiplayer lobby. The two files
`LEVEL_15.REL` and `LEVEL_21.REL` have identical code intervals, giving 20
distinct code images. Retain the module name when recording an address. Count
both placements when the question is module coverage and count the image
once when the question is code diversity.

Use the [packed relocation decoder](../../tools/rel.py) and the
[function inventory](../../tools/level_function_inventory.py) to compare
source ownership, exact bytes and relocation-masked bodies at independently
bounded entries. A masked body retains the relocation kinds, named imports
and addends. A proposed name transfer needs evidence about the local callees
and data that the relocation fields refer to. The census retained these
evidence types alongside class/role labels and reviewed source-role families.

| Observation | Result on the pinned USA input |
| --- | ---: |
| Accepted C sources with one placement per module in at least 18 RELs | 314 |
| Of those sources, present in all 21 RELs | 92 |
| Relocation-masked shapes with one placement per module in at least 18 RELs | 1,857 |
| Names, accepted sources or reviewed families found in two to four modules without a wider peer in the checked evidence | 910 groups |
| Bounded placements without an observed cross-module peer | 2,039 |

Groups in different evidence categories can describe the same placement.
The absence of a peer is based on the comparisons above. A body with
another compilation form or a missing boundary can evade the comparison.
The initial inventory mismatch between identical code images accounted for
28 apparent singletons in `LEVEL_21`; those entries were removed from the
single-module result.

`LookupTableStringByKey` and `PlayIndexedGlobalSound` each have one placement
in all 21 RELs. Their bodies agree with their accepted source forms and
relocation-masked shapes. In `FRONTEND.REL` the helpers start at `0x01F778`
and `0x0145C8`; in `LEVEL_20.REL` they start at `0x0E2118` and `0x08F6B0`.
The sound helper indexes the global sound table and takes the path through
`GLOBALWAD_FindGlobalSound` and `SND_Play`. Class-specific examples at the
other end of the coverage range are `BasicAnimated::Update` (four modules),
`ArenaController::Update` (three) and `AirRaceBarrier::Update` (two).

### Class descriptors and callback evidence

In the USA numbered levels with a class registry, each eight-byte row
contains the CRC32 of the uppercased ASCII class name and a relocated
descriptor pointer. The descriptor points to the original class string.
In `LEVEL_01.REL` the registry at `0x21A820` has 155 matching keys. The
loader at `0x12AC08` reads the table and count and binds the descriptor and
callbacks to the runtime class record. All 151 PSP-to-PS2 update pointer
anchors checked for this level agree.

| Descriptor field | Runtime evidence in LEVEL_01 |
| --- | --- |
| `+0x04` | Copied to runtime field `+0x14`. The call at `0x07D394` invokes activation with the instance and branches on its result. |
| `+0x08` | Copied to `+0x18`. The call at `0x07C6A8` precedes decrementing the active count and clearing the active bit. |
| `+0x0C` | Copied to `+0x1C`. The call at `0x07DBA0` updates an active instance and passes the frame delta. |
| `+0x30` | A second pass after the binding loop calls this optional setup callback at `0x12A93C`. |

These checks recover 2,252 verified records in the 19 numbered level
registries, plus two in the multiplayer lobby `LEVEL_20`: 2,254 records and
605 distinct class names, listed with their callback entry points in
[`config/levels/class_callbacks.tsv`](../../config/levels/class_callbacks.tsv).
The frontend has none. In `LEVEL_16`, the binder's count includes a record at
`0x1D0638` whose key differs from the CRC computed from its descriptor name.
Keep that record unlabelled. For a worked example, the `Acidbomb` descriptor at `0x21AE00` in
level 01 supplies entry points at `0x1366F0`, `0x136708`, `0x136740` and
`0x137C80` in the role order above.

### Transfers and call-based review

- Start with a relocation-masked family that has one entry per module.
  Keep the called import's exact symbol, call kind and body-relative offset.
  Compare the arguments and return handling against an accepted body.
  This produced 399 recurrent unnamed families with named imports. A
  reviewed subset gave 21 names at 429 placements. Examples include the
  32-bit asynchronous seek wrapper and `eh_get_static_context`. The latter
  uses the same lazy exception-state initialization as
  [the RAC2 implementation](https://github.com/OpenRAC/rac2-decomp/blob/master/src/core/00120390.c#L46-L60).
- When one name is already known, require the relocated body shape and the
  accepted source form to agree with the named placement. The source review
  normalizes placeholder addresses while preserving identity, constants
  and named callees. It identified 195 placements, of which 192 passed the
  Ghidra import checks. Level 21 accounted for 148 of those.
- For functions without named imports, look for a named local callee at
  the same body-relative call site. Three or more agreeing modules and no
  conflicting known names gave 528 sites in 217 candidate families.
  Inspect more than one edge when possible, then trace the data and the
  caller's result.
- Within a level, look for the same anonymous callee invoked by several
  classes in the same phase. Shared helpers include
  `FixupLevelSoundAsset` (17 modules) and `RemovePackedChainNode` (19).
  They have independent source and caller evidence.

### UI state and text keys

Ten message setup families have one placement in each of the 21 RELs.
Each calls a shared setup helper and resolves three fixed keys into three
adjacent words. It writes a control byte at offset `+0x10` relative to the
first word and passes step `0x18` to the state setter. In `FRONTEND.REL`,
the text slots start at `0x30480`; the setter at `0x22988` stores the step
at object offset `+0x08`, writes 2 at `+0x0C`, and sets its byte at
`+0x10`. The consumer at `0x17228` tests the shared byte to decide whether
to call a guard, then forwards the three text pointers.

The frontend initializer at `0x01FFC0` supplies `HUD/LOCALDAT.BIN` to the
localization loader. On the pinned USA disc the file starts with
`LOC_DATA`; `LTOC` is at `0x34`. The TOC at `0x38` contains five
little-endian triples. They give a section start, byte length, and the
section-relative boundary before auxiliary data. The first section starts
at `0x74`. Each section begins with 2,132 twelve-byte `TDEF` records.
Read the selector and string offset after each tag. The string offset is
relative to the section start. Check that the pointer and the NUL
terminator both fall in the section's text region.

| Primary lookup key | Observed role |
| --- | --- |
| `0x0A59`, `0x0A5A`, `0x0A5E` | Create, format, and overwrite confirmation prompts. |
| `0x0A6C`, `0x0A80` | Memory card check and autosave opt-in. |
| `0x0A81` or `0x0A7E` | Continue without saving, with a separate missing-card case. |
| `0x0A83` through `0x0A87` | Autosave failure, failed save retry, cancel confirmation, create retry, and format retry. |
| `0x0A88`, `0x0A89`, `0x0A8A` | Insufficient space, corrupt-save deletion, and deletion retry. |

The [front-end state machine](../../src/levels/frontend/FRONTEND_019860.c) at `0x019860` drives the boot checks and the save-game dialogs with these keys. `0x0A54` is the autosave notice shown once on the first visit. `0x032D` reports a missing controller in port 1. `0x0A6C`, `0x0A56`, `0x0A55` and `0x0A8D` are the boot card check, its no-card and insufficient-space prompts and its card error. `0x02F4` is the title-screen prompt, and `0x024F` confirms a new game from the main menu. The new-game save path uses `0x0A19`, `0x0A1A`, `0x0A1B`, `0x0A1C` and `0x06E6`. In the USA PS2 file, `0x0A19`, `0x0A1A`, `0x0A1C` and `0x06E6` still carry the handheld version's storage wording. The format, create-save, formatting, creating and not-enough-space prompts of that path are English strings kept in the module itself rather than localization keys.

The routine at frontend offset `0x186C0` formats the insufficient-space
message with two numeric arguments. The one at `0x17DF8` chooses between
the two continue-without-saving keys and publishes its format buffer.
The frontend's `0x0A80` routine at `0x17C68` and the level variant at
`LEVEL_01:0x0C7C40` prepare the same key triple. The level variant also
calls an indexed callback helper with index 11. In both bodies, the local code leaves the shared guard byte untouched. These are descriptive roles derived from the
text IDs and code.

To find callers, follow local call relocations into the text lookup. Check
the immediate argument in the call's delay slot, immediately before the
call, or in the delay slot of a uniquely identified incoming branch.
Resolve the paired HI16/LO16 relocations to follow the returned text
pointers into state. This found 3,801 direct references to 196 distinct
keys. The review queue contained 637 accepted caller placements without
catalogue names, in 70 relocation-masked shapes.

### Ghidra annotation and boundary controls

Import a hash-pinned full REL at base zero with the R5900 language. Check
the entry and both endpoints before creating an alias. Create a label in
the function's own namespace and check that the primary function symbol
retains its identity and name. A dry run and a repeated import expose
collisions, boundary mismatches and duplicate handling. Before accepting
noncontiguous bodies, inspect every hole. In this census 20 initially
deferred callbacks had matching endpoints and 33 omitted NOP words.
Each was skipped after an unconditional branch and its delay slot, with
no direct control-flow target or relocated pointer into the hole.
Retain the disjoint ranges and attach the alias at the verified entry.

The private Ghidra project recorded 7,636 alias labels across the 21 RELs.
This includes multiple labels at the same address where a role-based alias
refines a key-based name. The counts in this section record identification
evidence on the pinned USA input. C acceptance and matching progress
continue to use the project's existing gates.
