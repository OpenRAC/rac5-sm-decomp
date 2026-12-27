# Where the work stands and what is open

Every function of the USA release has its finished code since 23 December 2026: C that
gives the retail bytes or, for a few, original assembly. The
[progress snapshot](../../progress/README.md) has the counts and says what each one covers.

## What is done

1. **The input is qualified.** The complete ISO has the declared ISO9660 length and
   matches a public catalogue SHA-1. Its boot ELF is pinned in `config/target.json`.
   Keep that image as the reference; an earlier copy that is 150 sectors short is
   excluded.
2. **The programs are mapped.** The boot is an ELF32 MIPS R5900 executable with one
   loadable segment, entry `0x01E62508`, and a `.text` section at `0x01E62500`
   (size `0x79CD4`). The disc also has `LVL/FRONTEND.REL` and numbered
   `LVL/LEVEL_*.REL` files. The SNR2 headers, relocation tables and exported symbols
   of all 21 modules are checked, and the boot loader's two relocation sources and
   all 21 packed local-fixup streams are mapped
   ([rel-format.md](../build/rel-format.md)). The boot's embedded SNR2 table provides
   1,803 named symbols ([boot-symbols.md](../build/boot-symbols.md)). A metadata-only
   comparison with MultiworldGG's USA PS2 runtime map confirms several boot globals
   and the 12-word loader-site signature
   ([multiworld-crosscheck.md](../research/multiworld-crosscheck.md)). The loaded file
   bytes of the frontend and level 01 have been reproduced and compared with EE memory
   before constructors ([relocated-image.md](../build/relocated-image.md)). Do not
   reuse RAC2's WAD layout.
3. **The assembly baseline is exact.** The 498,900-byte boot `.text` section and the
   code of all 21 modules (36,341,888 cumulative bytes by placement) reassemble
   exactly with a measured local SN assembler and linker
   ([assembly-status.md](../build/assembly-status.md),
   [snr2-assembly-intervals.md](../build/snr2-assembly-intervals.md)). The non-code
   bytes are supplied by the pinned disc; copying them is not decompilation.
4. **The boot is C.** The current C campaign recompiles 1,687 objects and catalogues 1,687 body extents;
   1,687 reviewed boot placements are accepted. The [boot gate](../gates/boot-trial-gate.md) rebuilds all
   objects from SHA-pinned local tools and checks the complete load image, and a
   packaging step recreates the whole ELF file from the linked load image and numeric
   metadata. The [VU overlay audit](../build/dvp-overlays.md) reproduces the 31 DVP
   sections. The [accepted scope](../gates/boot-match-scope.md) says what this evidence
   supports.
5. **The levels are C.** The [level C gate](../gates/level-c-witness.md) compiles every source again and
   checks the complete modules. The level-body table accepts 107,988 placements carried by 86,888 sources. Other
   code of the modules is original assembly or belongs to no function; the
   [function inventory](../research/level-function-inventory.md) lists it with its
   measurements.

## What is open

- **Code that the authors probably did not write.** Some functions match only with a
  `FAKEMATCH` mark ([working rule 6](../../AGENTS.md#seven-working-rules)). A form that
  gives the same bytes without the mark is always welcome.
  [`config/fakematch.tsv`](../../config/fakematch.tsv) lists every site with its
  reason, and the [blocker register](matching-blockers.md) says what was tried.
- **Names, types and roles.** Most functions are named after their address. The
  [role index](../../config/function_roles.tsv) says what is known of a function and
  how sure it is; many entries are inferred, and many functions have none. Bytes do
  not prove a type or an argument: a wrong one can give the same code. When another
  program calls or translates a function, compare it with its caller and with the disc.
- **The function catalogue.** The counted functions are candidate code intervals and
  relocation-masked shapes, not a reviewed catalogue of the whole game. Different
  callees can fill the same call role, and two functions with one shape can differ in
  their data ([inventory](../research/level-function-inventory.md)).
- **The original compiler.** The accepted sources use several pinned compilers and
  flag sets ([compiler-status.md](../compiler/compiler-status.md)). They reproduce the
  bytes; the original executables and the flags of each unit are not identified.
- **Data and behavior.** The data of the programs still comes from the pinned disc, and
  the rebuilt programs have not been run through full gameplay.
- **The two releases side by side.** The [European gates](../build/versions.md) rebuild the
  PAL programs from the USA sources and from `src/pal/`, which holds one file for each
  function whose code differs. Most of them differ in a time constant or a text number
  only. A macro or a table for these values could join the two files again.
