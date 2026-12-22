/* RAC5 role
 * Symbol: func_198EA0
 * Name: UpdateOwnerProxy
 * Kind: descriptive
 * Subsystem: Collision / Proxy
 * Confidence: high
 * Behavior: Per-frame callback that keeps a collision proxy up to date. It
 *   does nothing in state 1. Otherwise it clears a state byte and flag bit 10,
 *   and when the low three flag bits are 1 it registers the proxy of the owner
 *   on the first call. On later calls it recomputes the bounds, removes the
 *   old entry and adds the new one to the grid for normal or for large
 *   objects, or only removes the entry when no bounds exist.
 * Evidence: func_07B530 returns the bounds of the owner, func_08E4A8 removes
 *   an entry by index and func_08DEC0 adds one; an index of 0xFFFF marks a
 *   proxy that is not in a grid. The class of the object is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x198EA0; one complete USA placement
 */

/* LEVEL_06.REL:0x198EA0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad00[4];
    Rec *recs;
    char pad08[0x3F - 8];
    unsigned char mode;
} Type;

typedef struct Obj Obj;

typedef union {
    unsigned int all;
    struct {
        unsigned int mode : 3;
        unsigned int bit3 : 1;
        unsigned int bit4 : 1;
        unsigned int bits5 : 5;
        unsigned int bit10 : 1;
        unsigned int bits11 : 21;
    } b;
} Flags;

typedef struct {
    unsigned short index;
    unsigned char unk_02;
    unsigned char far;
    Obj *owner;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad08[0x16 - 8];
    unsigned char b16;
    char pad17[0x39 - 0x17];
    unsigned char started;
} State;

struct Obj {
    char pad00[0x40];
    Type *type;
    unsigned char b44;
    unsigned char b45;
    char pad46[0x58 - 0x46];
    State *state;
    char pad5C[8];
    Flags flags;
};

typedef struct {
    char pad[0x68];
} Grid;

extern Grid D_0021C478[];

extern int func_07B530(Vec4 *a, Vec4 *b, Obj *o);
extern void func_08E4A8(Grid *grid, unsigned int index);
extern void func_08DEC0(Grid *grid, Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ unsigned int ProxyFlags(Obj *o)
{
    Type *type = o->type;
    Rec *rec = &type->recs[o->b44];
    unsigned int base = o->flags.all & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (rec->w0C == 0)
        fl = alt;
    if (rec->w10 != 0)
        fl |= 0x100;
    if (rec->w14 != 0)
        fl |= 0x200;
    if (type->mode == 1)
        fl |= 0x800;
    if (o->flags.b.bit3)
        fl |= 0x400;
    return fl;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Release(Grid *grid, Proxy *proxy)
{
    if (proxy->index != 0xFFFF) {
        func_08E4A8(grid, proxy->index);
        proxy->index = 0xFFFF;
    }
}

static __inline__ void AddProxy(Proxy *proxy, Obj *o, unsigned int flags)
{
    Vec4 a;
    Vec4 b;

    if (func_07B530(&a, &b, o) != 0) {
        int far = IsFar(&a, &b);

        proxy->far = far;
        func_08DEC0(&D_0021C478[far], proxy, &a, &b, flags);
    }
}

static __inline__ void UpdateProxy(Proxy *proxy, Obj *o, unsigned int flags)
{
    Vec4 a;
    Vec4 b;

    if (func_07B530(&a, &b, o) != 0) {
        int far = IsFar(&a, &b);

        Release(&D_0021C478[proxy->far], proxy);
        proxy->far = far;
        func_08DEC0(&D_0021C478[far], proxy, &a, &b, flags);
    } else {
        Release(&D_0021C478[proxy->far], proxy);
    }
}

void func_198EA0(Obj *o)
{
    State *st = o->state;

    if (o->b45 == 1)
        return;
    st->b16 = 0;
    o->flags.b.bit10 = 0;
    if (o->flags.b.mode != 1)
        return;
    if (st->started != 0) {
        UpdateProxy(&st->proxy, st->proxy.owner, ProxyFlags(o) | 0x10);
    } else {
        st->started = 1;
        AddProxy(&st->proxy, st->proxy.owner, ProxyFlags(o) | 0x10);
    }
}
