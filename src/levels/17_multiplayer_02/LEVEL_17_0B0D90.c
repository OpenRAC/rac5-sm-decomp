/* RAC5 role
 * Symbol: func_0B0D90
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
 *   func_0F9F88 opens a stream, func_0FA110 returns its state, func_0FA000
 *   reads, func_0FA080 seeks and func_0B0D50 closes the stream and clears the
 *   state word D_001A0670. func_092320 is the texture upload from memory, and
 *   D_002683BC receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B0D90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B0D90 */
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

extern char D_001BAE08[];
extern char D_001BAE20[];
extern Word D_001A05EC;
extern Word D_001A05F0;
extern Word D_001A05F4;
extern int D_001A05F8;
extern int D_001A05FC;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Pak *D_001A0600 __asm__("D_001A0600");
extern Word D_001A0604;
extern Word D_001A0608;
extern unsigned int D_001A060C;
extern unsigned char D_001A0610[];
extern Slot D_001A0620[];
extern int D_001A0670;
extern File D_001A0674;
extern Pak *D_002683BC;

extern unsigned int func_092320(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0B0D50(File *file);
extern unsigned int func_0F9F88(char *path);
extern int func_0FA000(unsigned int handle, unsigned int target, unsigned int size);
extern int func_0FA080(unsigned int handle, unsigned int offset, int origin);
extern int func_0FA110(unsigned int handle);
extern void func_0FA138(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_0FA110(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_0FA000(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_0FA080(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_0FA138(file->handle);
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

void func_0B0D90(void)
{
    Pak *pak = (Pak *)D_001A0608.value;
    int status;

    switch (D_001A0670) {
    case 0:
        break;
    case 1:
        D_001A0674.handle = func_0F9F88(D_001BAE08);
        if (D_001A0674.handle != 0xFFFFFFFF)
            D_001A0670 = 2;
        else
            func_0B0D50(&D_001A0674);
        break;
    case 2:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            if (Read(&D_001A0674, D_001A0608.value, 0x18))
                D_001A0670 = 3;
            else
                func_0B0D50(&D_001A0674);
        } else if (status == 4) {
            func_0B0D50(&D_001A0674);
        }
        break;
    case 3:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001A0674, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0B0D50(&D_001A0674);
            else
                D_001A0670 = 4;
        } else if (status == 4) {
            func_0B0D50(&D_001A0674);
        }
        break;
    case 4:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001A0674, D_001A0608.value + start, pak->entries[i].offset - start))
                D_001A0670 = 5;
            else
                func_0B0D50(&D_001A0674);
        } else if (status == 4) {
            func_0B0D50(&D_001A0674);
        }
        break;
    case 5:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001A0674, D_001A060C, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001A0670 = 6;
            else
                func_0B0D50(&D_001A0674);
        } else if (status == 4) {
            func_0B0D50(&D_001A0674);
        }
        break;
    case 6:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001A0674);
            D_001A0674.handle = func_0F9F88(D_001BAE20);
            if (D_001A0674.handle == 0xFFFFFFFF) {
                func_0B0D50(&D_001A0674);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001A0608.value;
            }
            delta = D_001A060C - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001A0600 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001A060C;
            D_001A0604.value = available - (unsigned int)D_001A0600;
            pak->entries[0].offset = func_092320(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001A0620[slot].picture].offset = func_092320(pak->entries[D_001A0620[slot].picture].offset, pak->entries[D_001A0620[slot].picture].size, 0, 0, 1, 0);
            D_002683BC = pak;
            D_001A0670 = 7;
        } else if (status == 4) {
            func_0B0D50(&D_001A0674);
        }
        break;
    case 7:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            if (Read(&D_001A0674, (unsigned int)D_001A0600, 0x18))
                D_001A0670 = 8;
            else
                func_0B0D50(&D_001A0674);
        } else if (status == 4) {
            func_0B0D50(&D_001A0674);
        }
        break;
    case 8:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            if (D_001A0600->entries[0].offset > 0x20800 || !Read(&D_001A0674, (unsigned int)&D_001A0600->entries[1], D_001A0600->entries[0].offset - 0x18))
                func_0B0D50(&D_001A0674);
            else
                D_001A0670 = 9;
        } else if (status == 4) {
            func_0B0D50(&D_001A0674);
        }
        break;
    case 9:
        status = GetStatus(&D_001A0674);
        if (status == 3)
            D_001A0670 = 10;
        else if (status == 4)
            func_0B0D50(&D_001A0674);
        break;
    case 10:
        if (D_001A05FC != -1 && D_001A05FC != D_001A05F8) {
            D_001A05EC.value = 0;
            D_001A05F0.value = 0;
            D_001A05F4.value = 0;
            D_001A05F8 = D_001A05FC;
            if (D_001A05F8 >= D_001A0600->count) {
                D_001A05FC = -1;
                break;
            }
            if (D_001A0600->entries[0].offset + D_001A0600->entries[D_001A0610[D_001A05F8]].size > D_001A0604.value) {
                D_001A05FC = -1;
                break;
            }
            if (!Seek(&D_001A0674, D_001A0600->entries[D_001A0610[D_001A05F8]].offset)) {
                D_001A05FC = -1;
                break;
            }
            D_001A0670 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            if (Read(&D_001A0674, (unsigned int)D_001A0600 + D_001A0600->entries[0].offset, D_001A0600->entries[D_001A0610[D_001A05F8]].size))
                D_001A0670 = 12;
            else
                func_0B0D50(&D_001A0674);
        } else if (status == 4) {
            D_001A0670 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001A0674);
        if (status == 3) {
            if (D_001A05F8 == D_001A05FC) {
                D_001A05EC.value = (unsigned int)D_001A0600 + D_001A0600->entries[0].offset;
                D_001A05F0.value = D_001A0600->entries[D_001A0610[D_001A05F8]].size;
                D_001A05F4.value = func_092320(D_001A05EC.value, D_001A05F0.value, 0, 0, 1, 0);
            }
            D_001A0670 = 10;
        } else if (status == 4) {
            D_001A0670 = 10;
        }
        break;
    }
}
