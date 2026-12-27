/* RAC5 role
 * Symbol: func_155990
 * Name: BoltCrankBoltUpdate
 * Kind: descriptive
 * Subsystem: Bolt crank / Bolt object
 * Confidence: high
 * Behavior: Runs only while the object is in state 2 and its timer is not
 *   zero. Each call lowers the object height by about 0.05, places the two
 *   sweep points relative to the owner, rebuilds the sweep flags, releases the
 *   old handle and registers the sweep again in the selected set. It then
 *   takes one from the timer and clamps it at zero.
 * Evidence: This is the update slot of the BoltCrankBolt class. func_095858
 *   releases the previous handle in D_0022F6F8 and func_095270 registers the
 *   two points with the new flags. The meaning of the individual flag bits is
 *   not established.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x156CB8
 */

/* LEVEL_01.REL:0x156CB8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int pad_00[3];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x37];
    unsigned char b3F;
} Table;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Table *table;
    unsigned char idx;
    char pad_45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char set;
    Owner *owner;
    Vec3 a;
    Vec3 b;
    unsigned char b20;
    char pad_21;
    unsigned short h22;
} State;

typedef struct {
    char pad_00[0x34];
    float f34;
    char pad_38[0x0D];
    unsigned char b45;
    char pad_46[0x12];
    State *state;
    int w5C;
    char pad_60[0x10];
    float timer;
} Actor;

typedef struct {
    char pad60[0x60];
    void *entries;
    void *nodes;
} Obj;

extern Obj D_0022F6F8[];
extern void func_095858(Obj *o, unsigned int index);
extern void func_095270(Obj *o, unsigned short *handle, Vec3 *a, Vec3 *b, unsigned int flags);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_095858(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void Add(Vec3 *out, Vec3 *p, Vec3 *q)
{
    out->x = p->x + q->x;
    out->y = p->y + q->y;
    out->z = p->z + q->z;
}

void func_155990(Actor *a)
{
    State *s;
    Owner *o;
    Rec *r;
    Vec3 p0;
    Vec3 p1;
    unsigned int f;
    unsigned int v;
    unsigned int plain;
    unsigned int u;
    unsigned char set;

    if (a->b45 == 2 && a->timer != 0.0f) {
        a->f34 = a->f34 - (0.04999900236725807f * STEP);
        s = a->state;
        o = s->owner;
        Add(&p0, &s->a, &o->pos);
        Add(&p1, &s->b, &o->pos);
        r = &o->table->recs[o->idx];
        f = o->flags & 0x1420;
        plain = f | 1;
        v = f | 0x81;
        if (r->w0C == 0)
            v = plain;
        if (r->w10 != 0)
            v |= 0x100;
        if (r->w14 != 0)
            v |= 0x200;
        if (o->table->b3F == 1)
            v |= 0x800;
        if (o->flags >> 3 & 1)
            v |= 0x400;
        set = s->b20;
        u = v | s->h22;
        Release(&D_0022F6F8[s->set], &s->slot);
        s->set = set;
        func_095270(&D_0022F6F8[set], &s->slot, &p0, &p1, u);
        a->timer = a->timer - 1.0f;
        if (a->timer < 0.0f)
            a->timer = 0.0f;
    }
}
