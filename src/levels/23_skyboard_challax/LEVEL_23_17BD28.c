/* LEVEL_23:0x17BD28 -- placement copy of LEVEL_01_19AA70.c: resolves two hashed keys into globals, clears the two 16-byte slot records and registers two packed keys from the settings block. */
typedef struct Slot {
    int f00;
    int f04;
    int f08;
    int f0C;
} Slot;

typedef struct Blk {
    char pad00[0x1C];
    unsigned int w1C;
    char pad20[0xEC - 0x20];
    unsigned int wEC;
} Blk;

extern int D_00365128;
extern int D_0036512C;
extern Slot D_00365130[2];
extern Blk D_00269200;
extern int D_001DBE14;
extern int D_001DBE18;

extern struct GDE_Sound *func_11AEE0(unsigned int value);
extern void func_101910(unsigned int value);

void func_17BD28(void)
{
    unsigned int i;
    Blk *b;

    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0xCF9217BAu);
        D_00365128 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0x5F65D235u);
        D_0036512C = (int)resolved_sound;
    }
    for (i = 0; i < 2; i++) {
        D_00365130[i].f04 = 0;
        D_00365130[i].f08 = 0;
        D_00365130[i].f00 = 0;
    }
    b = &D_00269200;
    D_001DBE14 = ((int (*)(unsigned int))func_101910)((b->wEC << 16) | 0x800060C1u);
    D_001DBE18 = ((int (*)(unsigned int))func_101910)((b->w1C << 16) | 0x800060C1u);
}
