/* RAC5 role
 * Symbol: func_16E730
 * Name: ActivateClankBotHouse
 * Kind: descriptive
 * Subsystem: Objects / Clank bot house
 * Confidence: high
 * Behavior: Activates a clank bot house. It resolves the stored link to its
 *   target object and returns 0 when there is no target or the target has not
 *   set its first flag. Otherwise it resets the state, builds the shared
 *   collision block of the model on first use, prepares its proxy node,
 *   computes the collision flags and registers the node in the near or far
 *   grid when bounds are available. It then returns 1.
 * Evidence: The class table names the slot ClankBotHouse::activate.
 *   D_0021BD54 is the base added to stored links, func_088610 computes the
 *   bounds and func_09BC40 adds the node to one of the grids of D_00246BF8.
 *   The two bytes set to 0x10 and the target class are not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16E730; one complete USA placement
 */

/* LEVEL_02.REL:0x16E730 */
typedef struct {
    int kind;
    float v[4];
    float f14;
    float f18;
    char pad1C[0x28 - 0x1C];
} Block;

typedef struct {
    char b0;
    char pad1[3];
    Block *blk;
} Link;

typedef struct {
    char pad0[0xC];
    Link *w0C;
    Link *w10;
    int w14;
    char pad18[0x28 - 0x18];
    float f28;
    char pad2C[0x34 - 0x2C];
} Rec;

typedef struct {
    char pad0[4];
    Rec *recs;
    char pad8[0x3F - 8];
    unsigned char b3F;
} Cfg;

typedef struct Obj Obj;

typedef struct {
    int w0;
    char pad4[0xE - 4];
    unsigned char kind;
    unsigned char far;
    Obj *owner;
    int link;
} Node;

typedef struct {
    char pad0[0x40];
    int w40;
    char pad44[0x64 - 0x44];
    unsigned int flags;
} Target;

typedef struct {
    char pad0[0xC];
    Target *target;
} House;

typedef struct {
    char pad[0x68];
} Entry;

struct Obj {
    char pad0[0x40];
    Cfg *cfg;
    unsigned char idx;
    unsigned char b45;
    char pad46[0x54 - 0x46];
    House *house;
    Node *node;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x76 - 0x68];
    unsigned char b76;
    unsigned char b77;
};

extern int D_0021BD54;
extern Link D_003AB138;
extern Block D_003AB110;
extern float D_0022CDF8[4];
extern Entry D_00246BF8[];

extern int func_088610(float *a, float *b, Obj *o);
extern void func_09BC40(Entry *e, Node *n, float *a, float *b, unsigned int flags);

static __inline__ int Resolve(Target **link)
{
    Target *t;

    if (*link == 0) {
        return 0;
    }
    t = (Target *)(D_0021BD54 + (int)*link);
    if (t->w40 == 0) {
        *link = 0;
        return 0;
    }
    *link = t;
    return 1;
}

static __inline__ void Copy4(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __inline__ int IsFar(float *a, float *b)
{
    float dx = b[0] - a[0];
    float dz = b[2] - a[2];

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Register(Node *n, float *lo, float *hi, int set, unsigned int flags)
{
    n->far = set;
    func_09BC40(&D_00246BF8[set], n, lo, hi, flags);
}

static __inline__ unsigned int BuildFlags(Obj *o)
{
    Rec *rec = &o->cfg->recs[o->idx];
    unsigned int base = o->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int fl = base | 0x81;

    if (rec->w0C == 0)
        fl = plain;
    if (rec->w10 != 0)
        fl |= 0x100;
    if (rec->w14 != 0)
        fl |= 0x200;
    if (o->cfg->b3F == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

int func_16E730(Obj *o)
{
    House *house;
    Node *n;
    float p0[4];
    float p1[4];
    unsigned int fl;

    house = o->house;
    if (Resolve(&house->target) == 0)
        return 0;
    if ((house->target->flags & 1) == 0)
        return 0;
    o->b45 = 0;
    o->b77 = 0x10;
    o->b76 = 0x10;
    if (o->cfg->recs->w0C == 0) {
        o->cfg->recs->w10 = &D_003AB138;
        D_003AB138.b0 = 1;
        D_003AB138.blk = &D_003AB110;
        D_003AB110.kind = 4;
        D_003AB110.f14 = 0.4f;
        Copy4(D_003AB110.v, D_0022CDF8);
        D_003AB110.f18 = 0.7f;
        o->cfg->recs[o->idx].f28 = 0.2f;
    }
    n = o->node;
    n->kind = 2;
    n->owner = o;
    n->link = 0;
    n->w0 = 0;
    fl = BuildFlags(o) | 0x10;
    if (func_088610(p0, p1, o) != 0)
        Register(n, p0, p1, IsFar(p0, p1), fl);
    o->b77 = 0x10;
    o->b76 = 0x10;
    return 1;
}
