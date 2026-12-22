/* RAC5 role
 * Symbol: func_1E0B78
 * Name: InitCrateSet
 * Kind: descriptive
 * Subsystem: Objects / Crates
 * Confidence: medium
 * Behavior: Prepares a set of crates. It clears one field of every element,
 *   then resets every crate: a crate whose bit is set in the removal bitmap
 *   gets its state flags changed, each crate is linked to the set and its grid
 *   link is cleared. Every crate that is active then gets a box around its
 *   centre, half a unit along its up axis below its position, and is
 *   registered in the grid. At the end the single id slot, one counter and the
 *   shared crate state are reset.
 * Evidence: func_019F00 tests the removal bitmap, func_1E0B60 clears the
 *   crate fields, func_121690 gives the box extent from the axes and
 *   D_00241968, and func_09B940 registers the box. The routine lies among
 *   functions of the CrateShared behaviour and is called with static set
 *   records. The meaning of the shared fields in D_003B0780 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1E0B78; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1E0B78 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0xB4];
    int used;
    char padB8[4];
} Element;

typedef struct Crate Crate;

typedef struct {
    unsigned short slot;
    unsigned char kind;
    unsigned char set;
    Crate *owner;
} Link;

typedef struct Holder Holder;

struct Crate {
    Vec3 right;
    char pad0C[4];
    Vec3 up;
    char pad1C[4];
    Vec3 front;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x14];
    Holder *holder;
    char pad54[4];
    Link *link;
    char pad5C[8];
    int flags;
    char pad68[0x10];
    unsigned char state;
    char pad79[7];
};

typedef struct {
    char pad00[0xC];
    Crate *crates;
    char pad10[0x20];
    int crateCount;
    char pad34[8];
    unsigned char elementCount;
} Info;

struct Holder {
    char pad00[4];
    Info *info;
    Element *elements;
    char pad0C[0x2C];
    int ids[1];
    char pad3C[4];
    int f40;
};

typedef struct {
    char pad00[0x10];
    unsigned char enabled;
    unsigned char b11;
    char pad12[2];
    int f14;
} Shared;

extern Shared D_003B0780;
extern Vec3 D_00241968;
extern char D_00246BF8[];

extern int func_019F00(Crate *crate);
extern void func_1E0B60(Crate *crate);
extern void func_121690(Vec3 *out, const Vec3 *extent, const Vec3 *first, const Vec3 *second, const Vec3 *third);
extern void func_09B940(void *table, Link *link, Vec3 *min, Vec3 *max, int flags);

static __inline__ void Register(Link *link, Vec3 *min, Vec3 *max)
{
    link->set = 0;
    func_09B940(D_00246BF8, link, min, max, 0x181);
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void ResetCrate(Crate *c)
{
    Link *link = c->link;

    link->owner = c;
    link->kind = 2;
    link->slot = 0xFFFF;
}

static __inline__ void RegisterCrate(Crate *c)
{
    Vec3 min;
    Vec3 max;
    Vec3 ext;
    Vec3 ctr;

    func_121690(&ext, &D_00241968, &c->right, &c->up, &c->front);
    AddScaled(&ctr, &c->pos, &c->up, -0.5f);
    Sub(&min, &ctr, &ext);
    Add(&max, &ctr, &ext);
    Register(c->link, &min, &max);
}

static __inline__ void RegisterAll(Crate *c, int count)
{
    Crate *end = c + count;
    for (; c != end; c++) {
        if ((((c->flags & 0x2F) ^ 1) | (c->state & 0x18)) == 0)
            RegisterCrate(c);
    }
}

void func_1E0B78(Holder *h)
{
    Info *info = h->info;
    Element *e;
    Element *elementEnd;
    Crate *crates;
    Crate *c;
    Crate *end;
    int count;
    unsigned int i;

    crates = info->crates;
    count = info->crateCount;
    e = h->elements;
    elementEnd = e + info->elementCount;
    for (; e != elementEnd; e++)
        e->used = 0;
    end = crates + count;
    for (c = crates; c != end; c++) {
        if (func_019F00(c)) {
            c->flags &= ~1;
            c->flags &= ~6;
            c->flags |= 0x20;
        }
        c->holder = h;
        c->flags |= 0x10000;
        c->flags |= 0x8000;
        func_1E0B60(c);
        ResetCrate(c);
    }
    RegisterAll(crates, count);
    for (i = 0; i < 1; i++)
        h->ids[i] = -1;
    h->f40 = 0;
    D_003B0780.b11 = 0;
    D_003B0780.f14 = 0;
    D_003B0780.enabled = 1;
}
