/* RAC5 role
 * Symbol: func_0A29E0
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
 *   func_0DE5E8 opens a stream, func_0DE770 returns its state, func_0DE660
 *   reads, func_0DE6E0 seeks and func_0A29A0 closes the stream and clears the
 *   state word D_00153C78. func_0845B0 is the texture upload from memory, and
 *   D_002409BC receives the finished picture table that the drawing function
 *   reads.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0A29E0, LEVEL_21.REL + 0x0A29E0; 3
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0A29E0 */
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

extern char D_001673C8[];
extern char D_001673E0[];
extern Word D_00153BF4;
extern Word D_00153BF8;
extern Word D_00153BFC;
extern int D_00153C00;
extern int D_00153C04;
extern Pak *D_00153C08;
extern Word D_00153C0C;
extern Word D_00153C10;
extern unsigned int D_00153C14;
extern unsigned char D_00153C18[];
extern Slot D_00153C28[];
extern int D_00153C78;
extern File D_00153C7C;
extern Pak *D_002409BC;

extern unsigned int func_0845B0(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0A29A0(File *file);
extern unsigned int func_0DE5E8(char *path);
extern int func_0DE660(unsigned int handle, unsigned int target, unsigned int size);
extern int func_0DE6E0(unsigned int handle, unsigned int offset, int origin);
extern int func_0DE770(unsigned int handle);
extern void func_0DE798(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_0DE770(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_0DE660(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_0DE6E0(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_0DE798(file->handle);
}

static __inline__ unsigned int LoadPicture(unsigned int data, unsigned int size)
{
    return func_0845B0(data, size, 0, 0, 1, 0);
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

void func_0A29E0(void)
{
    Pak *pak = (Pak *)D_00153C10.value;
    int status;

    switch (D_00153C78) {
    case 0:
        break;
    case 1:
        D_00153C7C.handle = func_0DE5E8(D_001673C8);
        if (D_00153C7C.handle != 0xFFFFFFFF)
            D_00153C78 = 2;
        else
            func_0A29A0(&D_00153C7C);
        break;
    case 2:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            if (Read(&D_00153C7C, D_00153C10.value, 0x18))
                D_00153C78 = 3;
            else
                func_0A29A0(&D_00153C7C);
        } else if (status == 4) {
            func_0A29A0(&D_00153C7C);
        }
        break;
    case 3:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_00153C7C, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0A29A0(&D_00153C7C);
            else
                D_00153C78 = 4;
        } else if (status == 4) {
            func_0A29A0(&D_00153C7C);
        }
        break;
    case 4:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_00153C7C, D_00153C10.value + start, pak->entries[i].offset - start))
                D_00153C78 = 5;
            else
                func_0A29A0(&D_00153C7C);
        } else if (status == 4) {
            func_0A29A0(&D_00153C7C);
        }
        break;
    case 5:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_00153C7C, D_00153C14, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_00153C78 = 6;
            else
                func_0A29A0(&D_00153C7C);
        } else if (status == 4) {
            func_0A29A0(&D_00153C7C);
        }
        break;
    case 6:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_00153C7C);
            D_00153C7C.handle = func_0DE5E8(D_001673E0);
            if (D_00153C7C.handle == 0xFFFFFFFF) {
                func_0A29A0(&D_00153C7C);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_00153C10.value;
            }
            delta = D_00153C14 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_00153C08 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_00153C14;
            D_00153C0C.value = available - (unsigned int)D_00153C08;
            pak->entries[0].offset = LoadPicture(pak->entries[0].offset, pak->entries[0].size);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_00153C28[slot].picture].offset = LoadPicture(pak->entries[D_00153C28[slot].picture].offset, pak->entries[D_00153C28[slot].picture].size);
            D_002409BC = pak;
            D_00153C78 = 7;
        } else if (status == 4) {
            func_0A29A0(&D_00153C7C);
        }
        break;
    case 7:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            if (Read(&D_00153C7C, (unsigned int)D_00153C08, 0x18))
                D_00153C78 = 8;
            else
                func_0A29A0(&D_00153C7C);
        } else if (status == 4) {
            func_0A29A0(&D_00153C7C);
        }
        break;
    case 8:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            if (D_00153C08->entries[0].offset > 0x20800 || !Read(&D_00153C7C, (unsigned int)&D_00153C08->entries[1], D_00153C08->entries[0].offset - 0x18))
                func_0A29A0(&D_00153C7C);
            else
                D_00153C78 = 9;
        } else if (status == 4) {
            func_0A29A0(&D_00153C7C);
        }
        break;
    case 9:
        status = GetStatus(&D_00153C7C);
        if (status == 3)
            D_00153C78 = 10;
        else if (status == 4)
            func_0A29A0(&D_00153C7C);
        break;
    case 10:
        if (D_00153C04 != -1 && D_00153C04 != D_00153C00) {
            D_00153BF4.value = 0;
            D_00153BF8.value = 0;
            D_00153BFC.value = 0;
            D_00153C00 = D_00153C04;
            if (D_00153C00 >= D_00153C08->count) {
                D_00153C04 = -1;
                break;
            }
            if (D_00153C08->entries[0].offset + D_00153C08->entries[D_00153C18[D_00153C00]].size > D_00153C0C.value) {
                D_00153C04 = -1;
                break;
            }
            if (!Seek(&D_00153C7C, D_00153C08->entries[D_00153C18[D_00153C00]].offset)) {
                D_00153C04 = -1;
                break;
            }
            D_00153C78 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            if (Read(&D_00153C7C, (unsigned int)D_00153C08 + D_00153C08->entries[0].offset, D_00153C08->entries[D_00153C18[D_00153C00]].size))
                D_00153C78 = 12;
            else
                func_0A29A0(&D_00153C7C);
        } else if (status == 4) {
            D_00153C78 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_00153C7C);
        if (status == 3) {
            if (D_00153C00 == D_00153C04) {
                D_00153BF4.value = (unsigned int)D_00153C08 + D_00153C08->entries[0].offset;
                D_00153BF8.value = D_00153C08->entries[D_00153C18[D_00153C00]].size;
                D_00153BFC.value = LoadPicture(D_00153BF4.value, D_00153BF8.value);
            }
            D_00153C78 = 10;
        } else if (status == 4) {
            D_00153C78 = 10;
        }
        break;
    }
}
