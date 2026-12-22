/* RAC5 role
 * Symbol: func_03A160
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
 *   afterwards tests the remembered byte D_0023D496 to restore the state. The
 *   packets use the g_cntTag header and code 0x6C01 with addresses 0x1C and
 *   0x1D; what those two constants control is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x03A160; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x03A160 */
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
extern DLIB_GIFTAG D_00257950;
extern unsigned int *D_0024FC50;
extern Target D_00283E30;
extern unsigned char D_0023D496;

extern void *memset(void *p, int c, unsigned int n);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void func_0391D8(int mode);
extern void func_094C20(unsigned int value);
extern void func_094E60(int a, int b, int c, int d);
extern void func_0AB380(int texture, int unit);
extern void func_0AB398(float u, float v);
extern int func_0AB250(int state);
extern void func_0AB208(int state);
extern void func_0AB228(int state);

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
    int now = func_0AB250(state) != 0;

    *current = now;
    if (now != on) {
        if (on)
            func_0AB208(state);
        else
            func_0AB228(state);
    }
}

static __inline__ void Clear(Vec4 *p)
{
    memset(p, 0, 16);
}

void func_03A160(Owner *o, Material *m)
{
    unsigned char *current = &D_0023D496;
    struct Ctx *c;
    Vec4 v;
    DLIB_GIFTAG w;

    func_0391D8(0);
    func_094C20(*D_0024FC50);
    func_094E60((int)&D_00283E30, D_00283E30.w_0C, 0, 0);
    c = db_dlist.p_54;
    Clear(&v);
    v.w = 1.0f;
    w = D_00257950;
    SendQuad(c, 0x6C01001C, &v);
    SendQuad(c, 0x6C01001D, &w);
    func_0AB380(m->texture, 1);
    Gum_MatrixMode(2);
    func_0AB398(o->scale[2], -o->scale[3]);
    SetState(current, 7, m->lit != 0);
}
