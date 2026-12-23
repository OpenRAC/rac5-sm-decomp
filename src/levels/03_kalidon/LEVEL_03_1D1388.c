/* RAC5 role
 * Symbol: func_1D1388
 * Name: TMRobotTorsoA::activate
 * Kind: descriptive
 * Subsystem: Moby classes / TMRobotTorsoA
 * Confidence: high
 * Behavior: Clears the 0x80-byte state of the torso. For a detached torso it
 *   enters state 8, registers the collision box in the small or large pool,
 *   starts animation 0x15 and returns 1. Otherwise it installs the update
 *   callback and returns 0 when the start state is above 6, func_02F7B8
 *   rejects the settings or a required link is missing. It then attaches the
 *   torso to its carrier, to its path or to the ground depending on the state,
 *   sets a 45-frame timer, reads one value of the per-level tuning table and
 *   returns 1.
 * Evidence: The class table names this slot TMRobotTorsoA::activate.
 *   func_1D3800 is stored in the update slot at offset 0xDC, func_16AE70
 *   writes the object and the callback in the lists of the carrier, and
 *   D_00232D00 is indexed by the level D_002336F0 and by the slot from
 *   func_028170. That the byte at 0x52 marks a detached torso is inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D1388; one complete USA placement
 */

/* LEVEL_03.REL:0x1D1388 */
extern void *memset(void *p, int c, unsigned int n);

typedef struct Obj Obj;

typedef struct Ent {
    char pad0[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad18[0x10];
    float f_28;
    char pad2C[8];
} Ent;

typedef struct Cfg {
    char pad0[4];
    Ent *ents;
    char pad8[0x37];
    unsigned char sel_3F;
} Cfg;

typedef struct Handler {
    char pad0[0xDC];
    void (*upd)(Obj *o);
} Handler;

typedef struct Dock {
    char pad0[0x60];
    unsigned char count;
} Dock;

typedef struct Carrier {
    char pad0[0x40];
    int w40;
    char pad44[0x14];
    Dock *dock;
} Carrier;

typedef struct Setup {
    char pad0[0x29];
    unsigned char b29;
    char pad2A[2];
    int leader;
    char pad30[4];
    int path;
    Carrier *carrier;
    char pad3C[4];
    int w40;
    char pad44[0xE];
    unsigned char b52;
} Setup;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Node {
    char pad0[3];
    unsigned char b3;
    Obj *target;
    Vec3 low;
    Vec3 high;
    unsigned char slot;
    char pad21[1];
    unsigned short extra;
    int w24;
    float speed;
    char pad2C[0x24];
    int w50;
    char pad54[0x26];
    unsigned char b7A;
    char pad7B[2];
    unsigned char b7D;
} Node;

struct Obj {
    char pad0[0x30];
    Vec3 pos;
    char pad3C[4];
    Cfg *cfg;
    unsigned char idx;
    unsigned char kind;
    char pad46[2];
    Handler *hdl;
    char pad4C[8];
    Setup *setup;
    Node *node;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xE];
    unsigned char b76;
    unsigned char b77;
    unsigned int flags2;
};

typedef struct {
    char pad0[0x68];
} Pool;

typedef struct {
    float values[4][4][4];
} Table;

extern int D_0021F414;
extern int D_002336F0;
extern Table D_00232D00;
extern Pool D_0024A578[];
extern void func_1D3800(Obj *o);
extern void func_1D4D00(Obj *o);
extern void func_1D47E0(Obj *o);
extern void func_013408(Node *n, Obj *o, int mode, int val);
extern void func_094EA0(Pool *pool, Node *n, Vec3 *a, Vec3 *b, unsigned int flags);
extern void func_07C938(Obj *o, float t, unsigned int idx);
extern int func_02F7B8(Setup *setup, Obj *o);
extern int func_168260(int leader, Obj *o, Setup *setup, float low, float high);
extern int func_014078(Vec3 *pos, int a, int b, float range);
extern int func_157D30(int path, Obj *o, void (*callback)(Obj *));
extern void func_16AE70(Carrier *carrier, Obj *o, void (*callback)(Obj *));
extern int func_028170(void);

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float GetTuning(int column)
{
    return D_00232D00.values[D_002336F0 - 1][func_028170()][column];
}

static __inline__ void Register(Node *n)
{
    Vec3 a;
    Vec3 b;
    Obj *o;
    Cfg *cfg;
    Ent *ent;
    unsigned int m;
    unsigned int alt;
    unsigned int flags;
    int pool;

    o = n->target;
    Add(&a, &n->low, &o->pos);
    Add(&b, &n->high, &o->pos);
    cfg = o->cfg;
    ent = &cfg->ents[o->idx];
    m = o->flags & 0x1420;
    alt = m | 1;
    flags = m | 0x81;
    if (ent->a_0C == 0) {
        flags = alt;
    }
    if (ent->b_10 != 0) {
        flags |= 0x100;
    }
    if (ent->c_14 != 0) {
        flags |= 0x200;
    }
    if (cfg->sel_3F == 1) {
        flags |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        flags |= 0x400;
    }
    pool = n->slot;
    n->b3 = pool;
    func_094EA0(&D_0024A578[pool], n, &a, &b, flags | n->extra);
}

static __inline__ int Resolve(Carrier **slot)
{
    Carrier *c;

    if (*slot == 0) {
        return 0;
    }
    c = (Carrier *)(D_0021F414 + (int)*slot);
    if (c->w40 == 0) {
        *slot = 0;
        return 0;
    }
    *slot = c;
    return 1;
}

static __inline__ void AttachToCarrier(Carrier **slot, Obj *o, void (*callback)(Obj *))
{
    if (Resolve(slot)) {
        if ((*slot)->dock->count < 12) {
            func_16AE70(*slot, o, callback);
        }
    } else if (callback != 0) {
        callback(o);
    }
}

int func_1D1388(Obj *o)
{
    Node *n;
    Setup *setup;

    n = o->node;
    setup = o->setup;
    memset(n, 0, 0x80);
    o->flags2 = (o->flags2 & 0xFFF0FFFF) | 0x20000;
    n->w24 = 0;
    n->w50 = 0;
    if (setup->b52 != 0) {
        o->b77 = 0x1E;
        o->kind = 8;
        o->flags |= 0xC10;
        func_013408(n, o, 1, 0x1010);
        Register(n);
        func_07C938(o, 0.0f, 0x15);
        n->speed = 0.1f;
        return 1;
    }
    o->hdl->upd = func_1D3800;
    if (o->kind > 6) {
        return 0;
    }
    if (func_02F7B8(setup, o) == 0) {
        return 0;
    }
    if (setup->w40 == 0) {
        return 0;
    }
    if (setup->leader == 0) {
        return 0;
    }
    if (o->kind != 4 && o->kind != 6 && o->kind != 5) {
        n->b7A = func_168260(setup->leader, o, setup, 0.5f, 1.0f);
    }
    if (o->kind == 6) {
        setup->b29 = 3;
        AttachToCarrier(&setup->carrier, o, func_1D4D00);
    } else if (setup->path != 0) {
        func_157D30(setup->path, o, func_1D47E0);
    } else if (o->kind != 5) {
        func_014078(&o->pos, 0, 1, 3.0f);
    }
    o->flags |= 0x1000;
    func_013408(n, o, 1, 0x10);
    o->cfg->ents[o->idx].f_28 = 1.1f;
    o->b76 = 0x2D;
    o->flags |= 0x1000000;
    n->speed = GetTuning(1);
    n->b7D = 0;
    return 1;
}
