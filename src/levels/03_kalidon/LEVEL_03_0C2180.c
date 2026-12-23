/* RAC5 role
 * Symbol: func_0C2180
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
 *   func_1183F8 opens a stream, func_118580 returns its state, func_118470
 *   reads, func_1184F0 seeks and func_0C2140 closes the stream and clears the
 *   state word D_00217678. func_0A3A38 is the texture upload from memory, and
 *   D_00343FFC receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C2180; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C2180 */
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

extern char D_0022BB48[];
extern char D_0022BB60[];
extern Word D_002175F4;
extern Word D_002175F8;
extern Word D_002175FC;
extern int D_00217600;
extern int D_00217604;
extern Pak *D_00217608;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Word D_0021760C __asm__("D_0021760C");
extern Word D_00217610;
extern unsigned int D_00217614;
extern unsigned char D_00217618[];
extern Slot D_00217628[];
extern int D_00217678;
extern File D_0021767C;
extern Pak *D_00343FFC;

extern unsigned int func_0A3A38(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0C2140(File *file);
extern unsigned int func_1183F8(char *path);
extern int func_118470(unsigned int handle, unsigned int target, unsigned int size);
extern int func_1184F0(unsigned int handle, unsigned int offset, int origin);
extern int func_118580(unsigned int handle);
extern void func_1185A8(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_118580(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_118470(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_1184F0(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_1185A8(file->handle);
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

void func_0C2180(void)
{
    Pak *pak = (Pak *)D_00217610.value;
    int status;

    switch (D_00217678) {
    case 0:
        break;
    case 1:
        D_0021767C.handle = func_1183F8(D_0022BB48);
        if (D_0021767C.handle != 0xFFFFFFFF)
            D_00217678 = 2;
        else
            func_0C2140(&D_0021767C);
        break;
    case 2:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            if (Read(&D_0021767C, D_00217610.value, 0x18))
                D_00217678 = 3;
            else
                func_0C2140(&D_0021767C);
        } else if (status == 4) {
            func_0C2140(&D_0021767C);
        }
        break;
    case 3:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_0021767C, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0C2140(&D_0021767C);
            else
                D_00217678 = 4;
        } else if (status == 4) {
            func_0C2140(&D_0021767C);
        }
        break;
    case 4:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_0021767C, D_00217610.value + start, pak->entries[i].offset - start))
                D_00217678 = 5;
            else
                func_0C2140(&D_0021767C);
        } else if (status == 4) {
            func_0C2140(&D_0021767C);
        }
        break;
    case 5:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_0021767C, D_00217614, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_00217678 = 6;
            else
                func_0C2140(&D_0021767C);
        } else if (status == 4) {
            func_0C2140(&D_0021767C);
        }
        break;
    case 6:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_0021767C);
            D_0021767C.handle = func_1183F8(D_0022BB60);
            if (D_0021767C.handle == 0xFFFFFFFF) {
                func_0C2140(&D_0021767C);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_00217610.value;
            }
            delta = D_00217614 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_00217608 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_00217614;
            D_0021760C.value = available - (unsigned int)D_00217608;
            pak->entries[0].offset = func_0A3A38(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_00217628[slot].picture].offset = func_0A3A38(pak->entries[D_00217628[slot].picture].offset, pak->entries[D_00217628[slot].picture].size, 0, 0, 1, 0);
            D_00343FFC = pak;
            D_00217678 = 7;
        } else if (status == 4) {
            func_0C2140(&D_0021767C);
        }
        break;
    case 7:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            if (Read(&D_0021767C, (unsigned int)D_00217608, 0x18))
                D_00217678 = 8;
            else
                func_0C2140(&D_0021767C);
        } else if (status == 4) {
            func_0C2140(&D_0021767C);
        }
        break;
    case 8:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            if (D_00217608->entries[0].offset > 0x20800 || !Read(&D_0021767C, (unsigned int)&D_00217608->entries[1], D_00217608->entries[0].offset - 0x18))
                func_0C2140(&D_0021767C);
            else
                D_00217678 = 9;
        } else if (status == 4) {
            func_0C2140(&D_0021767C);
        }
        break;
    case 9:
        status = GetStatus(&D_0021767C);
        if (status == 3)
            D_00217678 = 10;
        else if (status == 4)
            func_0C2140(&D_0021767C);
        break;
    case 10:
        if (D_00217604 != -1 && D_00217604 != D_00217600) {
            D_002175F4.value = 0;
            D_002175F8.value = 0;
            D_002175FC.value = 0;
            D_00217600 = D_00217604;
            if (D_00217600 >= D_00217608->count) {
                D_00217604 = -1;
                break;
            }
            if (D_00217608->entries[0].offset + D_00217608->entries[D_00217618[D_00217600]].size > D_0021760C.value) {
                D_00217604 = -1;
                break;
            }
            if (!Seek(&D_0021767C, D_00217608->entries[D_00217618[D_00217600]].offset)) {
                D_00217604 = -1;
                break;
            }
            D_00217678 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            if (Read(&D_0021767C, (unsigned int)D_00217608 + D_00217608->entries[0].offset, D_00217608->entries[D_00217618[D_00217600]].size))
                D_00217678 = 12;
            else
                func_0C2140(&D_0021767C);
        } else if (status == 4) {
            D_00217678 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_0021767C);
        if (status == 3) {
            if (D_00217600 == D_00217604) {
                D_002175F4.value = (unsigned int)D_00217608 + D_00217608->entries[0].offset;
                D_002175F8.value = D_00217608->entries[D_00217618[D_00217600]].size;
                D_002175FC.value = func_0A3A38(D_002175F4.value, D_002175F8.value, 0, 0, 1, 0);
            }
            D_00217678 = 10;
        } else if (status == 4) {
            D_00217678 = 10;
        }
        break;
    }
}
