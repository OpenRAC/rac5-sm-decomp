/* RAC5 role
 * Symbol: func_168038
 * Name: PowerCellCanister::activate
 * Kind: descriptive
 * Subsystem: Moby classes / PowerCellCanister
 * Confidence: high
 * Behavior: Resolves the six socket links of the canister against the level
 *   base. When func_112E00 is not zero it clears bit 0 of the sockets, removes
 *   their collision entries and returns -1; it returns 0 when the target link
 *   has no model. It then stores one point per socket, 6.114 units along the
 *   socket axis or a fixed point for the own socket, finds the cell kind in a
 *   table of three, submits a marker effect and starts its animation. Finally
 *   it registers its own collision box in the small or large pool, sets a tint
 *   and returns 1.
 * Evidence: The class table names this slot PowerCellCanister::activate.
 *   D_001D68E8 holds the three kinds and D_001D68F8 the animation speed for
 *   each, func_159930 queues an effect record at the position of the object,
 *   and func_086440 and func_085E58 remove and insert entries of the
 *   D_001DE3F8 pools. The meaning of the value returned by func_168C98, a
 *   socket number plus one, comes from its use as an index.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x168038; one complete USA placement
 */

/* LEVEL_16.REL:0x168038 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Obj Obj;

typedef struct {
    unsigned short id;
    unsigned char kind;
    unsigned char slot;
} Handle;

typedef struct {
    char pad00[0x10];
    Vec3 up;
    char pad1C[0x14];
    Vec3 pos;
    char pad3C[4];
    int ready;
    char pad44[0x10];
    Handle handle;
    char pad58[9];
    unsigned char flags;
} Socket;

typedef struct {
    int group;
    int index;
    Socket *sockets[6];
    Socket *target;
} Setup;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[8];
    int kind;
    char pad24[0x10];
} Row;

typedef struct {
    char pad00[4];
    Row *rows;
    char pad08[0x37];
    unsigned char b3F;
} Table;

typedef struct {
    Handle handle;
    Obj *owner;
    char pad08[0x14];
    Vec3 points[6];
    unsigned int marker;
    unsigned char type;
    unsigned char b69;
    unsigned char b6A;
    char pad6B;
    unsigned char b6C;
} State;

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Table *table;
    unsigned char idx;
    char pad45[0xF];
    Setup *setup;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[4];
    unsigned int color;
    char pad70[7];
    unsigned char b77;
};

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    int base;
} Level;

extern Level D_001B48A4;
extern Pool D_001DE3F8[];
extern int D_001D68E8[3];
extern const unsigned char D_001D68F8[];
extern Vec3 D_001D69B0;

extern unsigned int func_112E00(void);
extern int func_112E48(void);
extern void func_086440(Pool *pool, unsigned int id);
extern int func_168C98(Obj *o);
extern void func_1044F0(Vec3 *out, Socket *socket, Vec3 *point);
extern void func_159930(float scale, Socket *target, unsigned int group, Obj *o, Vec3 *pos, unsigned int control, int (*callback)(Obj *), unsigned int index);
extern int func_168BA8(Obj *o);
extern int func_11DA48(unsigned int group, unsigned int kind);
extern void func_11D978(float a, float b, int marker);
extern int func_0748A0(Vec4 *low, Vec4 *high, Obj *o);
extern void func_085E58(Pool *pool, State *state, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ int Resolve(Socket **slot)
{
    Socket *s;

    if (*slot == 0) {
        return 0;
    }
    s = (Socket *)(D_001B48A4.base + (int)*slot);
    if (s->ready == 0) {
        *slot = 0;
        return 0;
    }
    *slot = s;
    return 1;
}

static __inline__ void Release(Socket *s)
{
    Pool *pool = &D_001DE3F8[s->handle.slot];

    if (s->handle.id != 0xFFFF) {
        func_086440(pool, s->handle.id);
        s->handle.id = 0xFFFF;
    }
}

static __inline__ void Copy(Vec3 *out, Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ int Bounds(Vec4 *low, Vec4 *high, Obj *o)
{
    return func_0748A0(low, high, o);
}

static __inline__ int IsFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

int func_168038(Obj *o)
{
    Setup *setup;
    State *st;
    Row *row;
    int kind;
    unsigned int i;
    unsigned int m;
    unsigned int flags;
    int far;
    Socket **p;
    Vec3 point;
    Vec4 low;
    Vec4 high;

    setup = o->setup;
    st = o->state;
    kind = o->table->rows[o->idx].kind;
    p = setup->sockets;
    for (i = 0; i < 6; i++, p++) {
        if (*p != 0) {
            *p = (Socket *)(D_001B48A4.base + (int)*p);
        }
    }
    if (func_112E00() != 0) {
        for (i = 0; i < 6; i++) {
            if (setup->sockets[i] != 0) {
                setup->sockets[i]->flags &= 0xFE;
                Release(setup->sockets[i]);
            }
        }
        return -1;
    }
    if (Resolve(&setup->target) == 0) {
        return 0;
    }
    for (i = 0; i < 6; i++) {
        if (setup->sockets[i] != 0) {
            if (i == func_168C98(o) - 1) {
                func_1044F0(&point, setup->sockets[i], &D_001D69B0);
                Copy(&st->points[i], &point);
                break;
            }
            AddScaled(&st->points[i], &setup->sockets[i]->pos, &setup->sockets[i]->up, 6.114f);
        }
    }
    for (i = 0; i < 3; i++) {
        if (kind == D_001D68E8[i]) {
            st->type = i;
            break;
        }
    }
    if (i == 3) {
        return 0;
    }
    st->b69 = 0;
    st->b6A = 0;
    st->b6C = 0;
    func_159930(3.2f, setup->target, setup->group, o, &o->pos, 0x4D, func_168BA8, setup->index);
    if (func_112E48() != 0 || setup->group == 0) {
        st->marker = func_11DA48(setup->group, 2);
        func_11D978(0.0f, (float)D_001D68F8[st->type], st->marker);
    } else {
        st->marker = 0xFFFFFFFF;
    }
    st->handle.kind = 2;
    st->handle.id = 0xFFFF;
    st->owner = o;
    row = &o->table->rows[o->idx];
    m = o->flags & 0x1420;
    flags = m | 1;
    if (row->w0C != 0) {
        flags = m | 0x81;
    }
    if (row->w10 != 0) {
        flags |= 0x100;
    }
    if (row->w14 != 0) {
        flags |= 0x200;
    }
    if (o->table->b3F == 1) {
        flags |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        flags |= 0x400;
    }
    if (Bounds(&low, &high, o)) {
        far = IsFar(&low, &high);
        st->handle.slot = far;
        func_085E58(&D_001DE3F8[far], st, &low, &high, flags);
    }
    o->b77 = 0x40;
    o->color = 0xFF00FFFF;
    return 1;
}
