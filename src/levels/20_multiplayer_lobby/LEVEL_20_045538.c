/* USA LEVEL_20.REL copy of the LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_04BF10.c
   (LEVEL_16.REL 0x04BF10, matched in PR #476), placed at 0x045538. Calls and data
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

extern Rec *D_00104828;
extern void *D_001049CC[];
extern void *D_001049D0;
extern const int D_00131510;
extern char D_00142F70[];
extern char D_00142FC0[];

extern void func_0624D8(void *a0, void *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                        float f12, float f13, float f14, float f15);
extern void func_042A18(void *s, int a, int b, int c, float f1, float f2);
extern int func_0F7A30(void *a0);
extern void func_0C8840(void *a0, void *a1, void *a2, float f12, float f13);
extern void func_01E360(void *object, int value);

static __inline__ void Spawn(void *h)
{
    if (D_00104828 != 0) {
        func_0624D8(h, D_00104828, 0, 0, 0, 0, 0, 1, D_00104828->f14, D_00104828->f18, D_00104828->f1C, D_00104828->f20);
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
    func_042A18(s, 0x24, 0, 1, 0.3f, 0.0f);
    if (s->p5AC != 0) {
        func_0F7A30(s->p5AC);
    }
    s->f2DC = s->f2E0 = s->f34;
    func_0C8840(D_001049CC[0], &s->i30, D_00142F70, 0.52359879f, 1.04719758f);
    func_0C8840(D_001049D0, &s->i30, D_00142FC0, 1.04719758f, 1.48352981f);
    SetScale(s, f, D_00131510);
    s->i1B8 = 0;
    func_01E360(s, 1);
}
