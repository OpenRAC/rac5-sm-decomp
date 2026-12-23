/* RAC5 role
 * Symbol: func_0C2398
 * Name: UpdatePlanetScreenLoader
 * Kind: descriptive
 * Subsystem: HUD / Planet screen
 * Confidence: high
 * Behavior: Steps the background loader of the planet selection screen. It
 *   opens the planet picture pack, reads its header and table, reads the
 *   pictures into two buffers of 0x20800 bytes, turns the table offsets
 *   into addresses and uploads eleven pictures. Then it opens the banner
 *   pack, reads its table, and each time another planet is selected it
 *   seeks to that banner, reads it and uploads it. Any failed read closes
 *   the file and stops the loader.
 * Evidence: The two paths name PLANET.PAK and BANNER.PAK in the HUD folder.
 *   func_11A288 opens a stream, func_11A410 returns its state, func_11A300
 *   reads, func_11A380 seeks and func_0C2358 closes the stream and clears
 *   the state word D_001FEFF8. func_0A3CB8 is the texture upload from
 *   memory, and D_0032917C receives the finished picture table that the
 *   drawing function reads.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C2398; 20 USA placements
 */

/* USA LEVEL_01.REL:0x0C2398, 1904 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1904 bytes, all equal. No matching credit.
 * Remaining difference: none in the bytes, the source is not accepted: the order of two
 * saved addresses depends on the names of the two variables, and the assembler label of
 * D_001FEF8C, which repeats its own name, only changes that order. LEVEL_05, LEVEL_15 and
 * LEVEL_21 are accepted without the label; without it LEVEL_01 differs in the two
 * registers.
 * Reopen with a source in which the order of the two addresses follows from the statements.
 */
/* LEVEL_01:0x0C2398 -- steps the loader of the planet screen: reads the picture pack in two parts, loads its pictures, then streams the banner of the selected planet. */
typedef struct {
    unsigned int offset;
    unsigned int size;
} PakEntry;

typedef struct {
    char pad_00[0xC];
    unsigned int count;
    PakEntry entries[1];
} Pak;

typedef struct {
    unsigned int handle;
} File;

typedef struct {
    unsigned int value;
} Word;

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short size;
    unsigned short picture;
} Slot;

extern char D_00212C48[];
extern char D_00212C60[];
extern Word D_001FEF74;
extern Word D_001FEF78;
extern Word D_001FEF7C;
extern int D_001FEF80;
extern int D_001FEF84;
extern Pak *D_001FEF88;
extern Word D_001FEF8C __asm__("D_001FEF8C");
extern Word D_001FEF90;
extern unsigned int D_001FEF94;
extern unsigned char D_001FEF98[];
extern Slot D_001FEFA8[];
extern int D_001FEFF8;
extern File D_001FEFFC;
extern Pak *D_0032917C;

