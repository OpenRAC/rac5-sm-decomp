/* RAC5 role
 * Symbol: func_1B45D8
 * Name: UpdateChase
 * Kind: inferred
 * Subsystem: Enemies / Chase state
 * Confidence: medium
 * Behavior: Per-frame update of a chasing object. It switches to state 5
 *   when the target is caught or gone while the object is within 25 units of
 *   the point tested against its area, to state 2 when its timer is over, and
 *   to state 4 when its path node has mode 1. Otherwise it moves with
 *   func_030820, registers its collision proxy again at the new position and
 *   keeps animation 11 running; a move result other than 1 also ends the
 *   state.
 * Evidence: All exits call func_1B3F68 with the current mode and the next
 *   state; func_08B060 is the accepted volume test, func_09B940 registers the
 *   proxy in the pool D_00246BF8 and func_083710 returns the running
 *   animation. The state numbers are read from the calls, their names are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B45D8; one complete USA placement
 */

/* LEVEL_02.REL:0x1B45D8 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x0C];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x34 - 0x18];
} Rec34;

typedef struct {
    char pad_00[4];
    Rec34 *recs;
    char pad_08[0x3F - 8];
    unsigned char b3F;
} Type;

typedef struct {
    unsigned short id;
    unsigned char pad2;
    unsigned char b3;
    Obj *target;
    Vec3 lo;
    Vec3 hi;
    unsigned char b20;
    char pad21;
    unsigned short u22;
} Proxy;

typedef struct {
    char pad_00[0x1C];
    Proxy proxy;
    char pad_40[0x54 - 0x40];
    unsigned char node;
} State;

typedef struct {
    char pad_00[0x18];
    unsigned char active;
    unsigned char mode;
    char pad_1A[2];
} Node;

typedef struct {
    char pad_00[0x58];
    Node *nodes;
} NodeTable;

typedef struct {
    char pad_00[0x2C];
    int area;
    NodeTable *table;
    char pad_34[8];
    Obj *prey;
} Owner;

struct Obj {
    char pad_00[0x30];
    Vec4 pos;
    Type *type;
    unsigned char b44;
    unsigned char mode;
    char pad_46[0x54 - 0x46];
    Owner *owner;
    State *state;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;
    char pad_68[0x70 - 0x68];
    float timer;
};

typedef struct {
    char pad[0x68];
} Pool;

extern Pool D_00246BF8[];
extern float D_0023D5D0[];
extern float D_002227C0;

extern void func_01AC80(Vec4 *out);
extern int func_08B060(int area, Vec4 *point);
extern int func_030820(float amount, Owner *out, Obj *actor, float *other, unsigned int flags);
extern void func_1B3F68(Obj *o, int b, int r);
extern void func_09BF28(Pool *pool, unsigned int id);
extern void func_09B940(Pool *pool, Proxy *p, Vec3 *lo, Vec3 *hi, unsigned int bits);
extern int func_083710(Obj *o);
extern void func_0835F8(Obj *o, int a, int b, int c, float f, float g);

static __inline__ Vec3 *Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
    return d;
}

static __inline__ void Copy(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Release(Pool *pool, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_09BF28(pool, *id);
        *id = 0xFFFF;
    }
}

static __inline__ Node *GetNode(NodeTable *table, unsigned char index)
{
    Node *node = table->nodes;

    node += index;
    return node;
}

static __inline__ unsigned char CaughtPrey(Obj *o, Owner *owner)
{
    Vec4 point;
    float dx;
    float dz;

    if (owner->prey != 0) {
        if (owner->prey->mode != 2) {
            return 0;
        }
        owner->prey = 0;
    }
    func_01AC80(&point);
    if (func_08B060(owner->area, &point) == 0) {
        return 0;
    }
    dx = o->pos.x - point.x;
    dz = o->pos.z - point.z;
    return dx * dx + dz * dz <= 625.0f;
}

static __inline__ int Chase(Obj *o, Owner *owner)
{
    Vec4 last;

    Copy(&last, &o->pos);
    return func_030820(D_002227C0, owner, o, D_0023D5D0, 0);
}

static __inline__ unsigned int GetBits(Obj *o)
{
    Rec34 *rec;
    unsigned int base;
    unsigned int alt;
    unsigned int f;

    rec = &o->type->recs[o->b44];
    base = o->flags & 0x1420;
    alt = base | 1;
    f = base | 0x81;
    if (rec->w0C == 0)
        f = alt;
    if (rec->w10 != 0)
        f |= 0x100;
    if (rec->w14 != 0)
        f |= 0x200;
    if (o->type->b3F == 1)
        f |= 0x800;
    if ((o->flags >> 3) & 1)
        f |= 0x400;
    return f;
}

static __inline__ void Refresh(Proxy *p)
{
    Vec3 lo;
    Vec3 hi;
    Vec3 *low;
    Obj *t;
    unsigned int pool;
    unsigned int bits;

    t = p->target;
    low = Add(&lo, &p->lo, (Vec3 *)&t->pos);
    Add(&hi, &p->hi, (Vec3 *)&t->pos);
    bits = GetBits(t) | p->u22;
    pool = p->b20;
    Release(&D_00246BF8[p->b3], &p->id);
    p->b3 = pool;
    func_09B940(&D_00246BF8[pool], p, low, &hi, bits);
}

void func_1B45D8(Obj *o)
{
    Owner *owner;
    State *st;
    int r;

    owner = o->owner;
    st = o->state;
    if (CaughtPrey(o, owner)) {
        func_1B3F68(o, o->mode, 5);
        return;
    }
    if (o->timer <= 0.0f) {
        func_1B3F68(o, o->mode, 2);
        return;
    }
    if (GetNode(owner->table, st->node)->mode == 1) {
        func_1B3F68(o, o->mode, 4);
        return;
    }
    r = Chase(o, owner);
    Refresh(&st->proxy);
    if (r != 1) {
        func_1B3F68(o, o->mode, 2);
        return;
    }
    if (func_083710(o) != 0xB) {
        func_0835F8(o, 0xB, 0, 1, 0.25f, 0.0f);
    }
}
