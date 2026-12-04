/* LEVEL_03:0x178538 -- loads a sound block pointer and the four floats of a 20-byte entry, then calls a helper with the object when the word is nonzero. */
typedef struct {
    int w0;
    float f4;
    float f8;
    float fC;
    float f10;
} Elem20;

typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_003B0D78[];
extern Elem20 D_0023B108[];
extern void func_0807B0(char *a0, GDE_Sound *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                        float f12, float f13, float f14, float f15);

void func_178538(char *a0, int a1)
{
    Elem20 *e;
    GDE_Sound *t;
    float x;
    float y;
    float z;
    float w;

    e = &D_0023B108[a1];
    t = D_003B0D78[a1];
    x = e->f4;
    y = e->f8;
    z = e->fC;
    w = e->f10;
    if (t != 0) {
        func_0807B0(a0, t, 0, 0, 0, 0, 0, 1, x, y, z, w);
    }
}
