# Level sources

The level C and C++ sources are grouped the way the Ratchet & Clank and Going
Commando decompilations group theirs: one directory per level module and a
`shared/` directory for code that several modules link. Size Matters ships its
levels as SNR2 modules, so a directory stands for one `*.REL` module.

| Directory | Module | Level |
| --- | --- | --- |
| [`frontend/`](frontend) | `FRONTEND.REL` | Frontend menus |
| [`01_pokitaru/`](01_pokitaru) | `LEVEL_01.REL` | Pokitaru (Jowai Resort) |
| [`02_ryllus/`](02_ryllus) | `LEVEL_02.REL` | Ryllus (Vetega Jungle) |
| [`03_kalidon/`](03_kalidon) | `LEVEL_03.REL` | Kalidon (Mechanoid Factory) |
| [`04_metalis/`](04_metalis) | `LEVEL_04.REL` | Metalis (Junkyard) |
| [`05_medical_outpost/`](05_medical_outpost) | `LEVEL_05.REL` | Medical Outpost Omega |
| [`06_challax/`](06_challax) | `LEVEL_06.REL` | Challax (Technomite City) |
| [`07_dreamtime/`](07_dreamtime) | `LEVEL_07.REL` | Pokitaru Dreamtime |
| [`08_dayni_moon/`](08_dayni_moon) | `LEVEL_08.REL` | Dayni Moon (Farming Cooperative) |
| [`09_inside_clank/`](09_inside_clank) | `LEVEL_09.REL` | Inside Clank |
| [`10_quodrona/`](10_quodrona) | `LEVEL_10.REL` | Quodrona (Clone Factory) |
| [`15_giant_clank_metalis/`](15_giant_clank_metalis) | `LEVEL_15.REL`, `LEVEL_21.REL` | Giant Clank (Metalis); `LEVEL_21.REL`, Giant Clank in space, has the same code and other values in fourteen bytes of its data |
| [`16_multiplayer_01/`](16_multiplayer_01) | `LEVEL_16.REL` | Multiplayer (Map 1) |
| [`17_multiplayer_02/`](17_multiplayer_02) | `LEVEL_17.REL` | Multiplayer (Map 2) |
| [`18_multiplayer_03/`](18_multiplayer_03) | `LEVEL_18.REL` | Multiplayer (Map 3) |
| [`19_multiplayer_04/`](19_multiplayer_04) | `LEVEL_19.REL` | Multiplayer (Map 4) |
| [`20_multiplayer_lobby/`](20_multiplayer_lobby) | `LEVEL_20.REL` | Multiplayer Lobby |
| [`22_skyboard_kalidon/`](22_skyboard_kalidon) | `LEVEL_22.REL` | Skyboard Race (Kalidon) |
| [`23_skyboard_challax/`](23_skyboard_challax) | `LEVEL_23.REL` | Skyboard Race (Challax) |
| [`24_treehouse/`](24_treehouse) | `LEVEL_24.REL` | High Impact Games Treehouse |
| [`shared/`](shared) | two or more | sources linked in several modules |

The area labels for Ryllus, Kalidon, Dayni Moon and Quodrona come from
the English location strings in `HUD/LOCALDAT.BIN` on the NTSC-U disc.
The scene reference `jungleruins.mb.wad` in `LEVEL_02.REL` confirms
the Ryllus assignment.

The rule is mechanical. A body source lives in the directory of its module
when every placement of it in
[`config/levels/bodies.tsv`](../../config/levels/bodies.tsv) is in that
module, and in `shared/` when its placements span several modules. Placements
in `LEVEL_21.REL` count as `LEVEL_15.REL`'s because the two modules have
the same code (`identical_full_interval_groups` in
`config/levels/function_inventory_summary.json`).

Most files are named `<MODULE>_<offset>.c` after the placement where the body
was first matched; a shared file keeps that first name, and the placement
table lists every module and offset where it links. File names are unique
across the tree because the level gate compiles each source by its name.

A file that ends in `.cc` is C++ and selects the profile `prodg2953cxx`. It defines
one external function, in `extern "C"`, under the same name as a C source would.
`X.c` and `X.cc` count as one name.

## Original source files

Debug and assertion messages in the level modules keep the names of the
original source files, such as `CORE/Breakable.cpp`.
[`config/levels/source_files.tsv`](../../config/levels/source_files.tsv) lists
the candidate intervals whose code loads the address of such a name, and the
intervals between two that cite the same `.c` or `.cpp` file, since the code
of one translation unit is contiguous. A source whose placements lie in the
intervals of one such file lives in a folder named after the file without its
extension, inside its module directory: `shared/CORE/Breakable/`,
`01_pokitaru/ENGINE/par/`. Header names mark only the interval that cites them
and make no folder.

## Boot twin names

The level modules keep no names for their own functions, but many of them are
statically linked copies of named boot functions.
[`config/levels/function_names.tsv`](../../config/levels/function_names.tsv)
records each candidate level function that equals exactly one named boot
function outside its relocation fields and calls the same functions; a body
that several functions of one module equal is too generic to name. A source
of such a twin defines its function under the boot symbol and is named after
it, as the boot sources are: `frontend/VRAM_SwapFrameBuffers__Fb.c`. When several
modules carry their own source of one twin, the file name adds the module:
`04_metalis/CAMERA_SetCurrentCamera__FUi_LEVEL_04.c`. Callers keep the
`func_<offset>` name, which the level gate resolves by address.
`func_00002F80.c` (frontend New Game initializer) and
`func_shared_zero_buffer.c` are checked by their own gates and are not in the
placement table.

`python tools/level_source_layout.py` checks the layout (the unit tests run
the same check) and `python tools/level_source_layout.py --apply` moves
misplaced sources and rewrites the tables and documents that name them.
`--name-twins` renames twin sources and their functions; refresh the object
hashes of the renamed sources afterwards (`tools/level_c_gate.py
--refresh-bodies`).

## Callback labels in the progress report

The USA ByteMatch map uses descriptive labels such as
`Acidbomb_update.LEVEL_01_136740` when every placement of a shape
has the same class and callback role in the retail registry.
The offset stays in the label, and an original symbol takes priority.
The level map generator records the evidence in
[`shape_callback_labels.tsv`](../../config/levels/shape_callback_labels.tsv).
These labels affect the map only. The report keeps the C symbol, source path
and matching measures for each unit.
