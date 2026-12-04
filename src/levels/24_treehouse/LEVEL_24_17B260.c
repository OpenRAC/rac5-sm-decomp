/* LEVEL_24:0x17B260 -- placement copy of LEVEL_01_19AA70.c: resolves two hashed keys into globals, clears the two 16-byte slot records and registers two packed keys from the settings block. */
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

extern int D_00360D80;
extern int D_00360D84;
extern Slot D_00360D88[2];
extern Blk D_00263C80;
extern int D_001D98D4;
extern int D_001D98D8;

extern struct GDE_Sound *func_11FB68(unsigned int value);
extern void func_1060E8(unsigned int value);

void func_17B260(void)
{
    unsigned int i;
    Blk *b;

    {
        struct GDE_Sound *resolved_sound = func_11FB68(0xCF9217BAu);
        D_00360D80 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0x5F65D235u);
        D_00360D84 = (int)resolved_sound;
    }
    for (i = 0; i < 2; i++) {
        D_00360D88[i].f04 = 0;
        D_00360D88[i].f08 = 0;
        D_00360D88[i].f00 = 0;
    }
    b = &D_00263C80;
    D_001D98D4 = ((int (*)(unsigned int))func_1060E8)((b->wEC << 16) | 0x800060C1u);
    D_001D98D8 = ((int (*)(unsigned int))func_1060E8)((b->w1C << 16) | 0x800060C1u);
}
