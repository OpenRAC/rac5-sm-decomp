/* RAC5 role
 * Symbol: func_14B308
 * Name: CreateSwarmActor
 * Kind: descriptive
 * Subsystem: Weapons / Swarm actors
 * Confidence: medium
 * Behavior: Takes a matrix, a surface option, a flag for the first group and
 *   an index. Creates an object of class record 0x462E4E09 at the matrix,
 *   attaches it to the surface below and moves it up to three times by a
 *   random step of length 1 to 1.5 along that surface, stopping at the first
 *   contact that is not an object of class 0x90ADE4EB. Stores three values
 *   read for slot 5, and for the first group resets the surface basis to the
 *   vector D_00261AF8 and stores the index. Then selects mode 16, files the
 *   bounds of the object in the collision grid and returns the object, or 0
 *   when it was not created.
 * Evidence: The caller LEVEL_01:0x138FF8 fills a pool with up to four of
 *   these objects around one point. func_20A6A0 is the sweep-and-move along a
 *   surface and func_09D490 files a node in a grid of D_0027E978. The meaning
 *   of the values returned by func_025B58 and func_025518 and of mode 16 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x14B308; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x14B308 */
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;
typedef struct State State;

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
    char pad00[0xC];
    int f0C;
    int f10;
    int f14;
    char pad18[0x1C];
} Rec;

typedef struct {
    int f00;
    Rec *recs;
    char pad08[0x1C];
    unsigned int hash;
    char pad28[0x17];
    unsigned char f3F;
} Class;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char far;
    void *owner;
    struct Proxy *prev;
} Proxy;

typedef struct {
    Vec2 flat;
    Vec3 normal;
    int contact;
    int surface;
    int slots[8];
} Surface;

struct State {
    Proxy proxy;
    char pad18[4];
    Surface surface;
    char pad58[0x90];
    unsigned int proxyFlags;
    char padEC;
    unsigned char falling;
    unsigned char kind;
    char padEF[2];
    unsigned char level;
    unsigned char bonus;
    unsigned char extra;
};

struct Obj {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    Class *class;
    unsigned char idx;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x10];
    Obj *obj;
    int type;
    char pad18[8];
} Hit;

typedef struct {
    char pad00[0x68];
} Pool;

extern Registry *D_0024FC50;
extern Vec3 D_00261AF8;
extern char D_002652B8[];
extern Pool D_0027E978[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern Obj *func_0844E0(Entry *entry, unsigned int key, void *matrix, int flags);
extern void func_20A5E0(Surface *surface, Obj *obj, int fixed);
extern void func_136E30(Vec3 *out, Surface *surface, Vec2 *step);
extern int func_20A6A0(Surface *surface, Obj *obj, Vec3 *step, void *settings, int mode, Hit *hit);
extern int func_025B58(int slot, int bank);
extern int func_025518(int slot, int option, int bank);
extern void func_14BA58(Obj *obj, unsigned char mode, int force);
extern int func_089D30(void *min, void *max, void *owner);
extern void func_09D490(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->entries[i].key == key)
            return &D_0024FC50->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int key, void *matrix)
{
    Entry *entry = FindEntry(key);

    if (entry == 0)
        return 0;
    return func_0844E0(entry, key, matrix, 0xFF);
}

static inline float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline void Scale2(Vec2 *v, float k)
{
    v->x *= k;
    v->y *= k;
}

static inline void Flatten(Vec2 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void ResetSurface(State *state)
{
    unsigned int i;

    Flatten(&state->surface.flat, &D_00261AF8);
    Copy(&state->surface.normal, &D_00261AF8);
    state->surface.contact = 0;
    state->surface.surface = 0;
    for (i = 0; i < 8; i++)
        state->surface.slots[i] = 0;
}

static inline unsigned int ProxyFlags(Obj *o)
{
    Class *class = o->class;
    Rec *rec = &class->recs[o->idx];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (rec->f0C == 0)
        fl = alt;
    if (rec->f10 != 0)
        fl |= 0x100;
    if (rec->f14 != 0)
        fl |= 0x200;
    if (class->f3F == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static inline int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    proxy->far = far;
    func_09D490(&D_0027E978[far], proxy, min, max, flags);
}

static inline void RegisterProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_089D30(&min, &max, proxy->owner) != 0)
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
}

Obj *func_14B308(void *matrix, int fixed, int falling, unsigned char kind)
{
    Obj *obj = Create(0x462E4E09, matrix);
    State *state;
    Surface *surface;
    unsigned int i;

    if (obj == 0)
        return 0;
    state = obj->state;
    obj->flags |= 0x10;
    surface = &state->surface;
    func_20A5E0(surface, obj, fixed);
    for (i = 0; i < 3; i++) {
        Vec2 step;
        Vec3 move;
        Hit hit;

        {
            float angle = (float)rand() * 4.656612873077393e-10f * 2.0f * 3.1415927410125732f;

            step.x = cosf(angle);
            step.y = sinf(angle);
            Scale2(&step, RandomFloat(1.0f, 1.5f));
            func_136E30(&move, surface, &step);
        }
        if (func_20A6A0(&state->surface, obj, &move, D_002652B8, 0, &hit)
            && (hit.type != 2 || hit.obj->class->hash != 0x90ADE4EB))
            break;
    }
    state->falling = falling;
    state->level = func_025B58(5, -1);
    state->bonus = func_025518(5, 10, -1);
    state->extra = func_025518(5, 11, -1);
    state->proxyFlags = 0x1010;
    if (falling) {
        ResetSurface(state);
        state->kind = kind;
    }
    state->proxyFlags |= 0x40;
    func_14BA58(obj, 16, 0);
    RegisterProxy(&state->proxy, ProxyFlags(obj) | state->proxyFlags);
    return obj;
}
