/* RAC5 role
 * Symbol: func_0C7BB0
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
 *   func_1257F0 opens a stream, func_125978 returns its state, func_125868
 *   reads, func_1258E8 seeks and func_0C7B70 closes the stream and clears the
 *   state word D_002184B8. func_0A8EC8 is the texture upload from memory, and
 *   D_0034397C receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C7BB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C7BB0 */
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

extern char D_0022C5C8[];
extern char D_0022C5E0[];
extern Word D_00218434;
extern Word D_00218438;
extern Word D_0021843C;
extern int D_00218440;
extern int D_00218444;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Pak *D_00218448 __asm__("D_00218448");
extern Word D_0021844C;
extern Word D_00218450;
extern unsigned int D_00218454;
extern unsigned char D_00218458[];
extern Slot D_00218468[];
extern int D_002184B8;
extern File D_002184BC;
extern Pak *D_0034397C;

extern unsigned int func_0A8EC8(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0C7B70(File *file);
extern unsigned int func_1257F0(char *path);
extern int func_125868(unsigned int handle, unsigned int target, unsigned int size);
extern int func_1258E8(unsigned int handle, unsigned int offset, int origin);
extern int func_125978(unsigned int handle);
extern void func_1259A0(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_125978(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_125868(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_1258E8(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_1259A0(file->handle);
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

void func_0C7BB0(void)
{
    Pak *pak = (Pak *)D_00218450.value;
    int status;

    switch (D_002184B8) {
    case 0:
        break;
    case 1:
        D_002184BC.handle = func_1257F0(D_0022C5C8);
        if (D_002184BC.handle != 0xFFFFFFFF)
            D_002184B8 = 2;
        else
            func_0C7B70(&D_002184BC);
        break;
    case 2:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            if (Read(&D_002184BC, D_00218450.value, 0x18))
                D_002184B8 = 3;
            else
                func_0C7B70(&D_002184BC);
        } else if (status == 4) {
            func_0C7B70(&D_002184BC);
        }
        break;
    case 3:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_002184BC, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0C7B70(&D_002184BC);
            else
                D_002184B8 = 4;
        } else if (status == 4) {
            func_0C7B70(&D_002184BC);
        }
        break;
    case 4:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_002184BC, D_00218450.value + start, pak->entries[i].offset - start))
                D_002184B8 = 5;
            else
                func_0C7B70(&D_002184BC);
        } else if (status == 4) {
            func_0C7B70(&D_002184BC);
        }
        break;
    case 5:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_002184BC, D_00218454, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_002184B8 = 6;
            else
                func_0C7B70(&D_002184BC);
        } else if (status == 4) {
            func_0C7B70(&D_002184BC);
        }
        break;
    case 6:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_002184BC);
            D_002184BC.handle = func_1257F0(D_0022C5E0);
            if (D_002184BC.handle == 0xFFFFFFFF) {
                func_0C7B70(&D_002184BC);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_00218450.value;
            }
            delta = D_00218454 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_00218448 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_00218454;
            D_0021844C.value = available - (unsigned int)D_00218448;
            pak->entries[0].offset = func_0A8EC8(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_00218468[slot].picture].offset = func_0A8EC8(pak->entries[D_00218468[slot].picture].offset, pak->entries[D_00218468[slot].picture].size, 0, 0, 1, 0);
            D_0034397C = pak;
            D_002184B8 = 7;
        } else if (status == 4) {
            func_0C7B70(&D_002184BC);
        }
        break;
    case 7:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            if (Read(&D_002184BC, (unsigned int)D_00218448, 0x18))
                D_002184B8 = 8;
            else
                func_0C7B70(&D_002184BC);
        } else if (status == 4) {
            func_0C7B70(&D_002184BC);
        }
        break;
    case 8:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            if (D_00218448->entries[0].offset > 0x20800 || !Read(&D_002184BC, (unsigned int)&D_00218448->entries[1], D_00218448->entries[0].offset - 0x18))
                func_0C7B70(&D_002184BC);
            else
                D_002184B8 = 9;
        } else if (status == 4) {
            func_0C7B70(&D_002184BC);
        }
        break;
    case 9:
        status = GetStatus(&D_002184BC);
        if (status == 3)
            D_002184B8 = 10;
        else if (status == 4)
            func_0C7B70(&D_002184BC);
        break;
    case 10:
        if (D_00218444 != -1 && D_00218444 != D_00218440) {
            D_00218434.value = 0;
            D_00218438.value = 0;
            D_0021843C.value = 0;
            D_00218440 = D_00218444;
            if (D_00218440 >= D_00218448->count) {
                D_00218444 = -1;
                break;
            }
            if (D_00218448->entries[0].offset + D_00218448->entries[D_00218458[D_00218440]].size > D_0021844C.value) {
                D_00218444 = -1;
                break;
            }
            if (!Seek(&D_002184BC, D_00218448->entries[D_00218458[D_00218440]].offset)) {
                D_00218444 = -1;
                break;
            }
            D_002184B8 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            if (Read(&D_002184BC, (unsigned int)D_00218448 + D_00218448->entries[0].offset, D_00218448->entries[D_00218458[D_00218440]].size))
                D_002184B8 = 12;
            else
                func_0C7B70(&D_002184BC);
        } else if (status == 4) {
            D_002184B8 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_002184BC);
        if (status == 3) {
            if (D_00218440 == D_00218444) {
                D_00218434.value = (unsigned int)D_00218448 + D_00218448->entries[0].offset;
                D_00218438.value = D_00218448->entries[D_00218458[D_00218440]].size;
                D_0021843C.value = func_0A8EC8(D_00218434.value, D_00218438.value, 0, 0, 1, 0);
            }
            D_002184B8 = 10;
        } else if (status == 4) {
            D_002184B8 = 10;
        }
        break;
    }
}
