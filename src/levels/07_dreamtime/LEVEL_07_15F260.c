/* RAC5 role
 * Symbol: func_15F260
 * Name: CrateHealthSpawnedUpdate
 * Kind: descriptive
 * Subsystem: Crates / Health crate
 * Confidence: medium
 * Behavior: Updates one spawned health crate. On the first call it creates a
 *   marker for the crate. Mode 0 looks for the crate or ground below and
 *   chooses resting mode 1 or falling mode 3; mode 1 switches to falling when
 *   its support is destroyed or falls. While falling it moves with its support
 *   or by its own fall step, moves the marker by the same amount and registers
 *   its new bounds in the collision grid.
 * Evidence: The class table names this slot CrateHealthSpawned update.
 *   func_1D72A8 advances the fall and returns the moved height, func_1AEC08
 *   adds a triple to the marker position, func_1D73C8 resets the fall record
 *   and func_0973F8 inserts the node into the grid D_00244FF8. The meaning of
 *   the marker created by func_1E9C98 is not proven.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x15F260; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x15F260 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct ModelEntry {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[0x1C];
} ModelEntry;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor Actor;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[8];
    unsigned short bits;
    char pad0E;
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
} Proxy;

typedef struct Fall {
    Actor *support;
    float speed;
    float limit;
    float height;
    void *marker;
} Fall;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    char pad46[0xE];
    Fall *fall;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern void *D_0021B7C4;
extern Vec3 D_0023FC28;
extern Pool D_00244FF8[];

extern void *func_1E9C98(void *pool, int kind, Actor *o);
extern void func_1AEC40(void *marker, Actor *o);
extern Actor *func_1D6BF8(Actor *o);
extern long long func_014B10(void *, Vec4 *pos, void *out, int a, int mask, float);
extern void func_1D72A8(Actor *o, float *moved);
extern void func_1AEC08(void *marker, Vec3 *delta);
extern void func_1D73C8(Actor *o);
extern void func_11E430(Vec4 *out, const Vec3 *extent, const Vec4 *right, const Vec4 *up, const Vec4 *forward);
extern void func_0973F8(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern void func_15D678(Actor *o);

static inline void AddScaled(Vec4 *d, const Vec4 *a, const Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Sub(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Add(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline unsigned int ProxyFlags(Actor *o)
{
    Model *model = o->model;
    ModelEntry *entry = &model->entries[o->model_index];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (entry->option0C == 0)
        fl = alt;
    if (entry->option10 != 0)
        fl |= 0x100;
    if (entry->option14 != 0)
        fl |= 0x200;
    if (model->mode == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static inline void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static inline void GetCenter(Vec4 *center, Vec4 *extent, Actor *o, const Vec4 *right, const Vec4 *up, const Vec4 *forward)
{
    func_11E430(extent, &D_0023FC28, right, up, forward);
    AddScaled(center, &o->pos, up, -0.5f);
}

static inline void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    proxy->far = far;
    func_0973F8(&D_00244FF8[far], proxy, min, max, flags);
}

void func_15F260(Actor *o)
{
    Fall *fall = o->fall;
    Proxy *proxy;
    Actor *support;
    Vec3 delta;
    int mode;

    if (fall->marker == 0) {
        fall->marker = func_1E9C98(D_0021B7C4, 0, o);
        func_1AEC40(fall->marker, o);
    }
    mode = o->mode;
    proxy = o->proxy;
    support = fall->support;
    if (mode == 0) {
        fall->support = func_1D6BF8(o);
        proxy->bits |= 8;
        o->mode = (fall->support != 0 || ((int (*)(float height, Vec4 *pos, void *out, int a, int mask, int b))func_014B10)(0.2f, &o->pos, 0, 1, 0x39, 0) != 0) ? 1 : 3;
        proxy->bits &= ~8;
    } else if (mode == 1) {
        if (support != 0) {
            if (support->flags & 6) {
                fall->support = 0;
                o->mode = 3;
            } else if (support->mode == 3) {
                o->mode = 3;
            }
        }
    } else if (mode == 3) {
        if (support == 0) {
            func_1D72A8(o, &delta.y);
            delta.x = delta.z = 0.0f;
            if (fall->marker != 0)
                func_1AEC08(fall->marker, &delta);
        } else if ((support->flags & 1) == 0) {
            fall->support = 0;
        } else if (support->mode == 3) {
            delta.x = 0.0f;
            delta.z = 0.0f;
            delta.y = support->pos.y - o->pos.y + 1.0f;
            o->pos.y += delta.y;
            if (fall->marker != 0)
                func_1AEC08(fall->marker, &delta);
        } else {
            delta.x = 0.0f;
            delta.z = 0.0f;
            delta.y = support->pos.y - o->pos.y + 1.0f;
            o->pos.y += delta.y;
            o->mode = 1;
            func_1D73C8(o);
            if (fall->marker != 0)
                func_1AEC08(fall->marker, &delta);
        }
        Unlink(proxy);
        {
            Vec4 min;
            Vec4 max;
            Vec4 extent;
            Vec4 center;
            Vec4 *lo = &min;

            GetCenter(&center, &extent, o, &o->right, &o->up, &o->forward);
            Sub(lo, &center, &extent);
            Add(&max, &center, &extent);
            InsertProxy(proxy, lo, &max, 0, ProxyFlags(o));
        }
    }
    func_15D678(o);
}
