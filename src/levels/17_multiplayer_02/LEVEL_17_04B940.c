/* USA LEVEL_17.REL copy of the LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_04BF10.c
   (LEVEL_16.REL 0x04BF10, matched in PR #476), placed at 0x04B940. Calls and data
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

extern Rec *D_00195748;
extern void *D_001958EC[];
extern void *D_001958F0;
extern const int D_001C3920;
extern char D_001DC940[];
extern char D_001DC990[];

extern void func_073C48(void *a0, void *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                        float f12, float f13, float f14, float f15);
extern void func_048C50(void *s, int a, int b, int c, float f1, float f2);
extern int func_1253B0(void *a0);
extern void func_0ECEC8(void *a0, void *a1, void *a2, float f12, float f13);
extern void func_020EC0(void *object, int value);

static __inline__ void Spawn(void *h)
{
    if (D_00195748 != 0) {
        func_073C48(h, D_00195748, 0, 0, 0, 0, 0, 1, D_00195748->f14, D_00195748->f18, D_00195748->f1C, D_00195748->f20);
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
    func_048C50(s, 0x24, 0, 1, 0.3f, 0.0f);
    if (s->p5AC != 0) {
        func_1253B0(s->p5AC);
    }
    s->f2DC = s->f2E0 = s->f34;
    func_0ECEC8(D_001958EC[0], &s->i30, D_001DC940, 0.52359879f, 1.04719758f);
    func_0ECEC8(D_001958F0, &s->i30, D_001DC990, 1.04719758f, 1.48352981f);
    SetScale(s, f, D_001C3920);
    s->i1B8 = 0;
    func_020EC0(s, 1);
}
