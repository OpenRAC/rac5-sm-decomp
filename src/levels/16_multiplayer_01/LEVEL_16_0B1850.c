/* RAC5 role
 * Symbol: func_0B1850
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
 *   func_0FA978 opens a stream, func_0FAB00 returns its state, func_0FA9F0
 *   reads, func_0FAA70 seeks and func_0B1810 closes the stream and clears the
 *   state word D_001AD070. func_092E28 is the texture upload from memory, and
 *   D_002770BC receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B1850; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B1850 */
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

extern char D_001C7988[];
extern char D_001C79A0[];
extern Word D_001ACFEC;
extern Word D_001ACFF0;
extern Word D_001ACFF4;
extern int D_001ACFF8;
extern int D_001ACFFC;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Pak *D_001AD000 __asm__("D_001AD000");
extern Word D_001AD004;
extern Word D_001AD008;
extern unsigned int D_001AD00C;
extern unsigned char D_001AD010[];
extern Slot D_001AD020[];
extern int D_001AD070;
extern File D_001AD074;
extern Pak *D_002770BC;

extern unsigned int func_092E28(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0B1810(File *file);
extern unsigned int func_0FA978(char *path);
extern int func_0FA9F0(unsigned int handle, unsigned int target, unsigned int size);
extern int func_0FAA70(unsigned int handle, unsigned int offset, int origin);
extern int func_0FAB00(unsigned int handle);
extern void func_0FAB28(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_0FAB00(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_0FA9F0(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_0FAA70(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_0FAB28(file->handle);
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

void func_0B1850(void)
{
    Pak *pak = (Pak *)D_001AD008.value;
    int status;

    switch (D_001AD070) {
    case 0:
        break;
    case 1:
        D_001AD074.handle = func_0FA978(D_001C7988);
        if (D_001AD074.handle != 0xFFFFFFFF)
            D_001AD070 = 2;
        else
            func_0B1810(&D_001AD074);
        break;
    case 2:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            if (Read(&D_001AD074, D_001AD008.value, 0x18))
                D_001AD070 = 3;
            else
                func_0B1810(&D_001AD074);
        } else if (status == 4) {
            func_0B1810(&D_001AD074);
        }
        break;
    case 3:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001AD074, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0B1810(&D_001AD074);
            else
                D_001AD070 = 4;
        } else if (status == 4) {
            func_0B1810(&D_001AD074);
        }
        break;
    case 4:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001AD074, D_001AD008.value + start, pak->entries[i].offset - start))
                D_001AD070 = 5;
            else
                func_0B1810(&D_001AD074);
        } else if (status == 4) {
            func_0B1810(&D_001AD074);
        }
        break;
    case 5:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001AD074, D_001AD00C, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001AD070 = 6;
            else
                func_0B1810(&D_001AD074);
        } else if (status == 4) {
            func_0B1810(&D_001AD074);
        }
        break;
    case 6:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001AD074);
            D_001AD074.handle = func_0FA978(D_001C79A0);
            if (D_001AD074.handle == 0xFFFFFFFF) {
                func_0B1810(&D_001AD074);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001AD008.value;
            }
            delta = D_001AD00C - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001AD000 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001AD00C;
            D_001AD004.value = available - (unsigned int)D_001AD000;
            pak->entries[0].offset = func_092E28(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001AD020[slot].picture].offset = func_092E28(pak->entries[D_001AD020[slot].picture].offset, pak->entries[D_001AD020[slot].picture].size, 0, 0, 1, 0);
            D_002770BC = pak;
            D_001AD070 = 7;
        } else if (status == 4) {
            func_0B1810(&D_001AD074);
        }
        break;
    case 7:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            if (Read(&D_001AD074, (unsigned int)D_001AD000, 0x18))
                D_001AD070 = 8;
            else
                func_0B1810(&D_001AD074);
        } else if (status == 4) {
            func_0B1810(&D_001AD074);
        }
        break;
    case 8:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            if (D_001AD000->entries[0].offset > 0x20800 || !Read(&D_001AD074, (unsigned int)&D_001AD000->entries[1], D_001AD000->entries[0].offset - 0x18))
                func_0B1810(&D_001AD074);
            else
                D_001AD070 = 9;
        } else if (status == 4) {
            func_0B1810(&D_001AD074);
        }
        break;
    case 9:
        status = GetStatus(&D_001AD074);
        if (status == 3)
            D_001AD070 = 10;
        else if (status == 4)
            func_0B1810(&D_001AD074);
        break;
    case 10:
        if (D_001ACFFC != -1 && D_001ACFFC != D_001ACFF8) {
            D_001ACFEC.value = 0;
            D_001ACFF0.value = 0;
            D_001ACFF4.value = 0;
            D_001ACFF8 = D_001ACFFC;
            if (D_001ACFF8 >= D_001AD000->count) {
                D_001ACFFC = -1;
                break;
            }
            if (D_001AD000->entries[0].offset + D_001AD000->entries[D_001AD010[D_001ACFF8]].size > D_001AD004.value) {
                D_001ACFFC = -1;
                break;
            }
            if (!Seek(&D_001AD074, D_001AD000->entries[D_001AD010[D_001ACFF8]].offset)) {
                D_001ACFFC = -1;
                break;
            }
            D_001AD070 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            if (Read(&D_001AD074, (unsigned int)D_001AD000 + D_001AD000->entries[0].offset, D_001AD000->entries[D_001AD010[D_001ACFF8]].size))
                D_001AD070 = 12;
            else
                func_0B1810(&D_001AD074);
        } else if (status == 4) {
            D_001AD070 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001AD074);
        if (status == 3) {
            if (D_001ACFF8 == D_001ACFFC) {
                D_001ACFEC.value = (unsigned int)D_001AD000 + D_001AD000->entries[0].offset;
                D_001ACFF0.value = D_001AD000->entries[D_001AD010[D_001ACFF8]].size;
                D_001ACFF4.value = func_092E28(D_001ACFEC.value, D_001ACFF0.value, 0, 0, 1, 0);
            }
            D_001AD070 = 10;
        } else if (status == 4) {
            D_001AD070 = 10;
        }
        break;
    }
}
