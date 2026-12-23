/* RAC5 role
 * Symbol: func_01DF40
 * Name: SweepAgainstWorld
 * Kind: descriptive
 * Subsystem: Collision
 * Confidence: high
 * Behavior: Casts a segment with a radius from a point along a direction. It
 *   first shortens the distance against the level's collision grid, then
 *   rebuilds the bounds for the shorter segment, collects every registered
 *   collision proxy that overlaps them from two pools, and tests each one. A
 *   proxy of kind 2 uses the mesh or part of its owner's current model entry,
 *   kinds 3 and 4 use the model's common mesh, and other kinds are skipped.
 *   Returns the shortest distance found.
 * Evidence: func_01D7D0 builds bounds from two points and a radius,
 *   func_097928 collects proxies of one pool into the list at D_002450C8, and
 *   func_01D8A0 tests a segment against a mesh with the owner's matrix. The
 *   meaning of the two integer filters passed to the collection is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x01DF40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x01DF40 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

struct Mesh;

typedef struct {
    unsigned char part_00;
    char pad_01[3];
    Mesh *mesh_04;
} Part;

typedef struct {
    char pad_00[0xC];
    Part *part_0C;
    int w_10;
    Mesh *mesh_14;
    char pad_18[0x34 - 0x18];
} Entry;

typedef struct {
    int w_00;
    Entry *entries_04;
    Mesh *mesh_08;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model_40;
    unsigned char idx_44;
} Obj;

typedef struct {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char pool_03;
    Obj *owner_04;
} Proxy;

typedef struct {
    char pad_00[0x68];
} Pool;

extern Proxy **D_002450C8;
extern Pool D_00244FF8[2];

extern void func_01D7D0(Vec3 *lo, Vec3 *hi, Vec3 *a, Vec3 *b, Vec3 *dir, float radius);
extern unsigned int func_113D58(void);
extern float func_01D620(Vec3 *from, Vec3 *dir, Vec3 *lo, Vec3 *hi, float len, float radius, unsigned int grid);
extern int func_097928(Proxy **list, Pool *pool, Vec3 *lo, Vec3 *hi, int a, int b);
extern float func_01D8A0(Vec3 *from, Vec3 *dir, Mesh *mesh, float len, float radius, Obj *o);
extern float func_01DB68(Vec3 *from, Vec3 *dir, Mesh *mesh, unsigned char part, float len, float radius, Obj *o);

static inline void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline int Collect(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Proxy **list;
    Pool *pool;

    list = D_002450C8;
    pool = D_00244FF8;
    do {
        list += func_097928(list, pool, lo, hi, a, b);
        pool++;
    } while (pool < D_00244FF8 + 2);
    return list - D_002450C8;
}

static inline void GetMesh(Proxy *proxy, Obj **owner, Mesh **mesh, Part **part)
{
    Entry *entry;
    Obj *o;

    switch (proxy->kind_02) {
    case 2:
        o = proxy->owner_04;
        entry = &o->model_40->entries_04[o->idx_44];
        *mesh = entry->mesh_14;
        *part = entry->part_0C;
        *owner = o;
        break;
    case 3:
        *owner = proxy->owner_04;
        *mesh = (*owner)->model_40->mesh_08;
        *part = 0;
        break;
    case 4:
        *owner = proxy->owner_04;
        *mesh = (*owner)->model_40->mesh_08;
        *part = 0;
        break;
    default:
        *mesh = 0;
        *part = 0;
        break;
    }
}

float func_01DF40(Vec3 *from, Vec3 *dir, int a, int b, float len, float radius)
{
    Vec3 to;
    Vec3 lo;
    Vec3 hi;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    Proxy **it;
    Proxy **end;
    Obj *o;
    Mesh *mesh;
    Part *part;
    int count;

    AddScaled(&to, from, dir, len);
    func_01D7D0(&lo, &hi, from, &to, dir, radius);
    len = func_01D620(from, dir, &lo, &hi, len, radius, func_113D58());
    AddScaled(&to, from, dir, len);
    func_01D7D0(&lo, &hi, from, &to, dir, radius);
    count = Collect(&lo, &hi, a, b);
    it = D_002450C8;
    end = it + count;
    for (; it != end; it++) {
        GetMesh(*it, &o, &mesh, &part);
        if (mesh != 0) {
            len = func_01D8A0(from, dir, mesh, len, radius, o);
        } else if (part != 0) {
            len = func_01DB68(from, dir, part->mesh_04, part->part_00, len, radius, o);
        }
    }
    return len;
}
}
