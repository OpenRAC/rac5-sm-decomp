/* RAC5 role
 * Symbol: func_0B9138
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
 *   func_10B7F0 opens a stream, func_10B978 returns its state, func_10B868
 *   reads, func_10B8E8 seeks and func_0B90F8 closes the stream and clears the
 *   state word D_001D23F8. func_09A9F8 is the texture upload from memory, and
 *   D_002FA5BC receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B9138; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B9138 */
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

extern char D_001E5DC8[];
extern char D_001E5DE0[];
extern Word D_001D2374;
extern Word D_001D2378;
extern Word D_001D237C;
extern int D_001D2380;
extern int D_001D2384;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Pak *D_001D2388 __asm__("D_001D2388");
extern Word D_001D238C;
extern Word D_001D2390;
extern unsigned int D_001D2394;
extern unsigned char D_001D2398[];
extern Slot D_001D23A8[];
extern int D_001D23F8;
extern File D_001D23FC;
extern Pak *D_002FA5BC;

extern unsigned int func_09A9F8(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0B90F8(File *file);
extern unsigned int func_10B7F0(char *path);
extern int func_10B868(unsigned int handle, unsigned int target, unsigned int size);
extern int func_10B8E8(unsigned int handle, unsigned int offset, int origin);
extern int func_10B978(unsigned int handle);
extern void func_10B9A0(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_10B978(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_10B868(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_10B8E8(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_10B9A0(file->handle);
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

void func_0B9138(void)
{
    Pak *pak = (Pak *)D_001D2390.value;
    int status;

    switch (D_001D23F8) {
    case 0:
        break;
    case 1:
        D_001D23FC.handle = func_10B7F0(D_001E5DC8);
        if (D_001D23FC.handle != 0xFFFFFFFF)
            D_001D23F8 = 2;
        else
            func_0B90F8(&D_001D23FC);
        break;
    case 2:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            if (Read(&D_001D23FC, D_001D2390.value, 0x18))
                D_001D23F8 = 3;
            else
                func_0B90F8(&D_001D23FC);
        } else if (status == 4) {
            func_0B90F8(&D_001D23FC);
        }
        break;
    case 3:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001D23FC, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0B90F8(&D_001D23FC);
            else
                D_001D23F8 = 4;
        } else if (status == 4) {
            func_0B90F8(&D_001D23FC);
        }
        break;
    case 4:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001D23FC, D_001D2390.value + start, pak->entries[i].offset - start))
                D_001D23F8 = 5;
            else
                func_0B90F8(&D_001D23FC);
        } else if (status == 4) {
            func_0B90F8(&D_001D23FC);
        }
        break;
    case 5:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001D23FC, D_001D2394, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001D23F8 = 6;
            else
                func_0B90F8(&D_001D23FC);
        } else if (status == 4) {
            func_0B90F8(&D_001D23FC);
        }
        break;
    case 6:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001D23FC);
            D_001D23FC.handle = func_10B7F0(D_001E5DE0);
            if (D_001D23FC.handle == 0xFFFFFFFF) {
                func_0B90F8(&D_001D23FC);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001D2390.value;
            }
            delta = D_001D2394 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001D2388 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001D2394;
            D_001D238C.value = available - (unsigned int)D_001D2388;
            pak->entries[0].offset = func_09A9F8(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001D23A8[slot].picture].offset = func_09A9F8(pak->entries[D_001D23A8[slot].picture].offset, pak->entries[D_001D23A8[slot].picture].size, 0, 0, 1, 0);
            D_002FA5BC = pak;
            D_001D23F8 = 7;
        } else if (status == 4) {
            func_0B90F8(&D_001D23FC);
        }
        break;
    case 7:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            if (Read(&D_001D23FC, (unsigned int)D_001D2388, 0x18))
                D_001D23F8 = 8;
            else
                func_0B90F8(&D_001D23FC);
        } else if (status == 4) {
            func_0B90F8(&D_001D23FC);
        }
        break;
    case 8:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            if (D_001D2388->entries[0].offset > 0x20800 || !Read(&D_001D23FC, (unsigned int)&D_001D2388->entries[1], D_001D2388->entries[0].offset - 0x18))
                func_0B90F8(&D_001D23FC);
            else
                D_001D23F8 = 9;
        } else if (status == 4) {
            func_0B90F8(&D_001D23FC);
        }
        break;
    case 9:
        status = GetStatus(&D_001D23FC);
        if (status == 3)
            D_001D23F8 = 10;
        else if (status == 4)
            func_0B90F8(&D_001D23FC);
        break;
    case 10:
        if (D_001D2384 != -1 && D_001D2384 != D_001D2380) {
            D_001D2374.value = 0;
            D_001D2378.value = 0;
            D_001D237C.value = 0;
            D_001D2380 = D_001D2384;
            if (D_001D2380 >= D_001D2388->count) {
                D_001D2384 = -1;
                break;
            }
            if (D_001D2388->entries[0].offset + D_001D2388->entries[D_001D2398[D_001D2380]].size > D_001D238C.value) {
                D_001D2384 = -1;
                break;
            }
            if (!Seek(&D_001D23FC, D_001D2388->entries[D_001D2398[D_001D2380]].offset)) {
                D_001D2384 = -1;
                break;
            }
            D_001D23F8 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            if (Read(&D_001D23FC, (unsigned int)D_001D2388 + D_001D2388->entries[0].offset, D_001D2388->entries[D_001D2398[D_001D2380]].size))
                D_001D23F8 = 12;
            else
                func_0B90F8(&D_001D23FC);
        } else if (status == 4) {
            D_001D23F8 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001D23FC);
        if (status == 3) {
            if (D_001D2380 == D_001D2384) {
                D_001D2374.value = (unsigned int)D_001D2388 + D_001D2388->entries[0].offset;
                D_001D2378.value = D_001D2388->entries[D_001D2398[D_001D2380]].size;
                D_001D237C.value = func_09A9F8(D_001D2374.value, D_001D2378.value, 0, 0, 1, 0);
            }
            D_001D23F8 = 10;
        } else if (status == 4) {
            D_001D23F8 = 10;
        }
        break;
    }
}
