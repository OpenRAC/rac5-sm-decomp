/* RAC5 role
 * Symbol: func_0B0848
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
 *   func_0F4748 opens a stream, func_0F48D0 returns its state, func_0F47C0
 *   reads, func_0F4840 seeks and func_0B0808 closes the stream and clears the
 *   state word D_0015E378. func_0922C8 is the texture upload from memory, and
 *   D_0027ED3C receives the finished picture table that the drawing function
 *   reads. The label of one variable is a guess and gives no instruction.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B0848; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B0848 */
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

extern char D_001700C8[];
extern char D_001700E0[];
extern Word D_0015E2F4;
extern Word D_0015E2F8;
extern Word D_0015E2FC;
extern int D_0015E300;
extern int D_0015E304;
/* FAKEMATCH: the label repeats the own name of the variable. It only changes how the compiler treats the address, which
 * decides the order of two saved addresses; without it 4 of 476 words differ. */
extern Pak *D_0015E308 __asm__("D_0015E308");
extern Word D_0015E30C;
extern Word D_0015E310;
extern unsigned int D_0015E314;
extern unsigned char D_0015E318[];
extern Slot D_0015E328[];
extern int D_0015E378;
extern File D_0015E37C;
extern Pak *D_0027ED3C;

extern unsigned int func_0922C8(unsigned int data, unsigned int size, int c, int d, int e, int f);
extern void func_0B0808(File *file);
extern unsigned int func_0F4748(char *path);
extern int func_0F47C0(unsigned int handle, unsigned int target, unsigned int size);
extern int func_0F4840(unsigned int handle, unsigned int offset, int origin);
extern int func_0F48D0(unsigned int handle);
extern void func_0F48F8(unsigned int handle);

static __inline__ int GetStatus(const File *file)
{
    return func_0F48D0(file->handle);
}

static __inline__ int Read(const File *file, unsigned int target, unsigned int size)
{
    return func_0F47C0(file->handle, target, size);
}

static __inline__ int Seek(const File *file, unsigned int offset)
{
    return func_0F4840(file->handle, offset, 0);
}

