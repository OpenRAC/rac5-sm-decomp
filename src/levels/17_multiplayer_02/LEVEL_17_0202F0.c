/* LEVEL_17:0x0202F0 -- placement copy of LEVEL_16_020970.c: initializes a sub-object's defaults and resolves hashed ids into tables. */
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

extern int D_0018FFEC;
extern int D_0018FFF0[8];
extern int D_001B4BE8[8];
extern int func_112360(int a);
extern struct GDE_Sound *func_106410(unsigned int signature);

void func_0202F0(Obj020970 *o)
{
    Sub020970 *s = &o->sub;
    unsigned int i;
    int r = func_112360(2);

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
    {
        struct GDE_Sound *resolved_sound = func_106410(0xE4F93912);
        D_0018FFEC = (int)resolved_sound;
    }
    for (i = 0; i < 8; i++)
        {
            struct GDE_Sound *resolved_sound = func_106410(D_001B4BE8[i]);
            D_0018FFF0[i] = (int)resolved_sound;
        }
}
