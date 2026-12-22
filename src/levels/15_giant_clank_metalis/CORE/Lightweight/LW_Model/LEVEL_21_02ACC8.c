/* RAC5 role
 * Symbol: func_02ACC8
 * Name: BeginEnvMapSpans
 * Kind: inferred
 * Subsystem: Graphics / Light model
 * Confidence: medium
 * Behavior: Prepares the renderer before the spans of a light model are
 *   drawn. It applies the fixed state batch of mode 0, stores a color value,
 *   sends two constant quadwords to the vector unit through the display list,
 *   sets the texture scale from the third and fourth value of the context, the
 *   latter negated, and turns render state 7 on or off to match the material
 *   flag while remembering whether it was on.
 * Evidence: LEVEL_08 0x20FD90 calls it before submitting spans and 0x03A360
 *   afterwards tests the remembered byte D_00149256 to restore the state. The
 *   packets use the g_cntTag header and code 0x6C01 with addresses 0x1C and
 *   0x1D; what those two constants control is not established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x02ACC8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x02ACC8 */
typedef unsigned int QW __attribute__((mode(TI)));

typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

struct Ctx {
    int pad_00;
    unsigned int *p_04;
    DLIB_GIFTAG *p_08;
};

struct DbDlist {
    char pad_00[0x54];
    struct Ctx *p_54;
};

typedef struct {
    char pad_00[4];
    float *scale;
} Owner;

typedef struct {
    int texture;
    char pad_04[0x12];
    unsigned char lit;
} Material;

typedef struct {
    int pad_00[3];
    int w_0C;
} Target;

extern struct DbDlist db_dlist;
extern DLIB_GIFTAG g_cntTag;
extern DLIB_GIFTAG D_00162450;
extern unsigned int *D_0015B710;
extern Target D_0017CD20;
extern unsigned char D_00149256;

extern void *memset(void *p, int c, unsigned int n);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void func_029D40(int mode);
extern void func_070FC0(unsigned int value);
extern void func_071150(int a, int b, int c, int d);
extern void func_0813E8(int texture, int unit);
extern void func_081400(float u, float v);
extern int func_0812B8(int state);
extern void func_081270(int state);
extern void func_081290(int state);

static __inline__ void SendQuad(struct Ctx *c, unsigned int code, void *data)
{
    *c->p_08 = g_cntTag;
    *(QW *)c->p_04 = 0;
    c->p_04[3] = code;
    *(QW *)(c->p_04 + 4) = *(QW *)data;
    *(unsigned short *)c->p_08 = 2;
    c->p_04 = c->p_04 + 8;
    c->p_08 = (DLIB_GIFTAG *)c->p_04;
    c->p_04 = c->p_04 + 4;
}

static __inline__ void SetState(unsigned char *current, int state, int on)
{
    int now = func_0812B8(state) != 0;

    *current = now;
    if (now != on) {
        if (on)
            func_081270(state);
        else
            func_081290(state);
    }
}

static __inline__ void Clear(Vec4 *p)
{
    memset(p, 0, 16);
}

void func_02ACC8(Owner *o, Material *m)
{
    unsigned char *current = &D_00149256;
    struct Ctx *c;
    Vec4 v;
    DLIB_GIFTAG w;

    func_029D40(0);
    func_070FC0(*D_0015B710);
    func_071150((int)&D_0017CD20, D_0017CD20.w_0C, 0, 0);
    c = db_dlist.p_54;
    Clear(&v);
    v.w = 1.0f;
    w = D_00162450;
    SendQuad(c, 0x6C01001C, &v);
    SendQuad(c, 0x6C01001D, &w);
    func_0813E8(m->texture, 1);
    Gum_MatrixMode(2);
    func_081400(o->scale[2], -o->scale[3]);
    SetState(current, 7, m->lit != 0);
}
