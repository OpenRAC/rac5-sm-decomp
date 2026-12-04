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

Three modules have this pre-constructor, byte-for-byte memory comparison.
The synthetic relocation sweep covers all 21 USA modules. Constructor effects,
later gameplay behavior and Europe need their own observations. Some named
imports need boot or module symbols that are available only in the relevant
runtime context.