static __inline__ void Close(const File *file)
{
    func_0F48F8(file->handle);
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

void func_0B0848(void)
{
    Pak *pak = (Pak *)D_0015E310.value;
    int status;

    switch (D_0015E378) {
    case 0:
        break;
    case 1:
        D_0015E37C.handle = func_0F4748(D_001700C8);
        if (D_0015E37C.handle != 0xFFFFFFFF)
            D_0015E378 = 2;
        else
            func_0B0808(&D_0015E37C);
        break;
    case 2:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            if (Read(&D_0015E37C, D_0015E310.value, 0x18))
                D_0015E378 = 3;
            else
                func_0B0808(&D_0015E37C);
        } else if (status == 4) {
            func_0B0808(&D_0015E37C);
        }
        break;
    case 3:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            if (pak->entries[0].offset > 0x20800 || !Read(&D_0015E37C, (unsigned int)&pak->entries[1], pak->entries[0].offset - 0x18))
                func_0B0808(&D_0015E37C);
            else
                D_0015E378 = 4;
        } else if (status == 4) {
            func_0B0808(&D_0015E37C);
        }
        break;
    case 4:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            unsigned int start = pak->entries[0].offset;
            unsigned int i = FindSplit(pak);

            if (Read(&D_0015E37C, D_0015E310.value + start, pak->entries[i].offset - start))
                D_0015E378 = 5;
            else
                func_0B0808(&D_0015E37C);
        } else if (status == 4) {
            func_0B0808(&D_0015E37C);
        }
        break;
    case 5:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            unsigned int i = FindSplit(pak);

            if (Read(&D_0015E37C, D_0015E314, pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size - pak->entries[i].offset))
                D_0015E378 = 6;
            else
                func_0B0808(&D_0015E37C);
        } else if (status == 4) {
            func_0B0808(&D_0015E37C);
        }
        break;
    case 6:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            unsigned int i;
            unsigned int delta;
            unsigned int slot;
            unsigned int available;

            Close(&D_0015E37C);
            D_0015E37C.handle = func_0F4748(D_001700E0);
            if (D_0015E37C.handle == 0xFFFFFFFF) {
                func_0B0808(&D_0015E37C);
                break;
            }
            for (i = 0; i < pak->count - 1; i++) {
                if (pak->entries[i + 1].offset > 0x20800)
                    break;
                pak->entries[i].offset += D_0015E310.value;
            }
            delta = D_0015E314 - pak->entries[i].offset;
            for (; i < pak->count; i++)
                pak->entries[i].offset += delta;
            D_0015E308 = (Pak *)((pak->entries[pak->count - 1].offset + pak->entries[pak->count - 1].size + 7) & ~7);
            available = 0x20800 - D_0015E314;
            D_0015E30C.value = available - (unsigned int)D_0015E308;
            pak->entries[0].offset = func_0922C8(pak->entries[0].offset, pak->entries[0].size, 0, 0, 1, 0);
            for (slot = 0; slot < 10; slot++)
                pak->entries[D_0015E328[slot].picture].offset = func_0922C8(pak->entries[D_0015E328[slot].picture].offset, pak->entries[D_0015E328[slot].picture].size, 0, 0, 1, 0);
            D_0027ED3C = pak;
            D_0015E378 = 7;
        } else if (status == 4) {
            func_0B0808(&D_0015E37C);
        }
        break;
    case 7:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            if (Read(&D_0015E37C, (unsigned int)D_0015E308, 0x18))
                D_0015E378 = 8;
            else
                func_0B0808(&D_0015E37C);
        } else if (status == 4) {
            func_0B0808(&D_0015E37C);
        }
        break;
    case 8:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            if (D_0015E308->entries[0].offset > 0x20800 || !Read(&D_0015E37C, (unsigned int)&D_0015E308->entries[1], D_0015E308->entries[0].offset - 0x18))
                func_0B0808(&D_0015E37C);
            else
                D_0015E378 = 9;
        } else if (status == 4) {
            func_0B0808(&D_0015E37C);
        }
        break;
    case 9:
        status = GetStatus(&D_0015E37C);
        if (status == 3)
            D_0015E378 = 10;
        else if (status == 4)
            func_0B0808(&D_0015E37C);
        break;
    case 10:
        if (D_0015E304 != -1 && D_0015E304 != D_0015E300) {
            D_0015E2F4.value = 0;
            D_0015E2F8.value = 0;
            D_0015E2FC.value = 0;
            D_0015E300 = D_0015E304;
            if (D_0015E300 >= D_0015E308->count) {
                D_0015E304 = -1;
                break;
            }
            if (D_0015E308->entries[0].offset + D_0015E308->entries[D_0015E318[D_0015E300]].size > D_0015E30C.value) {
                D_0015E304 = -1;
                break;
            }
            if (!Seek(&D_0015E37C, D_0015E308->entries[D_0015E318[D_0015E300]].offset)) {
                D_0015E304 = -1;
                break;
            }
            D_0015E378 = 11;
        }
        break;
    case 11:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            if (Read(&D_0015E37C, (unsigned int)D_0015E308 + D_0015E308->entries[0].offset, D_0015E308->entries[D_0015E318[D_0015E300]].size))
                D_0015E378 = 12;
            else
                func_0B0808(&D_0015E37C);
        } else if (status == 4) {
            D_0015E378 = 10;
        }
        break;
    case 12:
        status = GetStatus(&D_0015E37C);
        if (status == 3) {
            if (D_0015E300 == D_0015E304) {
                D_0015E2F4.value = (unsigned int)D_0015E308 + D_0015E308->entries[0].offset;
                D_0015E2F8.value = D_0015E308->entries[D_0015E318[D_0015E300]].size;
                D_0015E2FC.value = func_0922C8(D_0015E2F4.value, D_0015E2F8.value, 0, 0, 1, 0);
            }
            D_0015E378 = 10;
        } else if (status == 4) {
            D_0015E378 = 10;
        }
        break;
    }
}
