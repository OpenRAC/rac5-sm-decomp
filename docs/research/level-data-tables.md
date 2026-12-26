# Level data tables

Three data tables of the level modules can be identified from their content, and the accepted C sources name
their entry types after them. The names describe what the bytes are. The reference symbols stay as they are:
each table is still declared under its `D_<address>` name, and its objects are unchanged.

Field meanings follow PSP reference values shared by ✦ Jacky Pendragon ✦, from a scan of the PSP release of
the game. Every field named in a source was checked against the PS2 modules and against the code that reads
it. The PSP values themselves are not part of this repository.

## UI message setup

Ten setup routines follow the same call and state pattern in all 21 USA REL
modules. Each routine calls the same object setup helper, resolves three
fixed text keys, stores the returned pointers in three adjacent words, writes
a byte at offset `+0x10` from the first word, then calls the same object
state helper with step `0x18`. Within each module, the ten routines share
the helpers and destination addresses.

In `FRONTEND.REL`, the three pointers start at `0x30480` and the byte is
at `0x30490`. The lookup routine is at `0x1F778`. The final helper at
`0x22988` writes the supplied step to the object's field at `+0x08`,
writes 2 to `+0x0C`, and sets its byte at `+0x10`.

| Setup routine in `FRONTEND.REL` | Text keys in call order | State byte |
| --- | --- | --- |
| `0x184B0` | `0x0A87`, `0x0327`, `0x0218` | 0 |
| `0x17D10` | `0x0A5A`, `0x030B`, `0x0218` | 1 |

The consumer at `0x17228` passes the three stored pointers to the message
handler. It tests the byte to decide whether to run an additional guard
before making that call.

To find a copy in another REL, follow the three local call relocations to
the module's text lookup. Check the immediate keys and resolve the packed
HI16/LO16 relocations on the stores. Confirm that all three pointers and the
byte land in the shared state and that the final call receives step
`0x18`. This yields 210 verified placements for the ten key triples.
The keys can identify the routines while the underlying text table is
being investigated.

## Gadget records: `GadgetRecord`, 25 x 0x58 bytes

| Offset | Field | PS2 evidence |
|---|---|---|
| +0x00 | internal name | relocated pointers to the strings `blaster`, `blitzgun`, ... `boxbreaker` at stride 0x58 |
| +0x04 | `type`: 1 gadget, 2 weapon, 3 item | slots 1..15 hold 2 (`blaster`..`ryno`), `hypershot`..`pda` hold 1, `shrinkray`..`boxbreaker` hold 3. `func_024500` tests `== 2`, `func_0245C8` tests `== 3` |
| +0x10 | eight stat block pointers | one per upgrade level: their maximum ammunition per level and their prices match the PSP values for every weapon |
| +0x3C | `level`: upgrade level 0..7 | `func_024468` stores a value checked `< 8`. `func_024560` tests `>= 4` |

The callers bound the slot by 25 (`< 25`, `< 0x19`). The front end has its own copy of the table.

## Attack damage table: `DamageInfo`, 259 x 16 bytes

`{kind, damage, element, hitClass}`. Every module that has the table holds 259 entries. The readers switch on
`kind`: kind 2 halves the damage. They then pass `damage`, `element` and `hitClass` to the target's
damage handler. Some sources view the table as a `DamageTable` holding one fixed entry (`entry20`,
`entry83`, `entry239`, `entry249`).

## Armour defence: eight floats

The damage reduction of each armour set: set 0 is no armour (0.0), and the values rise to set 7. The reader
returns zero past the eighth set.

## Addresses

