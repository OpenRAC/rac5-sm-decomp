# How the USA PS2 boot loads an SNR2 level

The USA boot executable loads the front end and numbered levels from
`LVL/*.REL`. The table follows the loader path recovered from the pinned
`SCUS_976.15`. Boot addresses are fixed for this executable. A module offset
becomes an EE memory address only after adding the base observed in the run.

| Stage | What to inspect | Evidence |
| --- | --- | --- |
| Load | `MODULE_LoadModule__FPCc` at `0x01E8F218` loads the selected REL and passes a 128-byte-aligned base to `snDllLoaded`. | [Loader format notes](../build/rel-format.md#packed-local-fixups-and-the-boot-loader) |
| Prepare | `snDllLoaded` at `0x01E9BB58` validates the module header and adjusts its pointer fields to memory addresses. | [Loader format notes](../build/rel-format.md#packed-local-fixups-and-the-boot-loader) |
| Relocate | The routine at `0x01E9B5A8` applies the packed local fixups first and the named relocations second. For HI16, the stream order determines the following LO16 partner. | [Packed fixups](../build/rel-format.md#packed-local-fixups-and-the-boot-loader) |
| Pause before initialization | At `0x01E9BBA4`, relocation has finished and the module constructor call is still ahead. The `s2` register held the current module base in the measured sessions. | [Paused-memory evidence](../build/relocated-image.md#what-was-verified) |
| Identify the module entry | Read the `lib_main__FiPPc` offset for the module in the export table and add the measured base. The front end and level 01 checks recovered this address independently of the loader pointer fields. | [Module exports](../../config/levels/exports.tsv) · [Measured addresses](../build/rel-format.md#packed-local-fixups-and-the-boot-loader) |

## Find the source for an address

```sh
python tools/lookup_address.py 0x01E9BB58
python tools/lookup_address.py LEVEL_21:0x0ED5E8
python tools/lookup_address.py ps2fio_get_handle
```

The lookup uses the tracked tables and needs no disc. For a live EE address
inside a module, subtract its current base before querying. The output shows
the compiled placement separately from naming evidence. For example, the
named `WAD_OffsetsToPointers` function at `LEVEL_21:0x0ED5E8` is 284 bytes.
The accepted C file at that address supplies a range of 512 bytes containing
two functions. A linker alias gives a useful name even where the lookup has
no C owner.

## Compare a load locally

1. Use the pinned USA image and set a PCSX2 execution breakpoint at
   `0x01E9BBA4`.
2. Load the front end or the intended level, record the base from `s2` and
   verify that the module header at that base belongs to the expected file.
   The loader can hit this breakpoint for more than one module.
3. Use `tools/relocate.py` with that base and compare the complete private
   result to EE memory before continuing past its constructor. Keep both
   outputs under ignored local storage.

Four modules have this pre-constructor, byte-for-byte memory comparison.
The synthetic relocation sweep covers all 21 USA modules. Constructor effects,
later gameplay behavior and Europe need their own observations. Some named
imports need boot or module symbols that are available only in the relevant
runtime context.

## Follow a new game into Pokitaru

Use the USA disc (game CRC `8661F7BA`). Start at the title screen, choose
**New Game** and follow the transition into Pokitaru (`LEVEL_01.REL`). Use the
EE debugger to distinguish these milestones:

1. **Relocation returned.** Break at `0x01E9BBA4`. Identify the module at
   the address in `s2` and record the base and the relocation result in `v0`.
   Use the comparison above for the file-backed bytes at this point.
2. **The loader returned.** For the same load, break at `0x01E8F330`, the
   return site of the call to `snDllLoaded` in `MODULE_LoadModule__FPCc`.
   A zero result in `v0` means the loader succeeded. To verify that the
   optional constructor actually ran, also break at its indirect call
   (`0x01E9BC78`) and at its return site (`0x01E9BC80`).
3. **Player input reached gameplay.** Continue past the opening cutscene.
   Record the first observed response to a movement or jump input. For an
   exact first responsive frame, replay the same inputs with frame advance
   around the handoff and record the frame in that replay.

Record the emulator and BIOS versions alongside the checkpoints. Keep save
states, input recordings and memory dumps local. A failed checkpoint narrows
the investigation to relocation, module initialization or the handoff to
gameplay.

On 7 December 2026, a retail USA **New Game** run in PCSX2 2.8.2 with
OpenPS2BIOS 0.5 stopped at the relocation checkpoint with `LEVEL_01.REL`
at `0x00D4B380` and a zero relocation result. The constructor call at
`0x01E9BC78` targeted `0x00F35460`, which agrees with the relocated header
entry. Execution reached the constructor return site at `0x01E9BC80` and
`snDllLoaded` returned zero to `0x01E8F330`. After resuming, Ratchet moved
on the beach and the HUD showed 59/60 ammo. The exact first responsive
frame was not measured. The Memory Card was busy at the relocation
checkpoint, so PCSX2 declined the save state and this run did not repeat
the earlier byte-for-byte memory comparison.

For a new-game capture, disable both emulated memory card slots before
booting the USA disc. Open the EE debugger and confirm the execution
breakpoint at `0x01E9BBA4` is enabled. Save an emulator state while paused
at each intended load, then resume execution. The 9 December run captured
the frontend, Pokitaru and Ryllus in separate states before their
constructors. All three [full memory comparisons](../build/relocated-image.md#what-was-verified)
were exact.
