/* RAC5 role
 * Symbol: func_0CD2C0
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
 *   func_12AA28 opens a stream, func_12ABB0 returns its state, func_12AAA0
 *   reads, func_12AB20 seeks and func_0CD280 closes the stream and clears the
 *   state word D_00247EB8. func_0AE5B0 is the texture upload from memory, and
 *   D_003783FC receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0CD2C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0CD2C0 */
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

extern char D_0025C8C8[];
extern char D_0025C8E0[];
extern Word D_00247E34;
extern Word D_00247E38;
extern Word D_00247E3C;
extern int D_00247E40;
extern int D_00247E44;
extern Pak *D_00247E48;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Word D_00247E4C __asm__("D_00247E4C");
extern Word D_00247E50;
extern unsigned int D_00247E54;
extern unsigned char D_00247E58[];
extern Slot D_00247E68[];
extern int D_00247EB8;
extern File D_00247EBC;
extern Pak *D_003783FC;

extern unsigned int func_0AE5B0(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0CD280(File *file);
extern unsigned int func_12AA28(char *path);
extern int func_12AAA0(unsigned int handle, unsigned int target, unsigned int size);
extern int func_12AB20(unsigned int handle, unsigned int offset, int origin);
extern int func_12ABB0(unsigned int handle);
extern void func_12ABD8(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_12ABB0(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_12AAA0(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_12AB20(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_12ABD8(file->handle);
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

void func_0CD2C0(void)
{
    Pak *pak = (Pak *)D_00247E50.value;
    int status;

    switch (D_00247EB8) {
    case 0:
        break;
    case 1:
        D_00247EBC.handle = func_12AA28(D_0025C8C8);
        if (D_00247EBC.handle != 0xFFFFFFFF)
            D_00247EB8 = 2;
        else
            func_0CD280(&D_00247EBC);
        break;
    case 2:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            if (Read(&D_00247EBC, D_00247E50.value, 0x18))
                D_00247EB8 = 3;
            else
                func_0CD280(&D_00247EBC);
        } else if (status == 4) {
            func_0CD280(&D_00247EBC);
        }
        break;
    case 3:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_00247EBC, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0CD280(&D_00247EBC);
            else
                D_00247EB8 = 4;
        } else if (status == 4) {
            func_0CD280(&D_00247EBC);
        }
        break;
    case 4:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_00247EBC, D_00247E50.value + start, pak->entries[i].offset - start))
                D_00247EB8 = 5;
            else
                func_0CD280(&D_00247EBC);
        } else if (status == 4) {
            func_0CD280(&D_00247EBC);
        }
        break;
    case 5:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_00247EBC, D_00247E54, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_00247EB8 = 6;
            else
                func_0CD280(&D_00247EBC);
        } else if (status == 4) {
            func_0CD280(&D_00247EBC);
        }
        break;
    case 6:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_00247EBC);
            D_00247EBC.handle = func_12AA28(D_0025C8E0);
            if (D_00247EBC.handle == 0xFFFFFFFF) {
                func_0CD280(&D_00247EBC);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_00247E50.value;
            }
            delta = D_00247E54 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_00247E48 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_00247E54;
            D_00247E4C.value = available - (unsigned int)D_00247E48;
            pak->entries[0].offset = func_0AE5B0(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_00247E68[slot].picture].offset = func_0AE5B0(pak->entries[D_00247E68[slot].picture].offset, pak->entries[D_00247E68[slot].picture].size, 0, 0, 1, 0);
            D_003783FC = pak;
            D_00247EB8 = 7;
        } else if (status == 4) {
            func_0CD280(&D_00247EBC);
        }
        break;
    case 7:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            if (Read(&D_00247EBC, (unsigned int)D_00247E48, 0x18))
                D_00247EB8 = 8;
            else
                func_0CD280(&D_00247EBC);
        } else if (status == 4) {
            func_0CD280(&D_00247EBC);
        }
        break;
    case 8:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            if (D_00247E48->entries[0].offset > 0x20800 || !Read(&D_00247EBC, (unsigned int)&D_00247E48->entries[1], D_00247E48->entries[0].offset - 0x18))
                func_0CD280(&D_00247EBC);
            else
                D_00247EB8 = 9;
        } else if (status == 4) {
            func_0CD280(&D_00247EBC);
        }
        break;
    case 9:
        status = GetStatus(&D_00247EBC);
        if (status == 3)
            D_00247EB8 = 10;
        else if (status == 4)
            func_0CD280(&D_00247EBC);
        break;
    case 10:
        if (D_00247E44 != -1 && D_00247E44 != D_00247E40) {
            D_00247E34.value = 0;
            D_00247E38.value = 0;
            D_00247E3C.value = 0;
            D_00247E40 = D_00247E44;
            if (D_00247E40 >= D_00247E48->count) {
                D_00247E44 = -1;
                break;
            }
            if (D_00247E48->entries[0].offset + D_00247E48->entries[D_00247E58[D_00247E40]].size > D_00247E4C.value) {
                D_00247E44 = -1;
                break;
            }
            if (!Seek(&D_00247EBC, D_00247E48->entries[D_00247E58[D_00247E40]].offset)) {
                D_00247E44 = -1;
                break;
            }
            D_00247EB8 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            if (Read(&D_00247EBC, (unsigned int)D_00247E48 + D_00247E48->entries[0].offset, D_00247E48->entries[D_00247E58[D_00247E40]].size))
                D_00247EB8 = 12;
            else
                func_0CD280(&D_00247EBC);
        } else if (status == 4) {
            D_00247EB8 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_00247EBC);
        if (status == 3) {
            if (D_00247E40 == D_00247E44) {
                D_00247E34.value = (unsigned int)D_00247E48 + D_00247E48->entries[0].offset;
                D_00247E38.value = D_00247E48->entries[D_00247E58[D_00247E40]].size;
                D_00247E3C.value = func_0AE5B0(D_00247E34.value, D_00247E38.value, 0, 0, 1, 0);
            }
            D_00247EB8 = 10;
        } else if (status == 4) {
            D_00247EB8 = 10;
        }
        break;
    }
}
