/* RAC5 role
 * Symbol: func_0C0940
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
 *   func_1162A8 opens a stream, func_116430 returns its state, func_116320
 *   reads, func_1163A0 seeks and func_0C0900 closes the stream and clears the
 *   state word D_001EE378. func_0A2278 is the texture upload from memory, and
 *   D_0031503C receives the finished picture table that the drawing function
 *   reads.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C0940; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C0940 */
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

extern char D_00201B48[];
extern char D_00201B60[];
extern Word D_001EE2F4;
extern Word D_001EE2F8;
extern Word D_001EE2FC;
extern int D_001EE300;
extern int D_001EE304;
extern Pak *D_001EE308;
extern Word D_001EE30C;
extern Word D_001EE310;
extern unsigned int D_001EE314;
extern unsigned char D_001EE318[];
extern Slot D_001EE328[];
extern int D_001EE378;
extern File D_001EE37C;
extern Pak *D_0031503C;

extern unsigned int func_0A2278(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0C0900(File *file);
extern unsigned int func_1162A8(char *path);
extern int func_116320(unsigned int handle, unsigned int target, unsigned int size);
extern int func_1163A0(unsigned int handle, unsigned int offset, int origin);
extern int func_116430(unsigned int handle);
extern void func_116458(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_116430(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_116320(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_1163A0(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_116458(file->handle);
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

void func_0C0940(void)
{
    Pak *pak = (Pak *)D_001EE310.value;
    int status;

    switch (D_001EE378) {
    case 0:
        break;
    case 1:
        D_001EE37C.handle = func_1162A8(D_00201B48);
        if (D_001EE37C.handle != 0xFFFFFFFF)
            D_001EE378 = 2;
        else
            func_0C0900(&D_001EE37C);
        break;
    case 2:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            if (Read(&D_001EE37C, D_001EE310.value, 0x18))
                D_001EE378 = 3;
            else
                func_0C0900(&D_001EE37C);
        } else if (status == 4) {
            func_0C0900(&D_001EE37C);
        }
        break;
    case 3:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001EE37C, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0C0900(&D_001EE37C);
            else
                D_001EE378 = 4;
        } else if (status == 4) {
            func_0C0900(&D_001EE37C);
        }
        break;
    case 4:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001EE37C, D_001EE310.value + start, pak->entries[i].offset - start))
                D_001EE378 = 5;
            else
                func_0C0900(&D_001EE37C);
        } else if (status == 4) {
            func_0C0900(&D_001EE37C);
        }
        break;
    case 5:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001EE37C, D_001EE314, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001EE378 = 6;
            else
                func_0C0900(&D_001EE37C);
        } else if (status == 4) {
            func_0C0900(&D_001EE37C);
        }
        break;
    case 6:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001EE37C);
            D_001EE37C.handle = func_1162A8(D_00201B60);
            if (D_001EE37C.handle == 0xFFFFFFFF) {
                func_0C0900(&D_001EE37C);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001EE310.value;
            }
            delta = D_001EE314 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001EE308 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001EE314;
            D_001EE30C.value = available - (unsigned int)D_001EE308;
            pak->entries[0].offset = func_0A2278(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001EE328[slot].picture].offset = func_0A2278(pak->entries[D_001EE328[slot].picture].offset, pak->entries[D_001EE328[slot].picture].size, 0, 0, 1, 0);
            D_0031503C = pak;
            D_001EE378 = 7;
        } else if (status == 4) {
            func_0C0900(&D_001EE37C);
        }
        break;
    case 7:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            if (Read(&D_001EE37C, (unsigned int)D_001EE308, 0x18))
                D_001EE378 = 8;
            else
                func_0C0900(&D_001EE37C);
        } else if (status == 4) {
            func_0C0900(&D_001EE37C);
        }
        break;
    case 8:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            if (D_001EE308->entries[0].offset > 0x20800 || !Read(&D_001EE37C, (unsigned int)&D_001EE308->entries[1], D_001EE308->entries[0].offset - 0x18))
                func_0C0900(&D_001EE37C);
            else
                D_001EE378 = 9;
        } else if (status == 4) {
            func_0C0900(&D_001EE37C);
        }
        break;
    case 9:
        status = GetStatus(&D_001EE37C);
        if (status == 3)
            D_001EE378 = 10;
        else if (status == 4)
            func_0C0900(&D_001EE37C);
        break;
    case 10:
        if (D_001EE304 != -1 && D_001EE304 != D_001EE300) {
            D_001EE2F4.value = 0;
            D_001EE2F8.value = 0;
            D_001EE2FC.value = 0;
            D_001EE300 = D_001EE304;
            if (D_001EE300 >= D_001EE308->count) {
                D_001EE304 = -1;
                break;
            }
            if (D_001EE308->entries[0].offset + D_001EE308->entries[D_001EE318[D_001EE300]].size > D_001EE30C.value) {
                D_001EE304 = -1;
                break;
            }
            if (!Seek(&D_001EE37C, D_001EE308->entries[D_001EE318[D_001EE300]].offset)) {
                D_001EE304 = -1;
                break;
            }
            D_001EE378 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            if (Read(&D_001EE37C, (unsigned int)D_001EE308 + D_001EE308->entries[0].offset, D_001EE308->entries[D_001EE318[D_001EE300]].size))
                D_001EE378 = 12;
            else
                func_0C0900(&D_001EE37C);
        } else if (status == 4) {
            D_001EE378 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001EE37C);
        if (status == 3) {
            if (D_001EE300 == D_001EE304) {
                D_001EE2F4.value = (unsigned int)D_001EE308 + D_001EE308->entries[0].offset;
                D_001EE2F8.value = D_001EE308->entries[D_001EE318[D_001EE300]].size;
                D_001EE2FC.value = func_0A2278(D_001EE2F4.value, D_001EE2F8.value, 0, 0, 1, 0);
            }
            D_001EE378 = 10;
        } else if (status == 4) {
            D_001EE378 = 10;
        }
        break;
    }
}
