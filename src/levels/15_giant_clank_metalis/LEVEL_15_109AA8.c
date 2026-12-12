/* LEVEL_15:0x109AA8 -- drains the object's charge by a weighted step, pinging a sound when near the actor, and settles two counters. */
extern float fabsf(float x);

typedef struct {
    float x, y, z;
} Vec3_t;

typedef struct {
    char pad0[0x30];
    Vec3_t pos;
} Actor_t;

typedef struct {
    char pad0[0x10];
    float range;
} Cfg_t;

typedef struct {
    char pad0[0x1F4];
} CfgRec_t;

typedef struct {
    char pad0[8];
    float f08;
    float f0C;
    float f10;
    char pad1[0x28 - 0x14];
    float f28;
} Params_t;

typedef struct {
    char pad_000[0xA8];
    Vec3_t pos;
    char pad_B4[0x220 - 0xB4];
    float f220;
    float f224;
    float f228;
    char pad_22C[4];
    char *p230;
} Obj_t;

typedef struct {
    int mode;
    float amount;
} Arg_t;

extern Actor_t D_00177D78;
extern CfgRec_t D_002F2FE0[];
extern Params_t D_0015D5C8[];
extern char D_002EFA00[];
extern void func_12B2C0(int idx, void *cfg, void *pos, void *out, float f0, float f1, float f2, float f3);
extern void func_12AF50(void *o, void *thing, float f);

void func_109AA8(char *sub, int a1, int a2, Arg_t *arg)
{
    Obj_t *o = (Obj_t *)(sub - 0x234);
    float half;
    float lo;
    float hi;
    float dx, dy, dz, d;

    half = arg->mode == 1 ? 0.5f : 0.0f;
    lo = half * arg->amount;
    hi = (1.0f - half) * arg->amount;
    if (0.0f < o->f224) {
        Vec3_t *b = (Vec3_t *)(sub - 0x18C);
        Actor_t *g = &D_00177D78;
        Vec3_t *a = &g->pos;
        CfgRec_t *recs = D_002F2FE0;
        Cfg_t *cfg = (Cfg_t *)&recs[1];
        dx = g->pos.x - b->x;
        dy = a->y - b->y;
        dz = a->z - b->z;
        d = dx * dx + dy * dy + dz * dz;
        if (!(cfg->range < d)) {
            Params_t *params = D_0015D5C8;
            Params_t *pr = &params[0x19];
            func_12B2C0(0x19, cfg, b, 0, pr->f0C, pr->f10, pr->f28, pr->f08);
        }
    }
    o->f224 = o->f224 - hi;
    if (o->f224 < 0.0f) {
        lo = lo - o->f224;
        o->f224 = 0.0f;
    }
    func_12AF50((char *)o + 0x2AC, D_002EFA00, o->f224 * *(float *)(o->p230 + 0x10C));
    o->f228 = o->f228 - lo;
    o->f220 = o->f220 - lo;
    o->f228 = (o->f228 + fabsf(o->f228)) * 0.5f;
}
