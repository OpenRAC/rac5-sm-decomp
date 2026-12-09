/* USA LEVEL_07.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0534C8.c
   (LEVEL_01.REL 0x0534C8, matched in PR #476), placed at 0x053CA8. Calls and data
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

extern Rec *D_00208910;
extern void *D_00208ACC[];
extern void *D_00208AD0;
extern const int D_0022F4F0;
extern char D_0024E690[];
extern char D_0024E6E0[];

extern void func_082B38(void *a0, void *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                        float f12, float f13, float f14, float f15);
extern void func_04E040(void *s, int a, int b, int c, float f1, float f2);
extern int func_188628(void *a0);
extern void func_10D358(void *a0, void *a1, void *a2, float f12, float f13);
extern void func_023FF0(void *object, int value);

static __inline__ void Spawn(void *h)
{
    if (D_00208910 != 0) {
        func_082B38(h, D_00208910, 0, 0, 0, 0, 0, 1, D_00208910->f14, D_00208910->f18, D_00208910->f1C, D_00208910->f20);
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
    func_04E040(s, 0x24, 0, 1, 0.3f, 0.0f);
    if (s->p5AC != 0) {
        func_188628(s->p5AC);
    }
    s->f2DC = s->f2E0 = s->f34;
    func_10D358(D_00208ACC[0], &s->i30, D_0024E690, 0.52359879f, 1.04719758f);
    func_10D358(D_00208AD0, &s->i30, D_0024E6E0, 1.04719758f, 1.48352981f);
    SetScale(s, f, D_0022F4F0);
    s->i1B8 = 0;
    func_023FF0(s, 1);
}
