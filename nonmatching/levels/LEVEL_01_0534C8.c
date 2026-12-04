/* USA LEVEL_01.REL:0x0534C8, retained 356-byte C attempt (3 December 2026); no matching credit.
 * gnu-ee-trial-divpad: 356 bytes, 85/89 equal words. Only the closing
 * comparison differs: two registers are exchanged and the branch lands one
 * word later than retail's.
 * Reopen together with LEVEL_16_04BF10.c, which has the same shape.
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

extern Rec *D_001F4610;
extern void *D_001F47CC[];
extern void *D_001F47D0;
extern int D_0021A7F0;
extern char D_00238D90[];
extern char D_00238DE0[];

extern void func_0809D0(void *a0, void *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                        float f12, float f13, float f14, float f15);
extern void func_04DA70(void *s, int a, int b, int c, float f1, float f2);
extern int func_17BCC8(void *a0);
extern void func_10A370(void *a0, void *a1, void *a2, float f12, float f13);
extern void func_023B90(void *object, int value);

static __inline__ void Spawn(void *h)
{
    if (D_001F4610 != 0) {
        func_0809D0(h, D_001F4610, 0, 0, 0, 0, 0, 1, D_001F4610->f14, D_001F4610->f18, D_001F4610->f1C, D_001F4610->f20);
    }
}

static __inline__ void SetScale(Obj *s, float f, int l)
{
    s->f2E4 = f;
    s->fA98 = (l == 16) ? 10.0f : 1.00001991f;
}

void func_0534C8(Obj *s, float f)
{
    Spawn(s->p59C);
    s->h108 = 0;
    s->h10A = 0;
    func_04DA70(s, 0x24, 0, 1, 0.3f, 0.0f);
    if (s->p5AC != 0) {
        func_17BCC8(s->p5AC);
    }
    s->f2DC = s->f2E0 = s->f34;
    func_10A370(D_001F47CC[0], &s->i30, D_00238D90, 0.52359879f, 1.04719758f);
    func_10A370(D_001F47D0, &s->i30, D_00238DE0, 1.04719758f, 1.48352981f);
    SetScale(s, f, D_0021A7F0);
    s->i1B8 = 0;
    func_023B90(s, 1);
}
