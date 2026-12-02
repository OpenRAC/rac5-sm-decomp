/* LEVEL_19:0x0205B0 -- placement copy of LEVEL_16_020970.c: initializes a sub-object's defaults and resolves hashed ids into tables. */
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int pad18;
    int f1C;
    int f20;
    int pad24;
    int f28;
    int pad2C;
    float f30;
    char f34;
    char f35;
    char pad36[2];
    int f38;
    int f3C;
    char pad40[0xC];
    float f4C;
} Sub020970;

typedef struct {
    char pad[0x998];
    Sub020970 sub;
} Obj020970;

extern struct WAD_FILE_SOUND_BLOCK *D_0019DB6C;
extern int D_0019DB70[8];
extern int D_001C2968[8];
extern int func_113378(int a);
extern struct WAD_FILE_SOUND_BLOCK *func_107538(unsigned int signature);

void func_0205B0(Obj020970 *o)
{
    Sub020970 *s = &o->sub;
    unsigned int i;
    int r = func_113378(2);

    s->f14 = 0;
    s->f10 = r ? 2 : 0;
    s->fC = 0;
    s->f8 = 1;
    s->f28 = 0;
    s->f1C = 0;
    s->f20 = 0;
    s->f30 = 1.0f;
    s->f34 = 0;
    s->f38 = 1;
    s->f3C = 1;
    s->f0 = 0;
    s->f4 = 0;
    s->f35 = 1;
    s->f4C = 1.0f;
    D_0019DB6C = func_107538(0xE4F93912);
    for (i = 0; i < 8; i++)
        D_0019DB70[i] = (int)func_107538(D_001C2968[i]);
}
