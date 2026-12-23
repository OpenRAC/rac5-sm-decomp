/* RAC5 role
 * Symbol: func_0B0828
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
 *   func_0F91B0 opens a stream, func_0F9338 returns its state, func_0F9228
 *   reads, func_0F92A8 seeks and func_0B07E8 closes the stream and clears the
 *   state word D_001AE4F0. func_091E38 is the texture upload from memory, and
 *   D_0027743C receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B0828; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B0828 */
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

extern char D_001C8F08[];
extern char D_001C8F20[];
extern Word D_001AE46C;
extern Word D_001AE470;
extern Word D_001AE474;
extern int D_001AE478;
extern int D_001AE47C;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Pak *D_001AE480 __asm__("D_001AE480");
extern Word D_001AE484;
extern Word D_001AE488;
extern unsigned int D_001AE48C;
extern unsigned char D_001AE490[];
extern Slot D_001AE4A0[];
extern int D_001AE4F0;
extern File D_001AE4F4;
extern Pak *D_0027743C;

extern unsigned int func_091E38(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0B07E8(File *file);
extern unsigned int func_0F91B0(char *path);
extern int func_0F9228(unsigned int handle, unsigned int target, unsigned int size);
extern int func_0F92A8(unsigned int handle, unsigned int offset, int origin);
extern int func_0F9338(unsigned int handle);
extern void func_0F9360(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_0F9338(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_0F9228(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_0F92A8(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_0F9360(file->handle);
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

void func_0B0828(void)
{
    Pak *pak = (Pak *)D_001AE488.value;
    int status;

    switch (D_001AE4F0) {
    case 0:
        break;
    case 1:
        D_001AE4F4.handle = func_0F91B0(D_001C8F08);
        if (D_001AE4F4.handle != 0xFFFFFFFF)
            D_001AE4F0 = 2;
        else
            func_0B07E8(&D_001AE4F4);
        break;
    case 2:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            if (Read(&D_001AE4F4, D_001AE488.value, 0x18))
                D_001AE4F0 = 3;
            else
                func_0B07E8(&D_001AE4F4);
        } else if (status == 4) {
            func_0B07E8(&D_001AE4F4);
        }
        break;
    case 3:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001AE4F4, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0B07E8(&D_001AE4F4);
            else
                D_001AE4F0 = 4;
        } else if (status == 4) {
            func_0B07E8(&D_001AE4F4);
        }
        break;
    case 4:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001AE4F4, D_001AE488.value + start, pak->entries[i].offset - start))
                D_001AE4F0 = 5;
            else
                func_0B07E8(&D_001AE4F4);
        } else if (status == 4) {
            func_0B07E8(&D_001AE4F4);
        }
        break;
    case 5:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001AE4F4, D_001AE48C, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001AE4F0 = 6;
            else
                func_0B07E8(&D_001AE4F4);
        } else if (status == 4) {
            func_0B07E8(&D_001AE4F4);
        }
        break;
    case 6:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001AE4F4);
            D_001AE4F4.handle = func_0F91B0(D_001C8F20);
            if (D_001AE4F4.handle == 0xFFFFFFFF) {
                func_0B07E8(&D_001AE4F4);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001AE488.value;
            }
            delta = D_001AE48C - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001AE480 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001AE48C;
            D_001AE484.value = available - (unsigned int)D_001AE480;
            pak->entries[0].offset = func_091E38(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001AE4A0[slot].picture].offset = func_091E38(pak->entries[D_001AE4A0[slot].picture].offset, pak->entries[D_001AE4A0[slot].picture].size, 0, 0, 1, 0);
            D_0027743C = pak;
            D_001AE4F0 = 7;
        } else if (status == 4) {
            func_0B07E8(&D_001AE4F4);
        }
        break;
    case 7:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            if (Read(&D_001AE4F4, (unsigned int)D_001AE480, 0x18))
                D_001AE4F0 = 8;
            else
                func_0B07E8(&D_001AE4F4);
        } else if (status == 4) {
            func_0B07E8(&D_001AE4F4);
        }
        break;
    case 8:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            if (D_001AE480->entries[0].offset > 0x20800 || !Read(&D_001AE4F4, (unsigned int)&D_001AE480->entries[1], D_001AE480->entries[0].offset - 0x18))
                func_0B07E8(&D_001AE4F4);
            else
                D_001AE4F0 = 9;
        } else if (status == 4) {
            func_0B07E8(&D_001AE4F4);
        }
        break;
    case 9:
        status = GetStatus(&D_001AE4F4);
        if (status == 3)
            D_001AE4F0 = 10;
        else if (status == 4)
            func_0B07E8(&D_001AE4F4);
        break;
    case 10:
        if (D_001AE47C != -1 && D_001AE47C != D_001AE478) {
            D_001AE46C.value = 0;
            D_001AE470.value = 0;
            D_001AE474.value = 0;
            D_001AE478 = D_001AE47C;
            if (D_001AE478 >= D_001AE480->count) {
                D_001AE47C = -1;
                break;
            }
            if (D_001AE480->entries[0].offset + D_001AE480->entries[D_001AE490[D_001AE478]].size > D_001AE484.value) {
                D_001AE47C = -1;
                break;
            }
            if (!Seek(&D_001AE4F4, D_001AE480->entries[D_001AE490[D_001AE478]].offset)) {
                D_001AE47C = -1;
                break;
            }
            D_001AE4F0 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            if (Read(&D_001AE4F4, (unsigned int)D_001AE480 + D_001AE480->entries[0].offset, D_001AE480->entries[D_001AE490[D_001AE478]].size))
                D_001AE4F0 = 12;
            else
                func_0B07E8(&D_001AE4F4);
        } else if (status == 4) {
            D_001AE4F0 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001AE4F4);
        if (status == 3) {
            if (D_001AE478 == D_001AE47C) {
                D_001AE46C.value = (unsigned int)D_001AE480 + D_001AE480->entries[0].offset;
                D_001AE470.value = D_001AE480->entries[D_001AE490[D_001AE478]].size;
                D_001AE474.value = func_091E38(D_001AE46C.value, D_001AE470.value, 0, 0, 1, 0);
            }
            D_001AE4F0 = 10;
        } else if (status == 4) {
            D_001AE4F0 = 10;
        }
        break;
    }
}
