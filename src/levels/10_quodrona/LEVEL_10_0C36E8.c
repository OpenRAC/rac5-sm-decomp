/* RAC5 role
 * Symbol: func_0C36E8
 * Name: UpdatePlanetScreenLoader
 * Kind: descriptive
 * Subsystem: HUD / Planet screen
 * Confidence: high
 * Behavior: Steps the background loader of the planet selection screen. It
 *   opens the planet picture pack, reads its header and table, reads the
 *   pictures into two buffers of 0x20800 bytes, turns the table offsets into
 *   addresses and uploads eleven pictures. Then it opens the banner pack,
 *   reads its table, and each time another planet is selected it seeks to that
 *   banner, reads it and uploads it. Any failed read closes the file and stops
 *   the loader.
 * Evidence: The two paths name PLANET.PAK and BANNER.PAK in the HUD folder.
 *   func_1184A0 opens a stream, func_118628 returns its state, func_118518
 *   reads, func_118598 seeks and func_0C36A8 closes the stream and clears the
 *   state word D_00207FF8. func_0A4DD0 is the texture upload from memory, and
 *   D_0033257C receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C36E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C36E8 */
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

extern char D_0021BBC8[];
extern char D_0021BBE0[];
extern Word D_00207F74;
extern Word D_00207F78;
extern Word D_00207F7C;
extern int D_00207F80;
extern int D_00207F84;
extern Pak *D_00207F88;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Word D_00207F8C __asm__("D_00207F8C");
extern Word D_00207F90;
extern unsigned int D_00207F94;
extern unsigned char D_00207F98[];
extern Slot D_00207FA8[];
extern int D_00207FF8;
extern File D_00207FFC;
extern Pak *D_0033257C;

extern unsigned int func_0A4DD0(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0C36A8(File *file);
extern unsigned int func_1184A0(char *path);
extern int func_118518(unsigned int handle, unsigned int target, unsigned int size);
extern int func_118598(unsigned int handle, unsigned int offset, int origin);
extern int func_118628(unsigned int handle);
extern void func_118650(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_118628(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_118518(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_118598(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_118650(file->handle);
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

void func_0C36E8(void)
{
    Pak *pak = (Pak *)D_00207F90.value;
    int status;

    switch (D_00207FF8) {
    case 0:
        break;
    case 1:
        D_00207FFC.handle = func_1184A0(D_0021BBC8);
        if (D_00207FFC.handle != 0xFFFFFFFF)
            D_00207FF8 = 2;
        else
            func_0C36A8(&D_00207FFC);
        break;
    case 2:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            if (Read(&D_00207FFC, D_00207F90.value, 0x18))
                D_00207FF8 = 3;
            else
                func_0C36A8(&D_00207FFC);
        } else if (status == 4) {
            func_0C36A8(&D_00207FFC);
        }
        break;
    case 3:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_00207FFC, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0C36A8(&D_00207FFC);
            else
                D_00207FF8 = 4;
        } else if (status == 4) {
            func_0C36A8(&D_00207FFC);
        }
        break;
    case 4:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_00207FFC, D_00207F90.value + start, pak->entries[i].offset - start))
                D_00207FF8 = 5;
            else
                func_0C36A8(&D_00207FFC);
        } else if (status == 4) {
            func_0C36A8(&D_00207FFC);
        }
        break;
    case 5:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_00207FFC, D_00207F94, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_00207FF8 = 6;
            else
                func_0C36A8(&D_00207FFC);
        } else if (status == 4) {
            func_0C36A8(&D_00207FFC);
        }
        break;
    case 6:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_00207FFC);
            D_00207FFC.handle = func_1184A0(D_0021BBE0);
            if (D_00207FFC.handle == 0xFFFFFFFF) {
                func_0C36A8(&D_00207FFC);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_00207F90.value;
            }
            delta = D_00207F94 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_00207F88 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_00207F94;
            D_00207F8C.value = available - (unsigned int)D_00207F88;
            pak->entries[0].offset = func_0A4DD0(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_00207FA8[slot].picture].offset = func_0A4DD0(pak->entries[D_00207FA8[slot].picture].offset, pak->entries[D_00207FA8[slot].picture].size, 0, 0, 1, 0);
            D_0033257C = pak;
            D_00207FF8 = 7;
        } else if (status == 4) {
            func_0C36A8(&D_00207FFC);
        }
        break;
    case 7:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            if (Read(&D_00207FFC, (unsigned int)D_00207F88, 0x18))
                D_00207FF8 = 8;
            else
                func_0C36A8(&D_00207FFC);
        } else if (status == 4) {
            func_0C36A8(&D_00207FFC);
        }
        break;
    case 8:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            if (D_00207F88->entries[0].offset > 0x20800 || !Read(&D_00207FFC, (unsigned int)&D_00207F88->entries[1], D_00207F88->entries[0].offset - 0x18))
                func_0C36A8(&D_00207FFC);
            else
                D_00207FF8 = 9;
        } else if (status == 4) {
            func_0C36A8(&D_00207FFC);
        }
        break;
    case 9:
        status = GetStatus(&D_00207FFC);
        if (status == 3)
            D_00207FF8 = 10;
        else if (status == 4)
            func_0C36A8(&D_00207FFC);
        break;
    case 10:
        if (D_00207F84 != -1 && D_00207F84 != D_00207F80) {
            D_00207F74.value = 0;
            D_00207F78.value = 0;
            D_00207F7C.value = 0;
            D_00207F80 = D_00207F84;
            if (D_00207F80 >= D_00207F88->count) {
                D_00207F84 = -1;
                break;
            }
            if (D_00207F88->entries[0].offset + D_00207F88->entries[D_00207F98[D_00207F80]].size > D_00207F8C.value) {
                D_00207F84 = -1;
                break;
            }
            if (!Seek(&D_00207FFC, D_00207F88->entries[D_00207F98[D_00207F80]].offset)) {
                D_00207F84 = -1;
                break;
            }
            D_00207FF8 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            if (Read(&D_00207FFC, (unsigned int)D_00207F88 + D_00207F88->entries[0].offset, D_00207F88->entries[D_00207F98[D_00207F80]].size))
                D_00207FF8 = 12;
            else
                func_0C36A8(&D_00207FFC);
        } else if (status == 4) {
            D_00207FF8 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_00207FFC);
        if (status == 3) {
            if (D_00207F80 == D_00207F84) {
                D_00207F74.value = (unsigned int)D_00207F88 + D_00207F88->entries[0].offset;
                D_00207F78.value = D_00207F88->entries[D_00207F98[D_00207F80]].size;
                D_00207F7C.value = func_0A4DD0(D_00207F74.value, D_00207F78.value, 0, 0, 1, 0);
            }
            D_00207FF8 = 10;
        } else if (status == 4) {
            D_00207FF8 = 10;
        }
        break;
    }
}
