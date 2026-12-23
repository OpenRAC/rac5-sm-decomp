/* RAC5 role
 * Symbol: func_09BD80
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
 *   func_0D37D8 opens a stream, func_0D3960 returns its state, func_0D3850
 *   reads, func_0D38D0 seeks and func_09BD40 closes the stream and clears the
 *   state word D_0010F750. func_07D520 is the texture upload from memory, and
 *   D_0019A8FC receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x09BD80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x09BD80 */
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

extern char D_00128A08[];
extern char D_00128A20[];
extern Word D_0010F6CC;
extern Word D_0010F6D0;
extern Word D_0010F6D4;
extern int D_0010F6D8;
extern int D_0010F6DC;
extern Pak *D_0010F6E0;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Word D_0010F6E4 __asm__("D_0010F6E4");
extern Word D_0010F6E8;
extern unsigned int D_0010F6EC;
extern unsigned char D_0010F6F0[];
extern Slot D_0010F700[];
extern int D_0010F750;
extern File D_0010F754;
extern Pak *D_0019A8FC;

extern unsigned int func_07D520(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_09BD40(File *file);
extern unsigned int func_0D37D8(char *path);
extern int func_0D3850(unsigned int handle, unsigned int target, unsigned int size);
extern int func_0D38D0(unsigned int handle, unsigned int offset, int origin);
extern int func_0D3960(unsigned int handle);
extern void func_0D3988(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_0D3960(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_0D3850(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_0D38D0(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_0D3988(file->handle);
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

void func_09BD80(void)
{
    Pak *pak = (Pak *)D_0010F6E8.value;
    int status;

    switch (D_0010F750) {
    case 0:
        break;
    case 1:
        D_0010F754.handle = func_0D37D8(D_00128A08);
        if (D_0010F754.handle != 0xFFFFFFFF)
            D_0010F750 = 2;
        else
            func_09BD40(&D_0010F754);
        break;
    case 2:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            if (Read(&D_0010F754, D_0010F6E8.value, 0x18))
                D_0010F750 = 3;
            else
                func_09BD40(&D_0010F754);
        } else if (status == 4) {
            func_09BD40(&D_0010F754);
        }
        break;
    case 3:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_0010F754, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_09BD40(&D_0010F754);
            else
                D_0010F750 = 4;
        } else if (status == 4) {
            func_09BD40(&D_0010F754);
        }
        break;
    case 4:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_0010F754, D_0010F6E8.value + start, pak->entries[i].offset - start))
                D_0010F750 = 5;
            else
                func_09BD40(&D_0010F754);
        } else if (status == 4) {
            func_09BD40(&D_0010F754);
        }
        break;
    case 5:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_0010F754, D_0010F6EC, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_0010F750 = 6;
            else
                func_09BD40(&D_0010F754);
        } else if (status == 4) {
            func_09BD40(&D_0010F754);
        }
        break;
    case 6:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_0010F754);
            D_0010F754.handle = func_0D37D8(D_00128A20);
            if (D_0010F754.handle == 0xFFFFFFFF) {
                func_09BD40(&D_0010F754);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_0010F6E8.value;
            }
            delta = D_0010F6EC - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_0010F6E0 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_0010F6EC;
            D_0010F6E4.value = available - (unsigned int)D_0010F6E0;
            pak->entries[0].offset = func_07D520(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_0010F700[slot].picture].offset = func_07D520(pak->entries[D_0010F700[slot].picture].offset, pak->entries[D_0010F700[slot].picture].size, 0, 0, 1, 0);
            D_0019A8FC = pak;
            D_0010F750 = 7;
        } else if (status == 4) {
            func_09BD40(&D_0010F754);
        }
        break;
    case 7:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            if (Read(&D_0010F754, (unsigned int)D_0010F6E0, 0x18))
                D_0010F750 = 8;
            else
                func_09BD40(&D_0010F754);
        } else if (status == 4) {
            func_09BD40(&D_0010F754);
        }
        break;
    case 8:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            if (D_0010F6E0->entries[0].offset > 0x20800 || !Read(&D_0010F754, (unsigned int)&D_0010F6E0->entries[1], D_0010F6E0->entries[0].offset - 0x18))
                func_09BD40(&D_0010F754);
            else
                D_0010F750 = 9;
        } else if (status == 4) {
            func_09BD40(&D_0010F754);
        }
        break;
    case 9:
        status = GetStatus(&D_0010F754);
        if (status == 3)
            D_0010F750 = 10;
        else if (status == 4)
            func_09BD40(&D_0010F754);
        break;
    case 10:
        if (D_0010F6DC != -1 && D_0010F6DC != D_0010F6D8) {
            D_0010F6CC.value = 0;
            D_0010F6D0.value = 0;
            D_0010F6D4.value = 0;
            D_0010F6D8 = D_0010F6DC;
            if (D_0010F6D8 >= D_0010F6E0->count) {
                D_0010F6DC = -1;
                break;
            }
            if (D_0010F6E0->entries[0].offset + D_0010F6E0->entries[D_0010F6F0[D_0010F6D8]].size > D_0010F6E4.value) {
                D_0010F6DC = -1;
                break;
            }
            if (!Seek(&D_0010F754, D_0010F6E0->entries[D_0010F6F0[D_0010F6D8]].offset)) {
                D_0010F6DC = -1;
                break;
            }
            D_0010F750 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            if (Read(&D_0010F754, (unsigned int)D_0010F6E0 + D_0010F6E0->entries[0].offset, D_0010F6E0->entries[D_0010F6F0[D_0010F6D8]].size))
                D_0010F750 = 12;
            else
                func_09BD40(&D_0010F754);
        } else if (status == 4) {
            D_0010F750 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_0010F754);
        if (status == 3) {
            if (D_0010F6D8 == D_0010F6DC) {
                D_0010F6CC.value = (unsigned int)D_0010F6E0 + D_0010F6E0->entries[0].offset;
                D_0010F6D0.value = D_0010F6E0->entries[D_0010F6F0[D_0010F6D8]].size;
                D_0010F6D4.value = func_07D520(D_0010F6CC.value, D_0010F6D0.value, 0, 0, 1, 0);
            }
            D_0010F750 = 10;
        } else if (status == 4) {
            D_0010F750 = 10;
        }
        break;
    }
}
