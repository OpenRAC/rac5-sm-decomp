# Accepted boot C placements

`MEMCARD_Busy__Fv` at `0x01E627C0`–`0x01E627D0` was the first narrowly accepted
C match for the pinned USA PS2 boot `SCUS_976.15`. It has one known boot
placement. The reviewed linked symbol is 16 bytes, ends with `jr $ra` and its
delay slot inside that extent, has no trailing alignment bytes, and has no
direct branch or jump target into its interval.

The further boot bodies were promoted the same way under the
[promotion protocol](boot-promotion.md): each was reviewed for its complete
retail boundary, symbol mangling, callers, callees and behaviour, then moved
from `nonmatching/boot/` to `src/boot/`, added to the enumerated accepted set,
and requalified by the complete private gate at the final commit. The accepted
scope is therefore **1,687 boot placements covering 475,304 boot `.text` bytes**,
listed in `tools/boot_c_campaign.py` and pinned by
`config/boot/compiler_trial.json`. Each accepted source supplies its whole owned
range: one catalogued body per owner and a normal return. A reviewed body may
be followed by one linker-generated zero word to align the next owner; that
word is checked against retail and receives no C credit. No accepted byte comes
from the retained assembly baseline. This is a
reviewed placement set, not a complete retail function catalogue.

The project qualifies the [hash-pinned compiler trial](../../config/boot/compiler_trial.json)
**for these reviewed boot placements only**. Its independently authored C compiles to the
pinned object without byte rewriting. The initial qualification recompiled 17 objects
covering 20 C witnesses, including distinct conditional, call, copy and
short-loop shapes. The expanded campaign is documented in
[boot-trial-gate.md](boot-trial-gate.md); it does not expand acceptance. The linker
replaces the candidate interval in the complete private boot assembly.
`tools/boot_trial_gate.py` requires the reconstructed `.text` to match all
498,900 retail bytes and the raw file-backed `PT_LOAD` to match all 809,872
bytes, with identical entry, complete program header and BSS location/size.
The non-code loaded sections still originate from the user's hash-pinned
retail executable. A source-slice comparison alone cannot pass this gate.

The [ELF packaging tool](../../tools/boot_elf_pack.py) now takes the C-linked
`PT_LOAD`, independently regenerates the 31 non-loaded `.DVP` sections and
tables from public metadata, and emits the header, `.reginfo`, section names
and section headers from a numeric [layout catalogue](../../config/boot/elf_layout.json).
The resulting **856,120-byte ELF matches the entire pinned file** by SHA-256.
The direct SN-linker output still has a different section layout; the
packaging step repairs that difference without copying the retail ELF file.
The non-code **loaded** sections are still derived from the user's pinned
retail executable, so this is not a wholly source-derived game build.

The full-file equality also gives the same measured executable CRC,
`8661F7BA`, for this pinned boot, although the packaged ELF has not been run through full
gameplay. The earlier isolated smoke test used a stripped, different-CRC
candidate and reached the frontend's `SNR2` header. The original compiler
executable and all level compiler profiles remain unidentified.

The gate writes a private `build/boot-trial-gate/report.json` only after every
check succeeds, with `counted_matches: 1687`, `counted_bytes: 475304`, and
`accepted_functions` listing the 1,687 accepted retail symbols. It initializes the
report as `incomplete` with zero matches before checking anything. This report is
evidence for the accepted boot placements; the ByteMatch report remains an
optimistic candidate-code estimate, not a qualified game-wide percentage. If a source, compiler, linker, boundary or boot
input changes, rerun the full gate, including ELF packaging. If it fails,
remove the counted claim and
repair the source or move it back to `nonmatching/` until it passes again.

Original assembly is outside this scope. The ByteMatch report counts the units of
[`config/handwritten_asm.tsv`](../../config/handwritten_asm.tsv) as finished code in a
category of their own; the placements and bytes above are C alone.

