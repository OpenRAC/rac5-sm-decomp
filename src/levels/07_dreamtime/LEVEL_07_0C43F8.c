/* RAC5 role
 * Symbol: func_0C43F8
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
 *   func_11D2D8 opens a stream, func_11D460 returns its state, func_11D350
 *   reads, func_11D3D0 seeks and func_0C43B8 closes the stream and clears the
 *   state word D_002132F8. func_0A5CB8 is the texture upload from memory, and
 *   D_0033EA7C receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C43F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C43F8 */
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

extern char D_00227948[];
extern char D_00227960[];
extern Word D_00213274;
extern Word D_00213278;
extern Word D_0021327C;
extern int D_00213280;
extern int D_00213284;
extern Pak *D_00213288;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Word D_0021328C __asm__("D_0021328C");
extern Word D_00213290;
extern unsigned int D_00213294;
extern unsigned char D_00213298[];
extern Slot D_002132A8[];
extern int D_002132F8;
extern File D_002132FC;
extern Pak *D_0033EA7C;

extern unsigned int func_0A5CB8(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0C43B8(File *file);
extern unsigned int func_11D2D8(char *path);
extern int func_11D350(unsigned int handle, unsigned int target, unsigned int size);
extern int func_11D3D0(unsigned int handle, unsigned int offset, int origin);
extern int func_11D460(unsigned int handle);
extern void func_11D488(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_11D460(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_11D350(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_11D3D0(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_11D488(file->handle);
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

void func_0C43F8(void)
{
    Pak *pak = (Pak *)D_00213290.value;
    int status;

    switch (D_002132F8) {
    case 0:
        break;
    case 1:
        D_002132FC.handle = func_11D2D8(D_00227948);
        if (D_002132FC.handle != 0xFFFFFFFF)
            D_002132F8 = 2;
        else
            func_0C43B8(&D_002132FC);
        break;
    case 2:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            if (Read(&D_002132FC, D_00213290.value, 0x18))
                D_002132F8 = 3;
            else
                func_0C43B8(&D_002132FC);
        } else if (status == 4) {
            func_0C43B8(&D_002132FC);
        }
        break;
    case 3:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_002132FC, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0C43B8(&D_002132FC);
            else
                D_002132F8 = 4;
        } else if (status == 4) {
            func_0C43B8(&D_002132FC);
        }
        break;
    case 4:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_002132FC, D_00213290.value + start, pak->entries[i].offset - start))
                D_002132F8 = 5;
            else
                func_0C43B8(&D_002132FC);
        } else if (status == 4) {
            func_0C43B8(&D_002132FC);
        }
        break;
    case 5:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_002132FC, D_00213294, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_002132F8 = 6;
            else
                func_0C43B8(&D_002132FC);
        } else if (status == 4) {
            func_0C43B8(&D_002132FC);
        }
        break;
    case 6:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_002132FC);
            D_002132FC.handle = func_11D2D8(D_00227960);
            if (D_002132FC.handle == 0xFFFFFFFF) {
                func_0C43B8(&D_002132FC);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_00213290.value;
            }
            delta = D_00213294 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_00213288 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_00213294;
            D_0021328C.value = available - (unsigned int)D_00213288;
            pak->entries[0].offset = func_0A5CB8(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_002132A8[slot].picture].offset = func_0A5CB8(pak->entries[D_002132A8[slot].picture].offset, pak->entries[D_002132A8[slot].picture].size, 0, 0, 1, 0);
            D_0033EA7C = pak;
            D_002132F8 = 7;
        } else if (status == 4) {
            func_0C43B8(&D_002132FC);
        }
        break;
    case 7:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            if (Read(&D_002132FC, (unsigned int)D_00213288, 0x18))
                D_002132F8 = 8;
            else
                func_0C43B8(&D_002132FC);
        } else if (status == 4) {
            func_0C43B8(&D_002132FC);
        }
        break;
    case 8:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            if (D_00213288->entries[0].offset > 0x20800 || !Read(&D_002132FC, (unsigned int)&D_00213288->entries[1], D_00213288->entries[0].offset - 0x18))
                func_0C43B8(&D_002132FC);
            else
                D_002132F8 = 9;
        } else if (status == 4) {
            func_0C43B8(&D_002132FC);
        }
        break;
    case 9:
        status = GetStatus(&D_002132FC);
        if (status == 3)
            D_002132F8 = 10;
        else if (status == 4)
            func_0C43B8(&D_002132FC);
        break;
    case 10:
        if (D_00213284 != -1 && D_00213284 != D_00213280) {
            D_00213274.value = 0;
            D_00213278.value = 0;
            D_0021327C.value = 0;
            D_00213280 = D_00213284;
            if (D_00213280 >= D_00213288->count) {
                D_00213284 = -1;
                break;
            }
            if (D_00213288->entries[0].offset + D_00213288->entries[D_00213298[D_00213280]].size > D_0021328C.value) {
                D_00213284 = -1;
                break;
            }
            if (!Seek(&D_002132FC, D_00213288->entries[D_00213298[D_00213280]].offset)) {
                D_00213284 = -1;
                break;
            }
            D_002132F8 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            if (Read(&D_002132FC, (unsigned int)D_00213288 + D_00213288->entries[0].offset, D_00213288->entries[D_00213298[D_00213280]].size))
                D_002132F8 = 12;
            else
                func_0C43B8(&D_002132FC);
        } else if (status == 4) {
            D_002132F8 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_002132FC);
        if (status == 3) {
            if (D_00213280 == D_00213284) {
                D_00213274.value = (unsigned int)D_00213288 + D_00213288->entries[0].offset;
                D_00213278.value = D_00213288->entries[D_00213298[D_00213280]].size;
                D_0021327C.value = func_0A5CB8(D_00213274.value, D_00213278.value, 0, 0, 1, 0);
            }
            D_002132F8 = 10;
        } else if (status == 4) {
            D_002132F8 = 10;
        }
        break;
    }
}
