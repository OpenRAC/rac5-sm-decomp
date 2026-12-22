/* RAC5 role
 * Symbol: func_13AA70
 * Name: CrateWeapon::update
 * Kind: recovered
 * Subsystem: Actors / Crate pickups
 * Confidence: high
 * Behavior: Steps a weapon crate by its mode. In mode 0 it looks for a crate
 *   or ground below and becomes resting (1) or falling (2). In mode 1 it
 *   starts to fall when its support is gone or is falling itself. In mode 2 it
 *   falls through func_183FE8, or stays one unit above its support and comes
 *   to rest, then unlinks its collision proxy, computes the world box and
 *   registers the proxy again.
 * Evidence: config/levels/class_callbacks.tsv gives CrateWeapon update at
 *   LEVEL_16 0x13F180. The CrateAmmoSpawned update LEVEL_16_13E6D0 has the
 *   same steps with mode 3 for falling. func_0FA188 turns the half sizes at
 *   D_001D9718 into world extents and func_085AA0 registers a proxy in the
 *   pool. The meaning of the single flag bits is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x13AA70; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x13AA70 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Proxy Proxy;

struct Proxy {
    Proxy *next;
    char pad04[8];
    unsigned short flags;
    char pad0E;
    unsigned char pool;
    char pad10[4];
    Proxy **link;
};

typedef struct {
    int pad00;
    Proxy proxy;
} Node;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Crate Crate;

typedef struct {
    Crate *support;
} Support;

struct Crate {
    Vec4 right;
    Vec4 up;
    Vec4 at;
    Vec4 pos;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    Support *support;
    Node *node;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern Vec4 D_001D9718;
extern Pool D_001DE778[];
extern Crate *func_183938(Crate *o);
extern long func_013AA8(Vec4 *pos, float *height, int a, int b, int c, float reach);
extern void func_183FE8(Crate *o, float *height);
extern void func_184108(Crate *o);
extern void func_0FA188(Vec4 *extent, Vec4 *size, Vec4 *right, Vec4 *up, Vec4 *at);
extern void func_085AA0(Pool *pool, Proxy *proxy, Vec4 *lo, Vec4 *hi, unsigned int bits);

static __inline__ void SetIgnored(Proxy *p, int ignored)
{
    if (ignored)
        p->flags |= 8;
    else
        p->flags &= ~8;
}

static __inline__ void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void GetCenter(Vec4 *center, Vec4 *extent, Crate *o, Vec4 *right, Vec4 *up, Vec4 *at)
{
    func_0FA188(extent, &D_001D9718, right, up, at);
    AddScaled(center, &o->pos, up, -0.5f);
}

static __inline__ unsigned int ProxyFlags(Crate *o)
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
    Subtract(&lo, &center, &extent);
    Add(&hi, &center, &extent);
    bits = ProxyFlags(o);
    p->pool = 0;
    func_085AA0(&D_001DE778[0], p, &lo, &hi, bits);
}

void func_13AA70(Crate *o)
{
    Support *below = o->support;
    Node *node = o->node;
    Crate *support = below->support;

    if (o->mode == 0) {
        below->support = func_183938(o);
        SetIgnored(&node->proxy, 1);
        o->mode = below->support != 0 || func_013AA8(&o->pos, 0, 1, 0x39, 0, 0.2f) ? 1 : 2;
        SetIgnored(&node->proxy, 0);
    } else if (o->mode == 1) {
        if (support != 0) {
            if (support->flags & 6) {
                below->support = 0;
                o->mode = 2;
            } else if (support->mode == 2) {
                o->mode = 2;
            }
        }
    } else if (o->mode == 2) {
        Proxy *proxy;

        if (support == 0) {
            func_183FE8(o, 0);
        } else if (!(support->flags & 1)) {
            below->support = 0;
        } else if (support->mode == 3) {
            o->pos.y = support->pos.y + 1.0f;
        } else {
            o->pos.y = support->pos.y + 1.0f;
            o->mode = 1;
            func_184108(o);
        }
        proxy = &node->proxy;
        Unlink(proxy);
        Register(o, proxy);
    }
}