Further promotions require their own placement and boundary review, and the
[promotion audit](boot-promotion.md) shortlist is a review queue rather than
acceptance. Exact bytes in the current multi-object witness are a useful
starting point, but do not automatically accept other C bodies. Inline assembly
and fixed-register experiments are not C evidence and remain outside the public
C campaign. There are two exceptions: the reviewed EE helpers, and the marked
sites of [working rule 6](../../AGENTS.md#seven-working-rules).

**The reviewed EE helpers.** The project owner took the
rule from OpenRAC/rac1-decomp and OpenRAC/rac2-decomp on 23 December 2026, and
later that day also from OpenRAC/rac3-decomp. These projects keep small
inline-assembly helpers in shared headers (`include/common.h` in RAC1 and RAC2,
`include/cpu.h` and `include/vu0.h` in RAC3); their functions call them and hold
no assembly themselves. Here the helpers are in two headers. A new boot helper
therefore changes no pin of the level sources.

| Helper | Operation | Origin |
| --- | --- | --- |
| [`ee_helpers.h`](../../src/levels/shared/ee_helpers.h), all sources | | |
| `CpuSync()` | one `sync` | RAC1, RAC2 and RAC3, under the same name |
| `qpack()` | a 128-bit DMA tag packed from words, six instructions | none; an addition of the same kind |
| [`ee_boot_helpers.h`](../../src/boot/ee_boot_helpers.h), boot sources | | |
| `CpuSyncP()` | one `sync.p` | RAC1 and RAC3 |
| `CpuEnableInt()` | one `ei` | RAC1, RAC2 and RAC3 |
| `CpuGetGp()` | a copy of `$gp` | RAC3 |
| `CpuGp()` | `$gp` itself, for a plain store | RAC3 |
| `CpuSwapGp()` | sets `$gp` and returns the value before, two moves | RAC3 |
| `CpuStoreGp()` | a store of `$gp` that may write any memory | RAC3 |
| `CpuLoadGp()` | sets `$gp` from memory and returns the value before | RAC3 |
| `CpuSetGp()` | sets `$gp` | RAC3 |
| `plzcw_asm()` | `plzcw` on a 32-bit register | RAC3 |
| `CpuGetCount()` | the cycle counter of the processor, one `mfc0` | RAC3 |

The headers name the commit of the origin and the retail functions that show
each operation.

A body that calls a helper is accepted under the same conditions as any other:
its own object supplies the complete range and every byte equals retail. The
helper earns nothing by itself. Three checks keep the exception to these two
files. `tools/check_repository.py` compares each header with its reviewed text and
refuses inline assembly in every other header, exact copies
included. Each source includes the header with its SHA-256, so the digest of
the source covers the helpers. After preprocessing, the gates accept each
complete, unchanged header once.

**Marked sites.** Code that matches retail but is probably not what the authors wrote
is accepted as a last resort. It counts as matched C, carries
`/* FAKEMATCH: <what it does and why> */` at every site and stands in
[`config/fakematch.tsv`](../../config/fakematch.tsv). The project owner took this rule
from the same three projects on 23 December 2026 ([order of the
forms](../../AGENTS.md#seven-working-rules)). The table names the kind of each site:

| Kind | Code | Checked by the policy |
| --- | --- | --- |
| `ordinary` | C that only steers the compiler | no; the mark and the table must agree |
| `register` | a local variable bound to one register | yes |
| `barrier` | an assembly statement without an instruction | yes |
| `assembly` | a block of instructions inside a C function | yes |

`tools/c_source_policy.py` decides about the last three, for the repository check and for
both gates. It accepts one statement when

- it stands inside a function of the source, not at file scope, in a macro or in a header,
- exactly one mark with a reason stands directly in front of it or behind it on its line,
- the table lists this file with this kind and reason, and
- an assembly block holds instructions only: no label, no raw word, no directive except
  the `.set` modes for reordering, macros and `$at`; and no return, no call and no branch
  that leaves the block. A branch names a distance that ends inside the block (`.+16`).

An external function whose body is nothing but assembly stays refused. A
`static __inline__` function of the source may be one marked operation, but a call of it
does not make the function around it C. The one exception is a single marked statement of
exactly one instruction: the hooks of the debugger library (`snNotifyDebugger`,
`snAllBreaksOut`, `snAllBreaksIn`) are one `nop` and the return that the compiler writes.

Preprocessing removes the comments, so a gate never looks for a mark in the preprocessed
text. It first checks the source itself. Beside the helper headers, the preprocessed text may
then hold only the statements that were accepted there, with the same tokens and in the same
order. A macro that adds, changes or repeats assembly therefore stops the gate before the
compiler runs. A source without a row in the table is treated as before: every assembly
statement, register variable and barrier is refused.
