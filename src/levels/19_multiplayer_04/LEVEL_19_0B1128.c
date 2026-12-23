/* RAC5 role
 * Symbol: func_0B1128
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
 *   func_0FABA0 opens a stream, func_0FAD28 returns its state, func_0FAC18
 *   reads, func_0FAC98 seeks and func_0B10E8 closes the stream and clears the
 *   state word D_001AE1F0. func_0926B8 is the texture upload from memory, and
 *   D_0027723C receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B1128; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B1128 */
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

extern char D_001C8B88[];
extern char D_001C8BA0[];
extern Word D_001AE16C;
extern Word D_001AE170;
extern Word D_001AE174;
extern int D_001AE178;
extern int D_001AE17C;
extern Pak *D_001AE180;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Word D_001AE184 __asm__("D_001AE184");
extern Word D_001AE188;
extern unsigned int D_001AE18C;
extern unsigned char D_001AE190[];
extern Slot D_001AE1A0[];
extern int D_001AE1F0;
extern File D_001AE1F4;
extern Pak *D_0027723C;

extern unsigned int func_0926B8(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0B10E8(File *file);
extern unsigned int func_0FABA0(char *path);
extern int func_0FAC18(unsigned int handle, unsigned int target, unsigned int size);
extern int func_0FAC98(unsigned int handle, unsigned int offset, int origin);
extern int func_0FAD28(unsigned int handle);
extern void func_0FAD50(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_0FAD28(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_0FAC18(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_0FAC98(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_0FAD50(file->handle);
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

void func_0B1128(void)
{
    Pak *pak = (Pak *)D_001AE188.value;
    int status;

    switch (D_001AE1F0) {
    case 0:
        break;
    case 1:
        D_001AE1F4.handle = func_0FABA0(D_001C8B88);
        if (D_001AE1F4.handle != 0xFFFFFFFF)
            D_001AE1F0 = 2;
        else
            func_0B10E8(&D_001AE1F4);
        break;
    case 2:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            if (Read(&D_001AE1F4, D_001AE188.value, 0x18))
                D_001AE1F0 = 3;
            else
                func_0B10E8(&D_001AE1F4);
        } else if (status == 4) {
            func_0B10E8(&D_001AE1F4);
        }
        break;
    case 3:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001AE1F4, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0B10E8(&D_001AE1F4);
            else
                D_001AE1F0 = 4;
        } else if (status == 4) {
            func_0B10E8(&D_001AE1F4);
        }
        break;
    case 4:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001AE1F4, D_001AE188.value + start, pak->entries[i].offset - start))
                D_001AE1F0 = 5;
            else
                func_0B10E8(&D_001AE1F4);
        } else if (status == 4) {
            func_0B10E8(&D_001AE1F4);
        }
        break;
    case 5:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001AE1F4, D_001AE18C, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001AE1F0 = 6;
            else
                func_0B10E8(&D_001AE1F4);
        } else if (status == 4) {
            func_0B10E8(&D_001AE1F4);
        }
        break;
    case 6:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001AE1F4);
            D_001AE1F4.handle = func_0FABA0(D_001C8BA0);
            if (D_001AE1F4.handle == 0xFFFFFFFF) {
                func_0B10E8(&D_001AE1F4);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001AE188.value;
            }
            delta = D_001AE18C - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001AE180 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001AE18C;
            D_001AE184.value = available - (unsigned int)D_001AE180;
            pak->entries[0].offset = func_0926B8(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001AE1A0[slot].picture].offset = func_0926B8(pak->entries[D_001AE1A0[slot].picture].offset, pak->entries[D_001AE1A0[slot].picture].size, 0, 0, 1, 0);
            D_0027723C = pak;
            D_001AE1F0 = 7;
        } else if (status == 4) {
            func_0B10E8(&D_001AE1F4);
        }
        break;
    case 7:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            if (Read(&D_001AE1F4, (unsigned int)D_001AE180, 0x18))
                D_001AE1F0 = 8;
            else
                func_0B10E8(&D_001AE1F4);
        } else if (status == 4) {
            func_0B10E8(&D_001AE1F4);
        }
        break;
    case 8:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            if (D_001AE180->entries[0].offset > 0x20800 || !Read(&D_001AE1F4, (unsigned int)&D_001AE180->entries[1], D_001AE180->entries[0].offset - 0x18))
                func_0B10E8(&D_001AE1F4);
            else
                D_001AE1F0 = 9;
        } else if (status == 4) {
            func_0B10E8(&D_001AE1F4);
        }
        break;
    case 9:
        status = GetStatus(&D_001AE1F4);
        if (status == 3)
            D_001AE1F0 = 10;
        else if (status == 4)
            func_0B10E8(&D_001AE1F4);
        break;
    case 10:
        if (D_001AE17C != -1 && D_001AE17C != D_001AE178) {
            D_001AE16C.value = 0;
            D_001AE170.value = 0;
            D_001AE174.value = 0;
            D_001AE178 = D_001AE17C;
            if (D_001AE178 >= D_001AE180->count) {
                D_001AE17C = -1;
                break;
            }
            if (D_001AE180->entries[0].offset + D_001AE180->entries[D_001AE190[D_001AE178]].size > D_001AE184.value) {
                D_001AE17C = -1;
                break;
            }
            if (!Seek(&D_001AE1F4, D_001AE180->entries[D_001AE190[D_001AE178]].offset)) {
                D_001AE17C = -1;
                break;
            }
            D_001AE1F0 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            if (Read(&D_001AE1F4, (unsigned int)D_001AE180 + D_001AE180->entries[0].offset, D_001AE180->entries[D_001AE190[D_001AE178]].size))
                D_001AE1F0 = 12;
            else
                func_0B10E8(&D_001AE1F4);
        } else if (status == 4) {
            D_001AE1F0 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001AE1F4);
        if (status == 3) {
            if (D_001AE178 == D_001AE17C) {
                D_001AE16C.value = (unsigned int)D_001AE180 + D_001AE180->entries[0].offset;
                D_001AE170.value = D_001AE180->entries[D_001AE190[D_001AE178]].size;
                D_001AE174.value = func_0926B8(D_001AE16C.value, D_001AE170.value, 0, 0, 1, 0);
            }
            D_001AE1F0 = 10;
        } else if (status == 4) {
            D_001AE1F0 = 10;
        }
        break;
    }
}
