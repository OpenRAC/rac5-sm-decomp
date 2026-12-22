/* RAC5 role
 * Symbol: func_1F4DE8
 * Name: MoveWithLinkedChildren
 * Kind: descriptive
 * Subsystem: Objects / Motion
 * Confidence: high
 * Behavior: Moves an object and the two child objects of its record by twice
 *   the time step times the object velocity, then rebuilds the two corners of
 *   the collision proxy from the position of its owner. The old proxy handle
 *   is released and the proxy is registered again with flags derived from the
 *   owner.
 * Evidence: The same displacement is added to the three positions;
 *   func_09D778 receives the 16-bit handle and func_09D190 the two sums, on
 *   entries of the pool table D_0027E978. The meaning of the single flag bits
 *   is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F4DE8; one complete USA placement
 */

/* LEVEL_08.REL:0x1F4DE8 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x68];
} Pool;

typedef struct {
    unsigned short handle_00;
    char pad_02;
    unsigned char idx_03;
    Obj *owner_04;
    float off0_08[3];
    float off1_14[3];
    unsigned char kind_20;
    unsigned char pad_21;
    unsigned short extra_22;
} Sub;

typedef struct {
    Obj *a_00;
    Obj *b_04;
    Sub sub_08;
} Info;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Cfg;

struct Obj {
    char pad_00[0x20];
    float vel[3];
    char pad_2C[4];
    float pos[3];
    char pad_3C[4];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x58 - 0x45];
    Info *info_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
};

extern Pool D_0027E978[];

extern void func_09D778(Pool *e, unsigned int handle);
extern void func_09D190(Pool *e, void *s, float *a, float *b, unsigned int fl);

static __inline__ void Scale3(float *d, float *a, float k)
{
    d[0] = k * a[0];
    d[1] = k * a[1];
    d[2] = k * a[2];
}

static __inline__ float *Add3(float *d, float *a, float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
    return d;
}

static __inline__ void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09D778(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_1F4DE8(Obj *o, float dt)
{
    Info *in;
    Sub *sub;
    Obj *p;
    Rec *rec;
    Cfg *cfg;
    float v[3];
    float a[3];
    float b[3];
    float *low;
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    unsigned int f;
    unsigned int kind;
    unsigned int all;

    in = o->info_58;
    sub = &in->sub_08;
    Scale3(v, o->vel, dt + dt);
    Add3(o->pos, o->pos, v);
    Add3(in->a_00->pos, in->a_00->pos, v);
    Add3(in->b_04->pos, in->b_04->pos, v);
    p = sub->owner_04;
    low = Add3(a, in->sub_08.off0_08, p->pos);
    Add3(b, in->sub_08.off1_14, p->pos);
    cfg = p->cfg_40;
    rec = &cfg->recs_04[p->idx_44];
    f = p->flags_64;
    base = f & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->a_0C == 0)
        fl = alt;
    if (rec->b_10 != 0)
        fl |= 0x100;
    if (rec->c_14 != 0)
        fl |= 0x200;
    if (cfg->sel_3F == 1)
        fl |= 0x800;
    if ((f >> 3) & 1)
        fl |= 0x400;
    kind = sub->kind_20;
    all = fl | sub->extra_22;
    Release(&D_0027E978[sub->idx_03], &sub->handle_00);
    sub->idx_03 = kind;
    func_09D190(&D_0027E978[kind], sub, low, b, all);
}
