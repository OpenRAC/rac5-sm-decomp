# Docs

Every doc of this repository, by folder. New here? Read [building.md](build/building.md), then
[CONTRIBUTING.md](../CONTRIBUTING.md) and the [roadmap](contributing/roadmap.md).

## build/: the programs and their assembly rebuilds

| Doc | What it covers |
|---|---|
| [building.md](build/building.md) | The programs, setup, the checks and the gates |
| [data-in-c.md](build/data-in-c.md) | Initialised data, disc-derived includes and the byte comparison |
| [assembly-status.md](build/assembly-status.md) | Assembly reconstruction status |
| [frontend-assembly.md](build/frontend-assembly.md) | The FRONTEND.REL assembly interval |
| [level-01-assembly.md](build/level-01-assembly.md) | The LEVEL_01.REL assembly interval |
| [snr2-assembly-intervals.md](build/snr2-assembly-intervals.md) | Candidate assembly intervals across all SNR2 modules |
| [rel-format.md](build/rel-format.md) | Measured SNR2 module metadata |
| [relocated-image.md](build/relocated-image.md) | The local SNR2 relocated-image baseline |
| [dvp-overlays.md](build/dvp-overlays.md) | Boot VU overlays and exact ELF packaging |
| [boot-symbols.md](build/boot-symbols.md) | The boot's `.sndata` symbols |

## gates/: what counts as a match

| Doc | What it covers |
|---|---|
| [boot-trial-gate.md](gates/boot-trial-gate.md) | The reproducible boot C trial gate |
| [boot-match-scope.md](gates/boot-match-scope.md) | Accepted boot C placements |
| [boot-promotion.md](gates/boot-promotion.md) | The boot C promotion protocol |
| [boot-c-witness.md](gates/boot-c-witness.md) | The provisional whole-boot C replacement witness |
| [level-program-gate.md](gates/level-program-gate.md) | The first complete SNR2 program gates |
| [level-c-witness.md](gates/level-c-witness.md) | Shared level and front end C witnesses |

## compiler/: the compiler

| Doc | What it covers |
|---|---|
| [compiler-status.md](compiler/compiler-status.md) | Compiler evidence and a limited boot-only profile |
| [compiler-witnesses.md](compiler/compiler-witnesses.md) | Provisional C compiler witnesses for the boot |
| [compiler-loop-trial.md](compiler/compiler-loop-trial.md) | The short-loop compiler trial |

## contributing/: plan and blockers

| Doc | What it covers |
|---|---|
| [roadmap.md](contributing/roadmap.md) | Where the work stands and what is open |
| [matching-blockers.md](contributing/matching-blockers.md) | Current blocker diagnoses, remedies and reopening conditions |
| [matching-blockers-findings.md](contributing/matching-blockers-findings.md) | Dated measurements, controls and retained attempts |
| [permuter.md](contributing/permuter.md) | Bounded natural-C search with the shared OpenRAC wrapper |
| [ghidra-structure-recovery.md](contributing/ghidra-structure-recovery.md) | Private structure proposals from known types with pinned Ghidra tasks |

## research/

| Doc | What it covers |
|---|---|
| [level-data-tables.md](research/level-data-tables.md) | Gadget records, attack damage and armour defence tables |
| [level-loading.md](research/level-loading.md) | The USA loader, runtime addresses and where to inspect a module in PCSX2 |
| [ps2fio-contracts.md](research/ps2fio-contracts.md) | Measured boot driver lookup behavior and its unresolved argument type |
| [level-function-inventory.md](research/level-function-inventory.md) | SNR2 function boundaries and the shared-code audit |
| [multiworld-crosscheck.md](research/multiworld-crosscheck.md) | Cross-check against the public address map |

## Tools

