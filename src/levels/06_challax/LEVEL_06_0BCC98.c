/* RAC5 role
 * Symbol: func_0BCC98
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
 *   func_110858 opens a stream, func_1109E0 returns its state, func_1108D0
 *   reads, func_110950 seeks and func_0BCC58 closes the stream and clears the
 *   state word D_001EDEF8. func_09E488 is the texture upload from memory, and
 *   D_00315EFC receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0BCC98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0BCC98 */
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

extern char D_00201AC8[];
extern char D_00201AE0[];
extern Word D_001EDE74;
extern Word D_001EDE78;
extern Word D_001EDE7C;
extern int D_001EDE80;
extern int D_001EDE84;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Pak *D_001EDE88 __asm__("D_001EDE88");
extern Word D_001EDE8C;
extern Word D_001EDE90;
extern unsigned int D_001EDE94;
extern unsigned char D_001EDE98[];
extern Slot D_001EDEA8[];
extern int D_001EDEF8;
extern File D_001EDEFC;
extern Pak *D_00315EFC;

extern unsigned int func_09E488(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0BCC58(File *file);
extern unsigned int func_110858(char *path);
extern int func_1108D0(unsigned int handle, unsigned int target, unsigned int size);
extern int func_110950(unsigned int handle, unsigned int offset, int origin);
extern int func_1109E0(unsigned int handle);
extern void func_110A08(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_1109E0(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_1108D0(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_110950(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_110A08(file->handle);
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

void func_0BCC98(void)
{
    Pak *pak = (Pak *)D_001EDE90.value;
    int status;

    switch (D_001EDEF8) {
    case 0:
        break;
    case 1:
        D_001EDEFC.handle = func_110858(D_00201AC8);
        if (D_001EDEFC.handle != 0xFFFFFFFF)
            D_001EDEF8 = 2;
        else
            func_0BCC58(&D_001EDEFC);
        break;
    case 2:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            if (Read(&D_001EDEFC, D_001EDE90.value, 0x18))
                D_001EDEF8 = 3;
            else
                func_0BCC58(&D_001EDEFC);
        } else if (status == 4) {
            func_0BCC58(&D_001EDEFC);
        }
        break;
    case 3:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001EDEFC, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0BCC58(&D_001EDEFC);
            else
                D_001EDEF8 = 4;
        } else if (status == 4) {
            func_0BCC58(&D_001EDEFC);
        }
        break;
    case 4:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001EDEFC, D_001EDE90.value + start, pak->entries[i].offset - start))
                D_001EDEF8 = 5;
            else
                func_0BCC58(&D_001EDEFC);
        } else if (status == 4) {
            func_0BCC58(&D_001EDEFC);
        }
        break;
    case 5:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001EDEFC, D_001EDE94, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001EDEF8 = 6;
            else
                func_0BCC58(&D_001EDEFC);
        } else if (status == 4) {
            func_0BCC58(&D_001EDEFC);
        }
        break;
    case 6:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001EDEFC);
            D_001EDEFC.handle = func_110858(D_00201AE0);
            if (D_001EDEFC.handle == 0xFFFFFFFF) {
                func_0BCC58(&D_001EDEFC);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001EDE90.value;
            }
            delta = D_001EDE94 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001EDE88 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001EDE94;
            D_001EDE8C.value = available - (unsigned int)D_001EDE88;
            pak->entries[0].offset = func_09E488(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001EDEA8[slot].picture].offset = func_09E488(pak->entries[D_001EDEA8[slot].picture].offset, pak->entries[D_001EDEA8[slot].picture].size, 0, 0, 1, 0);
            D_00315EFC = pak;
            D_001EDEF8 = 7;
        } else if (status == 4) {
            func_0BCC58(&D_001EDEFC);
        }
        break;
    case 7:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            if (Read(&D_001EDEFC, (unsigned int)D_001EDE88, 0x18))
                D_001EDEF8 = 8;
            else
                func_0BCC58(&D_001EDEFC);
        } else if (status == 4) {
            func_0BCC58(&D_001EDEFC);
        }
        break;
    case 8:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            if (D_001EDE88->entries[0].offset > 0x20800 || !Read(&D_001EDEFC, (unsigned int)&D_001EDE88->entries[1], D_001EDE88->entries[0].offset - 0x18))
                func_0BCC58(&D_001EDEFC);
            else
                D_001EDEF8 = 9;
        } else if (status == 4) {
            func_0BCC58(&D_001EDEFC);
        }
        break;
    case 9:
        status = GetStatus(&D_001EDEFC);
        if (status == 3)
            D_001EDEF8 = 10;
        else if (status == 4)
            func_0BCC58(&D_001EDEFC);
        break;
    case 10:
        if (D_001EDE84 != -1 && D_001EDE84 != D_001EDE80) {
            D_001EDE74.value = 0;
            D_001EDE78.value = 0;
            D_001EDE7C.value = 0;
            D_001EDE80 = D_001EDE84;
            if (D_001EDE80 >= D_001EDE88->count) {
                D_001EDE84 = -1;
                break;
            }
            if (D_001EDE88->entries[0].offset + D_001EDE88->entries[D_001EDE98[D_001EDE80]].size > D_001EDE8C.value) {
                D_001EDE84 = -1;
                break;
            }
            if (!Seek(&D_001EDEFC, D_001EDE88->entries[D_001EDE98[D_001EDE80]].offset)) {
                D_001EDE84 = -1;
                break;
            }
            D_001EDEF8 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            if (Read(&D_001EDEFC, (unsigned int)D_001EDE88 + D_001EDE88->entries[0].offset, D_001EDE88->entries[D_001EDE98[D_001EDE80]].size))
                D_001EDEF8 = 12;
            else
                func_0BCC58(&D_001EDEFC);
        } else if (status == 4) {
            D_001EDEF8 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001EDEFC);
        if (status == 3) {
            if (D_001EDE80 == D_001EDE84) {
                D_001EDE74.value = (unsigned int)D_001EDE88 + D_001EDE88->entries[0].offset;
                D_001EDE78.value = D_001EDE88->entries[D_001EDE98[D_001EDE80]].size;
                D_001EDE7C.value = func_09E488(D_001EDE74.value, D_001EDE78.value, 0, 0, 1, 0);
            }
            D_001EDEF8 = 10;
        } else if (status == 4) {
            D_001EDEF8 = 10;
        }
        break;
    }
}