extern unsigned int func_0A3CB8(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0C2358(File *file);
extern unsigned int func_11A288(char *path);
extern int func_11A300(unsigned int handle, unsigned int target, unsigned int size);
extern int func_11A380(unsigned int handle, unsigned int offset, int origin);
extern int func_11A410(unsigned int handle);
extern void func_11A438(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_11A410(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_11A300(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_11A380(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_11A438(file->handle);
}

static __inline__ unsigned int FindSplit(const Pak *pak)
{
    unsigned int i;

    for (i = 0; i < pak->count - 1; i++) {
        if (pak->entries[i + 1].offset > 0x20800)
            break;
    }
    return i;
}

void func_0C2398(void)
{
    Pak *pak = (Pak *)D_001FEF90.value;
    int status;

    switch (D_001FEFF8) {
    case 0:
        break;
    case 1:
        D_001FEFFC.handle = func_11A288(D_00212C48);
        if (D_001FEFFC.handle != 0xFFFFFFFF)
            D_001FEFF8 = 2;
        else
            func_0C2358(&D_001FEFFC);
        break;
    case 2:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            if (Read(&D_001FEFFC, D_001FEF90.value, 0x18))
                D_001FEFF8 = 3;
            else
                func_0C2358(&D_001FEFFC);
        } else if (status == 4) {
            func_0C2358(&D_001FEFFC);
        }
        break;
    case 3:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001FEFFC, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0C2358(&D_001FEFFC);
            else
                D_001FEFF8 = 4;
        } else if (status == 4) {
            func_0C2358(&D_001FEFFC);
        }
        break;
    case 4:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001FEFFC, D_001FEF90.value + start, pak->entries[i].offset - start))
                D_001FEFF8 = 5;
            else
                func_0C2358(&D_001FEFFC);
        } else if (status == 4) {
            func_0C2358(&D_001FEFFC);
        }
        break;
    case 5:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001FEFFC, D_001FEF94, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001FEFF8 = 6;
            else
                func_0C2358(&D_001FEFFC);
        } else if (status == 4) {
            func_0C2358(&D_001FEFFC);
        }
        break;
    case 6:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001FEFFC);
            D_001FEFFC.handle = func_11A288(D_00212C60);
            if (D_001FEFFC.handle == 0xFFFFFFFF) {
                func_0C2358(&D_001FEFFC);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001FEF90.value;
            }
            delta = D_001FEF94 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001FEF88 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001FEF94;
            D_001FEF8C.value = available - (unsigned int)D_001FEF88;
            pak->entries[0].offset = func_0A3CB8(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001FEFA8[slot].picture].offset = func_0A3CB8(pak->entries[D_001FEFA8[slot].picture].offset, pak->entries[D_001FEFA8[slot].picture].size, 0, 0, 1, 0);
            D_0032917C = pak;
            D_001FEFF8 = 7;
        } else if (status == 4) {
            func_0C2358(&D_001FEFFC);
        }
        break;
    case 7:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            if (Read(&D_001FEFFC, (unsigned int)D_001FEF88, 0x18))
                D_001FEFF8 = 8;
            else
                func_0C2358(&D_001FEFFC);
        } else if (status == 4) {
            func_0C2358(&D_001FEFFC);
        }
        break;
    case 8:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            if (D_001FEF88->entries[0].offset > 0x20800 || !Read(&D_001FEFFC, (unsigned int)&D_001FEF88->entries[1], D_001FEF88->entries[0].offset - 0x18))
                func_0C2358(&D_001FEFFC);
            else
                D_001FEFF8 = 9;
        } else if (status == 4) {
            func_0C2358(&D_001FEFFC);
        }
        break;
    case 9:
        status = GetStatus(&D_001FEFFC);
        if (status == 3)
            D_001FEFF8 = 10;
        else if (status == 4)
            func_0C2358(&D_001FEFFC);
        break;
    case 10:
        if (D_001FEF84 != -1 && D_001FEF84 != D_001FEF80) {
            D_001FEF74.value = 0;
            D_001FEF78.value = 0;
            D_001FEF7C.value = 0;
            D_001FEF80 = D_001FEF84;
            if (D_001FEF80 >= D_001FEF88->count) {
                D_001FEF84 = -1;
                break;
            }
            if (D_001FEF88->entries[0].offset + D_001FEF88->entries[D_001FEF98[D_001FEF80]].size > D_001FEF8C.value) {
                D_001FEF84 = -1;
                break;
            }
            if (!Seek(&D_001FEFFC, D_001FEF88->entries[D_001FEF98[D_001FEF80]].offset)) {
                D_001FEF84 = -1;
                break;
            }
            D_001FEFF8 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            if (Read(&D_001FEFFC, (unsigned int)D_001FEF88 + D_001FEF88->entries[0].offset, D_001FEF88->entries[D_001FEF98[D_001FEF80]].size))
                D_001FEFF8 = 12;
            else
                func_0C2358(&D_001FEFFC);
        } else if (status == 4) {
            D_001FEFF8 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001FEFFC);
        if (status == 3) {
            if (D_001FEF80 == D_001FEF84) {
                D_001FEF74.value = (unsigned int)D_001FEF88 + D_001FEF88->entries[0].offset;
                D_001FEF78.value = D_001FEF88->entries[D_001FEF98[D_001FEF80]].size;
                D_001FEF7C.value = func_0A3CB8(D_001FEF74.value, D_001FEF78.value, 0, 0, 1, 0);
            }
            D_001FEFF8 = 10;
        } else if (status == 4) {
            D_001FEFF8 = 10;
        }
        break;
    }
}
