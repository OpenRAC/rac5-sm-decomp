/* RAC5 role
 * Symbol: func_0BBC60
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
 *   func_1104F0 opens a stream, func_110678 returns its state, func_110568
 *   reads, func_1105E8 seeks and func_0BBC20 closes the stream and clears the
 *   state word D_001CFC78. func_09D530 is the texture upload from memory, and
 *   D_002F503C receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0BBC60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0BBC60 */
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

extern char D_001E39C8[];
extern char D_001E39E0[];
extern Word D_001CFBF4;
extern Word D_001CFBF8;
extern Word D_001CFBFC;
extern int D_001CFC00;
extern int D_001CFC04;
extern Pak *D_001CFC08;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Word D_001CFC0C __asm__("D_001CFC0C");
extern Word D_001CFC10;
extern unsigned int D_001CFC14;
extern unsigned char D_001CFC18[];
extern Slot D_001CFC28[];
extern int D_001CFC78;
extern File D_001CFC7C;
extern Pak *D_002F503C;

extern unsigned int func_09D530(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0BBC20(File *file);
extern unsigned int func_1104F0(char *path);
extern int func_110568(unsigned int handle, unsigned int target, unsigned int size);
extern int func_1105E8(unsigned int handle, unsigned int offset, int origin);
extern int func_110678(unsigned int handle);
extern void func_1106A0(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_110678(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_110568(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_1105E8(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_1106A0(file->handle);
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

void func_0BBC60(void)
{
    Pak *pak = (Pak *)D_001CFC10.value;
    int status;

    switch (D_001CFC78) {
    case 0:
        break;
    case 1:
        D_001CFC7C.handle = func_1104F0(D_001E39C8);
        if (D_001CFC7C.handle != 0xFFFFFFFF)
            D_001CFC78 = 2;
        else
            func_0BBC20(&D_001CFC7C);
        break;
    case 2:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            if (Read(&D_001CFC7C, D_001CFC10.value, 0x18))
                D_001CFC78 = 3;
            else
                func_0BBC20(&D_001CFC7C);
        } else if (status == 4) {
            func_0BBC20(&D_001CFC7C);
        }
        break;
    case 3:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001CFC7C, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0BBC20(&D_001CFC7C);
            else
                D_001CFC78 = 4;
        } else if (status == 4) {
            func_0BBC20(&D_001CFC7C);
        }
        break;
    case 4:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001CFC7C, D_001CFC10.value + start, pak->entries[i].offset - start))
                D_001CFC78 = 5;
            else
                func_0BBC20(&D_001CFC7C);
        } else if (status == 4) {
            func_0BBC20(&D_001CFC7C);
        }
        break;
    case 5:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001CFC7C, D_001CFC14, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001CFC78 = 6;
            else
                func_0BBC20(&D_001CFC7C);
        } else if (status == 4) {
            func_0BBC20(&D_001CFC7C);
        }
        break;
    case 6:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001CFC7C);
            D_001CFC7C.handle = func_1104F0(D_001E39E0);
            if (D_001CFC7C.handle == 0xFFFFFFFF) {
                func_0BBC20(&D_001CFC7C);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001CFC10.value;
            }
            delta = D_001CFC14 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001CFC08 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001CFC14;
            D_001CFC0C.value = available - (unsigned int)D_001CFC08;
            pak->entries[0].offset = func_09D530(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001CFC28[slot].picture].offset = func_09D530(pak->entries[D_001CFC28[slot].picture].offset, pak->entries[D_001CFC28[slot].picture].size, 0, 0, 1, 0);
            D_002F503C = pak;
            D_001CFC78 = 7;
        } else if (status == 4) {
            func_0BBC20(&D_001CFC7C);
        }
        break;
    case 7:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            if (Read(&D_001CFC7C, (unsigned int)D_001CFC08, 0x18))
                D_001CFC78 = 8;
            else
                func_0BBC20(&D_001CFC7C);
        } else if (status == 4) {
            func_0BBC20(&D_001CFC7C);
        }
        break;
    case 8:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            if (D_001CFC08->entries[0].offset > 0x20800 || !Read(&D_001CFC7C, (unsigned int)&D_001CFC08->entries[1], D_001CFC08->entries[0].offset - 0x18))
                func_0BBC20(&D_001CFC7C);
            else
                D_001CFC78 = 9;
        } else if (status == 4) {
            func_0BBC20(&D_001CFC7C);
        }
        break;
    case 9:
        status = GetStatus(&D_001CFC7C);
        if (status == 3)
            D_001CFC78 = 10;
        else if (status == 4)
            func_0BBC20(&D_001CFC7C);
        break;
    case 10:
        if (D_001CFC04 != -1 && D_001CFC04 != D_001CFC00) {
            D_001CFBF4.value = 0;
            D_001CFBF8.value = 0;
            D_001CFBFC.value = 0;
            D_001CFC00 = D_001CFC04;
            if (D_001CFC00 >= D_001CFC08->count) {
                D_001CFC04 = -1;
                break;
            }
            if (D_001CFC08->entries[0].offset + D_001CFC08->entries[D_001CFC18[D_001CFC00]].size > D_001CFC0C.value) {
                D_001CFC04 = -1;
                break;
            }
            if (!Seek(&D_001CFC7C, D_001CFC08->entries[D_001CFC18[D_001CFC00]].offset)) {
                D_001CFC04 = -1;
                break;
            }
            D_001CFC78 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            if (Read(&D_001CFC7C, (unsigned int)D_001CFC08 + D_001CFC08->entries[0].offset, D_001CFC08->entries[D_001CFC18[D_001CFC00]].size))
                D_001CFC78 = 12;
            else
                func_0BBC20(&D_001CFC7C);
        } else if (status == 4) {
            D_001CFC78 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001CFC7C);
        if (status == 3) {
            if (D_001CFC00 == D_001CFC04) {
                D_001CFBF4.value = (unsigned int)D_001CFC08 + D_001CFC08->entries[0].offset;
                D_001CFBF8.value = D_001CFC08->entries[D_001CFC18[D_001CFC00]].size;
                D_001CFBFC.value = func_09D530(D_001CFBF4.value, D_001CFBF8.value, 0, 0, 1, 0);
            }
            D_001CFC78 = 10;
        } else if (status == 4) {
            D_001CFC78 = 10;
        }
        break;
    }
}
