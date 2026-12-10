/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0534C8.c
   (LEVEL_01.REL 0x0534C8, matched in PR #476), placed at 0x0583F0. Calls and data
   use this module's local addresses. */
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

extern Rec *D_002095D0;
extern void *D_0020978C[];
extern void *D_00209790;
extern const int D_0022F770;
extern char D_002502A0[];
extern char D_002502F0[];

extern void func_0872A0(void *a0, void *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                        float f12, float f13, float f14, float f15);
extern void func_052998(void *s, int a, int b, int c, float f1, float f2);
extern int func_191A58(void *a0);
extern void func_10FFD0(void *a0, void *a1, void *a2, float f12, float f13);
extern void func_0244F0(void *object, int value);

static __inline__ void Spawn(void *h)
{
    if (D_002095D0 != 0) {
        func_0872A0(h, D_002095D0, 0, 0, 0, 0, 0, 1, D_002095D0->f14, D_002095D0->f18, D_002095D0->f1C, D_002095D0->f20);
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
    func_052998(s, 0x24, 0, 1, 0.3f, 0.0f);
    if (s->p5AC != 0) {
        func_191A58(s->p5AC);
    }
    s->f2DC = s->f2E0 = s->f34;
    func_10FFD0(D_0020978C[0], &s->i30, D_002502A0, 0.52359879f, 1.04719758f);
    func_10FFD0(D_00209790, &s->i30, D_002502F0, 1.04719758f, 1.48352981f);
    SetScale(s, f, D_0022F770);
    s->i1B8 = 0;
    func_0244F0(s, 1);
}
