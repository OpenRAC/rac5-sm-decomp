/* RAC5 role
 * Symbol: func_13A0E0
 * Name: CrateAmmoSpawned_Update
 * Kind: descriptive
 * Subsystem: Actors / Crate pickups
 * Confidence: high
 * Behavior: Steps the pickup by its mode. In mode 0 it looks for an object
 *   or ground under it and becomes resting (1) or falling (3). In mode 1 it
 *   starts to fall when its support is gone or falls. In mode 3 it falls
 *   through func_176FF8 or stays one unit above its support, then unlinks its
 *   collision proxy, computes the world box and registers the proxy again.
 * Evidence: The function is the update slot of the classes CrateAmmoSpawned,
 *   CrateMod and CrateUpgrade. func_0FAF60 turns the half sizes at D_001CA758
 *   into world extents, and func_086B98 is the proxy registration shared by
 *   the other actors of the level. The meaning of the individual flag bits is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x13A0E0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x13A0E0 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Part {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[8];
    unsigned short flags;
    unsigned char b0E;
    unsigned char pool;
    char pad10[4];
    struct Proxy *prev;
} Proxy;

typedef struct Crate {
    Vec4 right;
    Vec4 up;
    Vec4 at;
    Vec4 pos;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    struct Crate **support;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
} Crate;

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern Pool D_001CF6F8[];
extern Vec4 D_001CA758;

extern Crate *func_176948(Crate *o);
extern long func_013A38(Vec4 *pos, float *height, int a, int b, int c, float reach);
extern void func_176FF8(Crate *o, float *height);
extern void func_177118(char *o);
extern void func_0FAF60(Vec4 *extent, Vec4 *size, Vec4 *right, Vec4 *up, Vec4 *at);
extern void func_086B98(Pool *pool, Proxy *proxy, Vec4 *lo, Vec4 *hi, unsigned int bits);

static __inline__ void Unlink(Proxy *p)
{
    if (p->prev != 0) {
        p->prev->next = p->next;
        if (p->next != 0)
            p->next->prev = p->prev;
        p->prev = 0;
    }
}

static __inline__ void AddScaled(Vec4 *d, Vec4 *a, Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Add(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void GetCenter(Vec4 *center, Vec4 *extent, Crate *o, Vec4 *right, Vec4 *up, Vec4 *at)
{
    func_0FAF60(extent, &D_001CA758, right, up, at);
    AddScaled(center, &o->pos, up, -0.5f);
}

static __inline__ unsigned int GetBits(Crate *o)
{
    unsigned int bits;
    unsigned int keep;
    unsigned int plain;
    Part *part;

    part = &o->model->parts[o->part];
    keep = o->flags & 0x1420;
    plain = keep | 1;
    bits = keep | 0x81;
    if (part->w0C == 0)
        bits = plain;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ void Register(Crate *o, Proxy *p)
{
    Vec4 lo;
    Vec4 hi;
    Vec4 extent;
    Vec4 center;
    unsigned int bits;

    GetCenter(&center, &extent, o, &o->right, &o->up, &o->at);
    Sub(&lo, &center, &extent);
    Add(&hi, &center, &extent);
    bits = GetBits(o);
    p->pool = 0;
    func_086B98(D_001CF6F8, p, &lo, &hi, bits);
}

void func_13A0E0(Crate *o)
{
    Crate **support;
    Proxy *p;
    Crate *s;

    support = o->support;
    p = o->proxy;
    s = *support;
    if (o->mode == 0) {
        *support = func_176948(o);
        p->flags |= 8;
        if (*support != 0 || func_013A38(&o->pos, 0, 1, 0x39, 0, 0.2f))
            o->mode = 1;
        else
            o->mode = 3;
        p->flags &= ~8;
    } else if (o->mode == 1) {
        if (s != 0) {
            if (s->flags & 6) {
                *support = 0;
                o->mode = 3;
            } else if (s->mode == 3) {
                o->mode = 3;
            }
        }
    } else if (o->mode == 3) {
        if (s == 0) {
            func_176FF8(o, 0);
        } else if (!(s->flags & 1)) {
            *support = 0;
        } else if (s->mode == 3) {
            o->pos.y = s->pos.y + 1.0f;
        } else {
            o->pos.y = s->pos.y + 1.0f;
            o->mode = 1;
            func_177118((char *)o);
        }
        Unlink(p);
        Register(o, p);
    }
}