| Module | Gadget records | Damage table | Armour defence |
|---|---|---|---|
| FRONTEND.REL | D_0002A470 | - | - |
| LEVEL_01.REL | D_001F35D8 | D_00218D58 | D_0020B4B0 |
| LEVEL_02.REL | D_00208258 | D_0022DCD8 | D_00220430 |
| LEVEL_03.REL | D_0020BC58 | D_00231C58 | D_002243B0 |
| LEVEL_04.REL | D_0020C758 | D_002326D8 | D_00224E30 |
| LEVEL_05.REL | D_001E2958 | D_00207C58 | D_001FA3B0 |
| LEVEL_06.REL | D_001E24D8 | D_00207BD8 | D_001FA330 |
| LEVEL_07.REL | D_002078D8 | D_0022DA58 | D_002201B0 |
| LEVEL_08.REL | D_0023C158 | D_002629D8 | D_00255130 |
| LEVEL_09.REL | D_001DD3D8 | D_00202958 | D_001F50B0 |
| LEVEL_10.REL | D_001FC5D8 | D_00221CE8 | D_00214430 |
| LEVEL_15.REL, LEVEL_21.REL | D_00148258 | D_0016D4D8 | D_0015FC30 |
| LEVEL_16.REL | - | - | D_001C0430 |
| LEVEL_17.REL | - | - | D_001B38B0 |
| LEVEL_18.REL | - | - | D_001C19B0 |
| LEVEL_19.REL | - | - | D_001C1630 |
| LEVEL_20.REL | - | - | D_001214B0 |
| LEVEL_22.REL | D_00152958 | D_001761D8 | D_00168930 |
| LEVEL_23.REL | D_001C69D8 | D_001EBED8 | D_001DE630 |
| LEVEL_24.REL | D_001C4258 | D_001E9AD8 | D_001DC230 |

## Class registration and callbacks

The USA level modules register classes in eight-byte records. The first word is
the CRC32 of the uppercase ASCII class name. The second word is a relocated
pointer to the descriptor, which in turn points to the class name. In
`LEVEL_01.REL`, all 155 records starting at `0x21A820` satisfy this check.
The loader at `0x12AC08` reads the table and its count, matches the CRC and
installs the descriptor and its callback pointers in the runtime class record.

To reproduce the lookup on a pinned REL, follow the packed local pointer
relocations from a candidate table to the descriptor and then to its name.
Recompute the key from that string. Check the registry bounds against the
count read by the loader and confirm each callback's relocated target is
inside the module's code interval. The callback address gives an entry
point. Use the existing function inventory to investigate its extent.

| Descriptor field | Runtime evidence in `LEVEL_01.REL` | Descriptive role |
| --- | --- | --- |
| `+0x04` | Copied to runtime class field `+0x14`. The dispatcher at `0x07D394` calls it with the instance and branches on the result. | Activate |
| `+0x08` | Copied to runtime class field `+0x18`. The dispatcher at `0x07C6A8` calls it before decrementing the active count and clearing the instance's active bit. | Deactivate |
| `+0x0C` | Copied to runtime class field `+0x1C`. The dispatcher at `0x07DBA0` calls it for an active instance and passes the frame delta. | Update |
| `+0x10` | The loader at `0x12AC08` copies it to runtime class field `+0x20`. `LEVEL_01:0x131560` and other damage functions call it for each object they reach, with the damage, element and hit class of the attack, the position and the direction. The table below has no rows for it. | Hit |
| `+0x30` | The level loader at `0x12A93C` calls this optional field with the runtime class record in a second pass after the descriptor-binding loop. | Level setup |

For example, the `Acidbomb` descriptor at `0x21AE00` points to activation at
`0x1366F0`, deactivation at `0x136708`, update at `0x136740` and level setup
at `0x137C80`. These names describe the observed call sites.

[`tools/level_class_callbacks.py`](../../tools/level_class_callbacks.py) records
every verified record in
[`config/levels/class_callbacks.tsv`](../../config/levels/class_callbacks.tsv).
A record is kept only when its key equals the CRC32 of the uppercase name its
descriptor reaches, so `--check` can verify each row without the disc. It
lists 2,254 records in 20 USA RELs covering 605 distinct class names, with
7,932 callback fields at 7,889 distinct entry points. Besides the 2,252
records in the 19 numbered level registries, the multiplayer lobby
`LEVEL_20.REL` holds two at `0x131570`: `NetworkedRatchet` and
`WhatsInTheBox`. The frontend has none. The activation, deactivation and
level-setup dispatch paths were corroborated in the 19 numbered levels. In
`LEVEL_16.REL`, the loader's extent includes one record at `0x1D0638` with a
key that differs from the computed CRC for its descriptor name; the table
leaves it out.

A callback row names an entry point by the class and the role of the
descriptor field that points to it. It does not establish the function's
extent, and a few entry points serve several classes.

## Not carried over

The PSP hero layout does not hold for the PS2 objects at the same offsets. The PS2 object that has fields at
+0x998 and +0x99C calls them as function pointers, whereas the PSP layout puts weapon slot numbers there. No
hero field is named until a PS2 anchor for the hero is found.
