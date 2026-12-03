/* LEVEL_07:0x023410 -- placement copy of LEVEL_01_022FB0.c: initializes a settings block and resolves its handle table. */
typedef struct {
    int f0, f4, f8, fC, f10, f14;
    char pad0[4];
    int f1C, f20;
    char pad1[4];
    int f28;
    char pad2[4];
    float f30;
    unsigned char b34, b35;
    char pad3[2];
    int f38, f3C;
    char pad4[0xC];
    float f4C;
} Blk;
typedef struct { char pad0[0x998]; Blk blk; } Obj;
typedef struct { char pad0[0x13720]; int a, b, c; } Glob;
extern Glob *D_002082AC;
extern int D_0020524C;
extern int D_00205250[8];
extern unsigned D_00221488[8];
extern struct GDE_Sound *func_12D068(unsigned key);

void func_023410(Obj *o)
{
    Blk *s;
    unsigned i;
    int v;

    s = &o->blk;
    if (D_002082AC->a)
        s->fC = D_002082AC->a;
    else
        s->fC = 0;
    v = D_002082AC->b;
    if (v)
        s->f10 = v;
    else
        s->f10 = 2;
    if (D_002082AC->c)
        s->f14 = D_002082AC->c;
    else
        s->f14 = 0;
    s->f8 = 1;
    s->f28 = 0;
    s->f1C = 0;
    s->f20 = 0;
    s->f30 = 1.0f;
    s->b34 = 0;
    s->f38 = 1;
    s->f3C = 1;
    s->f0 = 0;
    s->f4 = 0;
    s->b35 = 1;
    s->f4C = 1.0f;
    {
        struct GDE_Sound *resolved_sound = func_12D068(0xE4F93912);
        D_0020524C = (int)resolved_sound;
    }
    for (i = 0; i < 8; i++)
        {
            struct GDE_Sound *resolved_sound = func_12D068(D_00221488[i]);
            D_00205250[i] = (int)resolved_sound;
        }
}
