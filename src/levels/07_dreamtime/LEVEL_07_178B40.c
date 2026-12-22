/* RAC5 role
 * Symbol: func_178B40
 * Name: ThrowObject
 * Kind: descriptive
 * Subsystem: Objects / Thrown object
 * Confidence: medium
 * Behavior: Creates an object of a class selected by name hash for the given
 *   thrower and places it at a position. From a horizontal direction and an
 *   elevation angle it writes a start velocity of length 1.1667, a horizontal
 *   axis perpendicular to the direction, the start height and the thrower into
 *   the object data. It then registers the collision proxy of the object with
 *   flags taken from its class record. Nothing happens when the object cannot
 *   be created.
 * Evidence: cosf and sinf split the speed into flat and vertical parts;
 *   func_07E6D8 creates the object, func_083F28 returns its bounds and
 *   func_0973F8 adds the proxy to a normal or large object grid. The class
 *   name behind the hash 0xF44DD93F is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x178B40; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x178B40 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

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

typedef struct {
    char pad00[0xF];
    unsigned char far;
    Obj *owner;
} Proxy;

typedef struct {
    Vec3 velocity;
    float start_y;
    Vec3 axis;
    Obj *thrower;
} Throw;

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Type *type;
    unsigned char b44;
    char pad45[0x54 - 0x45];
    Throw *data;
    Proxy *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xC];
    unsigned short h74;
};

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct {
    char pad[0x68];
} Grid;

extern Registry *D_0021B090;
extern Grid D_00244FF8[];

extern float cosf(float x);
extern float sinf(float x);
extern Obj *func_07E6D8(Entry *entry, unsigned int key, Obj *owner, int flags);
extern int func_083F28(Vec4 *a, Vec4 *b, Obj *o);
extern void func_0973F8(Grid *grid, Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ Entry *FindEntry(unsigned int key)
{
    Registry *r = D_0021B090;
    unsigned int i;

    for (i = 0; i < r->count; i++) {
        if (r->entries[i].key == key)
            return &r->entries[i];
    }
    return 0;
}

static __inline__ Obj *Create(unsigned int key, Obj *owner)
{
    Entry *entry = FindEntry(key);

    if (entry == 0)
        return 0;
    return func_07E6D8(entry, key, owner, 0xFF);
}

static __inline__ unsigned int ProxyFlags(Obj *o)
{
    Type *type = o->type;
    Rec *rec = &type->recs[o->b44];
    unsigned int base = o->flags & 0x1420, fl;

    fl = base | 1;
    if (rec->w0C != 0)
        fl |= 0x80;
    if (rec->w10 != 0)
        fl |= 0x100;
    if (rec->w14 != 0)
        fl |= 0x200;
    if (type->mode == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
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

static __inline__ void AddProxy(Proxy *proxy, Obj *o, unsigned int flags)
{
    Vec4 a;
    Vec4 b;

    if (func_083F28(&a, &b, o) != 0) {
        int far = IsFar(&a, &b);

        proxy->far = far;
        func_0973F8(&D_00244FF8[far], proxy, &a, &b, flags);
    }
}

void func_178B40(Obj *thrower, Vec3 *pos, Vec2 *dir, float angle)
{
    Obj *o;
    Throw *t;
    Proxy *st;
    float flat;

    o = Create(0xF44DD93F, thrower);
    if (o == 0)
        return;
    st = o->state;
    Copy(&o->pos, pos);
    t = o->data;
    Set(&t->axis, dir->z, 0.0f, -dir->x);
    flat = cosf(angle) * 1.1666667f;
    t->velocity.x = flat * dir->x;
    t->velocity.z = flat * dir->z;
    t->velocity.y = sinf(angle) * 1.1666667f;
    t->start_y = o->pos.y;
    t->thrower = thrower;
    o->h74 = 0xFFFD;
    AddProxy(st, st->owner, ProxyFlags(o));
}
