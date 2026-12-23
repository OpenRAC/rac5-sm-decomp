/* RAC5 role
 * Symbol: func_01F7B0
 * Name: SweepAcceleratedSphereAgainstObjects
 * Kind: descriptive
 * Subsystem: Collision / Swept queries
 * Confidence: high
 * Behavior: Moves a sphere along an accelerated path and finds its first
 *   contact with a registered object. It gathers the proxies that overlap the
 *   given bounds from two pools and tests each one, with its mesh or, when it
 *   has none, with its shape list. Every contact shortens the time limit. When
 *   something was hit it writes the time, the kind and the object and returns
 *   1, otherwise 0.
 * Evidence: func_086688 fills the list at D_001DE4C8 from the two pools at
 *   D_001DE3F8, func_0F84D0 tests a mesh and func_01F2A8 a shape list with the
 *   same start, velocity and acceleration. The accepted caller
 *   LEVEL_01:0x021D90 computes the bounds and the clip plane and tests the
 *   level grid first. The first word of the lookup record is never read or
 *   written; the accepted LEVEL_01:0x01F5C8 has the same record.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x01F7B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x01F7B0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Mesh Mesh;
typedef struct Shape Shape;

typedef struct {
    unsigned char count;
    char pad_01[3];
    Shape *shapes;
} Part;

typedef struct {
    char pad_00[0xC];
    Part *part;
    int w_10;
    Mesh *mesh;
    char pad_18[0x34 - 0x18];
} Entry;

typedef struct {
    int w_00;
    Entry *entries;
    Mesh *mesh;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
    unsigned char idx;
} Obj;

typedef struct {
    unsigned short id;
    unsigned char kind;
    unsigned char pool;
    Obj *owner;
} Proxy;

typedef struct {
    short part;
    short flags;
} Surface;

typedef struct {
    Vec3 normal;
    Surface surface;
    Obj *object;
    int kind;
} Hit;

typedef struct {
    char pad_00[0x68];
} Pool;

/* the geometry found for one proxy and the time of its contact */
typedef struct {
    int unused_00; /* unused; the retail frame reserves these 4 bytes */
    Mesh *mesh;
    Part *part;
    float time;
} Query;

extern Proxy **D_001DE4C8;
extern Pool D_001DE3F8[2];

extern int func_086688(Proxy **list, Pool *pool, Vec3 *lo, Vec3 *hi, int a, int b);
extern int func_0F84D0(float *time, Vec3 *point, Vec3 *normal, Surface *surface, const Vec3 *start, const Vec3 *velocity,
                       const Vec3 *accel, const Vec3 *clip, Mesh *mesh, Obj *object, float radius, float duration, float offset);
extern int func_01F2A8(float *time, Vec3 *point, Vec3 *normal, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel,
                       const Shape *shapes, int count, const Obj *object, float radius, float duration);

static inline int Collect(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Proxy **list = D_001DE4C8;
    unsigned int i;

    for (i = 0; i < 2; i++)
        list += func_086688(list, &D_001DE3F8[i], lo, hi, a, b);
    return list - D_001DE4C8;
}

static inline void GetMesh(Proxy *proxy, Obj **owner, Mesh **mesh, Part **part)
{
    Entry *entry;
    Obj *o;

    switch (proxy->kind) {
    case 2:
        o = proxy->owner;
        entry = &o->model->entries[o->idx];
        *mesh = entry->mesh;
        *part = entry->part;
        *owner = o;
        break;
    case 3:
        *owner = proxy->owner;
        *mesh = (*owner)->model->mesh;
        *part = 0;
        break;
    case 4:
        *owner = proxy->owner;
        *mesh = (*owner)->model->mesh;
        *part = 0;
        break;
    default:
        *mesh = 0;
        *part = 0;
        break;
    }
}

int func_01F7B0(float *time, Vec3 *point, Hit *hit, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel, Vec3 *lo,
                Vec3 *hi, const Vec3 *clip, int a, int b, float radius, float duration, float offset)
{
    Proxy **it;
    Proxy **end;
    Proxy *found;
    int count;

    found = 0;
    count = Collect(lo, hi, a, b);
    it = D_001DE4C8;
    end = it + count;
    for (; it != end; it++) {
        Proxy *proxy = *it;
        Obj *o;
        Query query;
        Mesh **mesh;
        Part **part;

        mesh = &query.mesh;
        part = &query.part;
        GetMesh(proxy, &o, mesh, part);
        if (query.mesh != 0) {
            if (func_0F84D0(&query.time, point, &hit->normal, &hit->surface, start, velocity, accel, clip, query.mesh, o, radius, duration, offset)) {
                found = proxy;
                duration = query.time;
            }
        } else if (query.part != 0) {
            float t;

            if (func_01F2A8(&t, point, &hit->normal, start, velocity, accel, query.part->shapes, query.part->count, o, radius, duration)) {
                found = proxy;
                duration = t;
                hit->surface.part = 0;
                hit->surface.flags = 0;
            }
        }
    }
    if (found != 0) {
        *time = duration;
        hit->kind = found->kind;
        hit->object = found->owner;
        return 1;
    }
    return 0;
}
