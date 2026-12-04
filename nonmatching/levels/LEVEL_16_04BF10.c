/* USA LEVEL_16.REL:0x04BF10, retained 356-byte C attempt (3 December 2026); no matching credit.
 * gnu-ee-trial-divpad: 356 bytes, 85/89 equal words, same shape as
 * LEVEL_01_0534C8.c with the same four differing words in the closing
 * comparison.
 * Reopen together with LEVEL_01_0534C8.c.
 */
typedef struct Rec {
    char p0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Rec;

typedef struct Obj {
    char p0[0x30];
    int i30;
    float f34;
    char p38[0x108 - 0x38];
    short h108;
    short h10A;
    char p10C[0x1B8 - 0x10C];
    int i1B8;
    char p1BC[0x2DC - 0x1BC];
    float f2DC;
    float f2E0;
    float f2E4;
    char p2E8[0x59C - 0x2E8];
    void *p59C;
    char p5A0[0x5AC - 0x5A0];
    void *p5AC;
    char p5B0[0xA98 - 0x5B0];
    float fA98;
} Obj;

extern Rec *D_001A2148;
extern void *D_001A22EC[];
extern void *D_001A22F0;
extern int D_001D04A0;
extern char D_001EB640[];
extern char D_001EB690[];

extern void func_073518(void *a0, void *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                        float f12, float f13, float f14, float f15);
extern void func_0493F0(void *s, int a, int b, int c, float f1, float f2);
extern int func_125978(void *a0);
extern void func_0EDFA0(void *a0, void *a1, void *a2, float f12, float f13);
extern void func_021540(void *object, int value);

static __inline__ void Spawn(void *h)
{
    if (D_001A2148 != 0) {
        func_073518(h, D_001A2148, 0, 0, 0, 0, 0, 1, D_001A2148->f14, D_001A2148->f18, D_001A2148->f1C, D_001A2148->f20);
    }
}

static __inline__ void SetScale(Obj *s, float f, int l)
{
    s->f2E4 = f;
    s->fA98 = (l == 16) ? 10.0f : 0.500009954f;
}

void func_04BF10(Obj *s, float f)
{
    Spawn(s->p59C);
    s->h108 = 0;
    s->h10A = 0;
    func_0493F0(s, 0x24, 0, 1, 0.3f, 0.0f);
    if (s->p5AC != 0) {
        func_125978(s->p5AC);
    }
    s->f2DC = s->f2E0 = s->f34;
    func_0EDFA0(D_001A22EC[0], &s->i30, D_001EB640, 0.52359879f, 1.04719758f);
    func_0EDFA0(D_001A22F0, &s->i30, D_001EB690, 1.04719758f, 1.48352981f);
    SetScale(s, f, D_001D04A0);
    s->i1B8 = 0;
    func_021540(s, 1);
}