| Tool | Purpose |
|---|---|
| `tools/disc.py` | Inspect, verify and extract the pinned USA disc |
| `tools/elf.py` | Report the PS2 ELF metadata without publishing executable bytes |
| `tools/rel.py` | The SNR2 level modules: inspect them and regenerate the metadata catalogues |
| `tools/rac5_permuter_backend.py` | Isolated pinned compilation, placement and import checks for source search |
| `tools/candidate_regression_guard.py` | Preserve previously passing properties during measured refinement |
| `tools/ghidra_structure_recovery/run.py` | Run pinned structure recovery in a new private project |
| `tools/boot_symbols.py` | The boot's embedded SNR2 symbol table and code-label bounds |
| `tools/relocate.py` | Reconstruct a module at a measured load base (private baseline) |
| `tools/boot_assembly.py` | Rebuild the boot `.text` and the file-backed load image |
| `tools/snr2_assembly.py` | Rebuild the candidate code interval of every level placement |
| `tools/boot_trial_gate.py` | The pinned complete-boot C gate |
| `tools/compiler/build_gnu_ee.sh` | Rebuild the GNU EE tools of the gates from public sources and the published patches ([getting the tools](contributing/toolchain.md)) |
| `tools/tool_pins.py` | Tool identity checks of the gates, and their `--unpinned-tools` mode |
| `tools/level_program_gate.py` | The complete SNR2 program gate for the frontend and level 01 |
| `tools/level_c_gate.py` | The shared-level, frontend and level-body C gate |
| `tools/carry.py`, `tools/pal_*_gate.py` | Place the sources in the European release and rebuild its programs ([the two releases](build/versions.md)) |
| `tools/level_source_layout.py` | Check or restore the layout of `src/levels/` (module directories, original source file folders); name boot twin sources |
| `tools/level_function_names.py` | Boot twin names and original source files of level code (`config/levels/function_names.tsv`, `source_files.tsv`) |
| `tools/level_class_callbacks.py` | Class names and callback roles from the level class registries (`config/levels/class_callbacks.tsv`) |
| `tools/lookup_address.py` | Names, extents and compiled ownership for a USA boot address or module offset |
| `tools/boot_zero_padding.py` | The zero alignment padding of the boot `.text`, left out of the counted code (`config/boot/zero_padding.tsv` at the end of the label intervals, `config/boot/interior_alignment.tsv` behind accepted bodies inside them) |
| `tools/linker_residue.py` | The last words of functions that the linker removed, left out of the counted code (`config/levels/linker_residue.tsv`, `config/boot/linker_residue.tsv`) |
| `tools/level_function_bounds.py` | Whole level functions that the inventory cuts at switch labels and exception handlers, `config/levels/function_bounds.tsv` |
| `tools/level_accepted_shapes.py` | Accepted level C by masked shape, and the per-shape map `config/levels/shape_units.tsv` |
| `tools/fakematch.py` | The marks of code that matches but is probably not what the authors wrote, `config/fakematch.tsv` ([rule](../AGENTS.md#seven-working-rules)) |
| `tools/handwritten_asm.py` | The table of original assembly, `config/handwritten_asm.tsv`: finished code that is not C |
| `tools/data_places.py`, `tools/data_in_c.py` | Locate initialised data and verify its C declarations ([data in C](build/data-in-c.md)) |
| `tools/gen_progress_report.py` | The objdiff v2 report ByteMatch reads, with code units and a data unit per program |
| `tools/progress_status.py` | The scoped progress snapshot and its summary table |
| `tools/bytematch_estimate.py` | The labelled ByteMatch estimate |
| `tools/check_repository.py` | The pre-commit check: no game data, build output or toolchain in Git (CI runs it) |

## The progress snapshot

This is a **scoped** snapshot, not a game-wide percentage: the boot scope is
measured, the frontend and level scopes are candidate code intervals, and the
level denominator is an optimistic deduplication scenario.
[`progress/README.md`](../progress/README.md) explains every count, and
[`docs/contributing/roadmap.md`](contributing/roadmap.md) lists what is still open: the marked
functions, most names, a reviewed function catalogue, the original compiler
and runtime behavior.
The Functions badge counts candidate functions (the candidate boot code
intervals and the relocation-masked level shape units), not a reviewed
game-wide function catalogue. The [European gates](build/versions.md) measure
PAL separately from USA.
