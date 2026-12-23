/* RAC5 role
 * Symbol: func_1597A0
 * Name: ActivateCrab
 * Kind: descriptive
 * Subsystem: Actors / Crab
 * Confidence: high
 * Behavior: Activation callback of the Crab class. Clears the 0x84-byte
 *   record, stores a starting value from the table D_00219E00 for the current
 *   level and the index returned by func_028290, stores the inverse of the
 *   definition's scale, and applies the scale to the matrix rows. Crabs of
 *   kind 3 and up stop there and return 0, as do those refused by func_02F930,
 *   by the path length test, or by func_014058 for kinds other than 2. The
 *   rest get their per-frame handler func_15CA30, start state func_15C260, and
 *   are attached to a resolved parent, or started directly with func_15A320
 *   when there is none; the result is then 1.
 * Evidence: The class table names this slot Crab::activate. func_16F930
 *   stores the member and the callback in the parent's child list, and
 *   func_028290 is read as a small index into rows of four floats. What the
 *   table value measures is not established by this body.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1597A0; one complete USA placement
 */

/* LEVEL_01.REL:0x1597A0 */
extern void *memset(void *d, int c, unsigned int n);

typedef struct {
    char pad0[0x3C];
    struct {
        char pad0[0x14];
        unsigned short n_14;
    } *p_3C;
    int link_40;
    float scale_44;
} Def;

typedef struct {
    char pad0[0x58];
    struct {
        char pad0[0x60];
        unsigned char b_60;
    } *rec_58;
} Parent;

typedef struct {
    char pad0[0x20];
    char sub_20[0x54];
    float f_74;
    float f_78;
    char pad7C[8];
} Rec;

typedef struct {
    char pad0[0xDC];
    void *upd_DC;
} Handler;

typedef struct {
    char pad0[0x34];
    float f_28;
} Cfg;

typedef struct Obj Obj;

struct Obj {
    float m[11];
    float pos_2C;
    float p30[3];
    char pad3C[4];
    struct {
        char pad0[4];
        char *tab;
    } *cfg_40;
    unsigned char idx_44;
    unsigned char kind_45;
    char pad46[2];
    Handler *hdl_48;
    char pad4C[8];
    Def *def_54;
    Rec *rec_58;
    char pad5C[8];
    unsigned int flags_64;
    char pad68[0x10];
    unsigned int word_78;
};

extern int D_00206D94;
extern float D_00219E00[][4][4];
extern int D_0021A7F0;

extern int func_028290(void);
extern void func_0133E8(void *o, void *s, int mode, int val);
extern int func_02F930(Def *d, Obj *o);
extern int func_014058(float f, float *p, int a, int b);
extern void func_15C260(Obj *o, int a, int b);
extern void func_16F930(Parent *parent, Obj *o, int start);
extern void func_15CA30(void *object);
extern void func_15A320(Obj *o);

static __inline__ void Scale3(float *r, float s)
{
    r[0] = r[0] * s;
    r[1] = r[1] * s;
    r[2] = r[2] * s;
}

static __inline__ void ScaleRows(Obj *o, float *src)
{
    Scale3(&o->m[0], *src);
    Scale3(&o->m[4], *src);
    Scale3(&o->m[8], *src);
}

static __inline__ int Resolve(int *link)
{
    int t;

    if (*link == 0)
        return 0;
    t = D_00206D94 + *link;
    if (*(int *)(t + 0x40) == 0) {
        *link = 0;
        return 0;
    }
    *link = t;
    return 1;
}

static __inline__ void Attach(int *link, Obj *o, void (*start)(Obj *))
{
    if (Resolve(link)) {
        Parent *parent = *(Parent **)link;

        if (parent->rec_58->b_60 < 0xC)
            func_16F930(parent, o, (int)start);
    } else if (start != 0) {
        start(o);
    }
}

int func_1597A0(Obj *o)
{
    Rec *rec;
    Def *d;
    int base;
    int column;
    int row;

    rec = o->rec_58;
    d = o->def_54;
    memset(rec, 0, 0x84);
    base = (int)D_00219E00;
    column = func_028290() * 16;
    row = (D_0021A7F0 - 1) * 64;
    rec->f_74 = *(float *)(column + row + base);
    rec->f_78 = 1.0f / d->scale_44;
    if (o->def_54->scale_44 != 1.0f)
        ScaleRows(o, &o->def_54->scale_44);
    o->flags_64 = o->flags_64 | 0x1000;
    func_0133E8(&rec->pad0[0x20], o, 1, 0x10);
    if (o->rec_58->f_78 != 1.0f)
        ScaleRows(o, &o->rec_58->f_78);
    if (o->kind_45 >= 3)
        return 0;
    if (func_02F930(d, o) != 1)
        return 0;
    if (d->p_3C != 0) {
        if (d->p_3C->n_14 < 2)
            return 0;
    } else if (o->kind_45 == 1) {
        return 0;
    }
    o->hdl_48->upd_DC = (void *)func_15CA30;
    *(float *)(o->cfg_40->tab + o->idx_44 * 0x34 + 0x28) = 0.30000001192092896f;
    if (o->kind_45 != 2 && func_014058(2.0f, o->p30, 0, 1) == 0)
        return 0;
    o->word_78 = (o->word_78 & 0xFFF0FFFF) | 0x20000;
    func_15C260(o, 0xFF, o->kind_45);
    if (o->def_54->scale_44 != 1.0f)
        ScaleRows(o, &o->def_54->scale_44);
    Attach(&d->link_40, o, func_15A320);
    return 1;
}
