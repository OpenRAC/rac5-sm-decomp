/* RAC5 role
 * Symbol: func_0BF648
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
 *   func_113678 opens a stream, func_113800 returns its state, func_1136F0
 *   reads, func_113770 seeks and func_0BF608 closes the stream and clears the
 *   state word D_001E8DF8. func_0A0F68 is the texture upload from memory, and
 *   D_003108FC receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BF648; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BF648 */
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

extern char D_001FC848[];
extern char D_001FC860[];
extern Word D_001E8D74;
extern Word D_001E8D78;
extern Word D_001E8D7C;
extern int D_001E8D80;
extern int D_001E8D84;
extern Pak *D_001E8D88;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Word D_001E8D8C __asm__("D_001E8D8C");
extern Word D_001E8D90;
extern unsigned int D_001E8D94;
extern unsigned char D_001E8D98[];
extern Slot D_001E8DA8[];
extern int D_001E8DF8;
extern File D_001E8DFC;
extern Pak *D_003108FC;

extern unsigned int func_0A0F68(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0BF608(File *file);
extern unsigned int func_113678(char *path);
extern int func_1136F0(unsigned int handle, unsigned int target, unsigned int size);
extern int func_113770(unsigned int handle, unsigned int offset, int origin);
extern int func_113800(unsigned int handle);
extern void func_113828(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_113800(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_1136F0(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_113770(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_113828(file->handle);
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

void func_0BF648(void)
{
    Pak *pak = (Pak *)D_001E8D90.value;
    int status;

    switch (D_001E8DF8) {
    case 0:
        break;
    case 1:
        D_001E8DFC.handle = func_113678(D_001FC848);
        if (D_001E8DFC.handle != 0xFFFFFFFF)
            D_001E8DF8 = 2;
        else
            func_0BF608(&D_001E8DFC);
        break;
    case 2:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            if (Read(&D_001E8DFC, D_001E8D90.value, 0x18))
                D_001E8DF8 = 3;
            else
                func_0BF608(&D_001E8DFC);
        } else if (status == 4) {
            func_0BF608(&D_001E8DFC);
        }
        break;
    case 3:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_001E8DFC, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0BF608(&D_001E8DFC);
            else
                D_001E8DF8 = 4;
        } else if (status == 4) {
            func_0BF608(&D_001E8DFC);
        }
        break;
    case 4:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_001E8DFC, D_001E8D90.value + start, pak->entries[i].offset - start))
                D_001E8DF8 = 5;
            else
                func_0BF608(&D_001E8DFC);
        } else if (status == 4) {
            func_0BF608(&D_001E8DFC);
        }
        break;
    case 5:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_001E8DFC, D_001E8D94, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_001E8DF8 = 6;
            else
                func_0BF608(&D_001E8DFC);
        } else if (status == 4) {
            func_0BF608(&D_001E8DFC);
        }
        break;
    case 6:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_001E8DFC);
            D_001E8DFC.handle = func_113678(D_001FC860);
            if (D_001E8DFC.handle == 0xFFFFFFFF) {
                func_0BF608(&D_001E8DFC);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_001E8D90.value;
            }
            delta = D_001E8D94 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_001E8D88 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_001E8D94;
            D_001E8D8C.value = available - (unsigned int)D_001E8D88;
            pak->entries[0].offset = func_0A0F68(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_001E8DA8[slot].picture].offset = func_0A0F68(pak->entries[D_001E8DA8[slot].picture].offset, pak->entries[D_001E8DA8[slot].picture].size, 0, 0, 1, 0);
            D_003108FC = pak;
            D_001E8DF8 = 7;
        } else if (status == 4) {
            func_0BF608(&D_001E8DFC);
        }
        break;
    case 7:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            if (Read(&D_001E8DFC, (unsigned int)D_001E8D88, 0x18))
                D_001E8DF8 = 8;
            else
                func_0BF608(&D_001E8DFC);
        } else if (status == 4) {
            func_0BF608(&D_001E8DFC);
        }
        break;
    case 8:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            if (D_001E8D88->entries[0].offset > 0x20800 || !Read(&D_001E8DFC, (unsigned int)&D_001E8D88->entries[1], D_001E8D88->entries[0].offset - 0x18))
                func_0BF608(&D_001E8DFC);
            else
                D_001E8DF8 = 9;
        } else if (status == 4) {
            func_0BF608(&D_001E8DFC);
        }
        break;
    case 9:
        status = GetStatus(&D_001E8DFC);
        if (status == 3)
            D_001E8DF8 = 10;
        else if (status == 4)
            func_0BF608(&D_001E8DFC);
        break;
    case 10:
        if (D_001E8D84 != -1 && D_001E8D84 != D_001E8D80) {
            D_001E8D74.value = 0;
            D_001E8D78.value = 0;
            D_001E8D7C.value = 0;
            D_001E8D80 = D_001E8D84;
            if (D_001E8D80 >= D_001E8D88->count) {
                D_001E8D84 = -1;
                break;
            }
            if (D_001E8D88->entries[0].offset + D_001E8D88->entries[D_001E8D98[D_001E8D80]].size > D_001E8D8C.value) {
                D_001E8D84 = -1;
                break;
            }
            if (!Seek(&D_001E8DFC, D_001E8D88->entries[D_001E8D98[D_001E8D80]].offset)) {
                D_001E8D84 = -1;
                break;
            }
            D_001E8DF8 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            if (Read(&D_001E8DFC, (unsigned int)D_001E8D88 + D_001E8D88->entries[0].offset, D_001E8D88->entries[D_001E8D98[D_001E8D80]].size))
                D_001E8DF8 = 12;
            else
                func_0BF608(&D_001E8DFC);
        } else if (status == 4) {
            D_001E8DF8 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_001E8DFC);
        if (status == 3) {
            if (D_001E8D80 == D_001E8D84) {
                D_001E8D74.value = (unsigned int)D_001E8D88 + D_001E8D88->entries[0].offset;
                D_001E8D78.value = D_001E8D88->entries[D_001E8D98[D_001E8D80]].size;
                D_001E8D7C.value = func_0A0F68(D_001E8D74.value, D_001E8D78.value, 0, 0, 1, 0);
            }
            D_001E8DF8 = 10;
        } else if (status == 4) {
            D_001E8DF8 = 10;
        }
        break;
    }
}
