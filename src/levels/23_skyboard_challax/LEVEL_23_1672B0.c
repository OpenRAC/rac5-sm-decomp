/* RAC5 role
 * Symbol: func_1672B0
 * Name: RescaleAndRegisterProxy
 * Kind: descriptive
 * Subsystem: Objects / Collision registration
 * Confidence: high
 * Behavior: Scales each of the three axes of the object to the length stored
 *   in its state, unless the axis is almost zero. It rebuilds the collision
 *   flags from the object flags and its model record and computes the bounds.
 *   With bounds, the proxy node is unlinked and registered again in the near
 *   grid, or in the far grid when the bounds are wider than eight units in x
 *   or z. Without bounds the node is only unlinked.
 * Evidence: sqrtf gives the axis lengths, func_078CC8 computes the two
 *   bounds from the model of the node and its result selects the branch, and
 *   func_08AF90 adds the node to one of the grids of D_001FCB78. The use of
 *   the single flag bits is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1672B0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1672B0 */
typedef struct { float x, y, z; } Vec3;
typedef struct Node {
    struct Node *next;
    char pad4[0xB];
    unsigned char f0F;
    void *f10;
    struct Node *prev;
} Node;
typedef struct {
    char pad0[4];
    Node n;
    float len;
} Info;
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    char pad18[0x34 - 0x18];
} Entry;
typedef struct {
    char pad0[4];
    Entry *table;
    char pad8[0x3F - 8];
    unsigned char f3F;
} Owner;
typedef struct {
    Vec3 c;
    char padc[4];
    Vec3 b;
    char pad1c[4];
    Vec3 a;
    char pad2c[0x40 - 0x2C];
    Owner *owner;
    unsigned char idx;
    char pad45[0x58 - 0x45];
    Info *info;
    char pad5c[0x64 - 0x5C];
    unsigned int flags;
} Obj;

extern float sqrtf(float x);
typedef struct {
    char pad0[0x68];
} Grid;

extern int func_078CC8(float *a, float *b, void *model);
extern void func_08AF90(Grid *grid, Node *node, float *lo, float *hi, unsigned int flags);
extern Grid D_001FCB78[];

static inline void Scale(Vec3 *v, float k)
{
    float n2;
    float inv;

    n2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(n2 < 2.384185791015625e-07f)) {
        inv = k / sqrtf(n2);
        v->x = v->x * inv;
        v->y = v->y * inv;
        v->z = v->z * inv;
    }
}

static inline int IsFar(float *a, float *b)
{
    float dx = b[0] - a[0];
    float dz = b[2] - a[2];

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static inline void Unlink(Node *n)
{
    if (n->prev != 0) {
        n->prev->next = n->next;
        if (n->next != 0)
            n->next->prev = n->prev;
        n->prev = 0;
    }
}

static inline void Register(Node *n, float *lo, float *hi, int set, unsigned int flags)
{
    Unlink(n);
    n->f0F = set;
    func_08AF90(&D_001FCB78[set], n, lo, hi, flags);
}

void func_1672B0(Obj *o)
{
    Info *info;
    Node *n;
    float lo[4];
    float hi[4];
    Entry *e;
    unsigned int f;

    info = o->info;
    Scale(&o->a, info->len);
    Scale(&o->b, info->len);
    Scale(&o->c, info->len);
    n = &info->n;
    e = &o->owner->table[o->idx];
    f = (o->flags & 0x1420) | 1;
    if (e->fC != 0)
        f |= 0x80;
    if (e->f10 != 0)
        f |= 0x100;
    if (e->f14 != 0)
        f |= 0x200;
    if (o->owner->f3F == 1)
        f |= 0x800;
    if ((o->flags >> 3) & 1)
        f |= 0x400;
    if (func_078CC8(lo, hi, n->f10) != 0)
        Register(n, lo, hi, IsFar(lo, hi), f);
    else
        Unlink(&info->n);
}
