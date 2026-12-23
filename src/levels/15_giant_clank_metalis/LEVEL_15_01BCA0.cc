/* RAC5 role
 * Symbol: func_01BCA0
 * Name: RaycastRegisteredObjects
 * Kind: descriptive
 * Subsystem: Collision / Ray queries
 * Confidence: high
 * Behavior: Casts a ray of limited length through every registered object.
 *   It gathers the proxies near the ray from two pools and tests each one:
 *   kind 2 with the mesh or the shape list of its current model entry, kinds 3
 *   and 4 with the mesh of the class, other kinds not at all. Every hit
 *   shortens the ray and records the kind, the object and the surface in the
 *   contact. Writes back the remaining length and returns whether anything was
 *   hit.
 * Evidence: func_079D68 fills the list at D_00177948 from the two pools at
 *   D_00177878, func_0DA048 is the accepted ray test against a mesh and
 *   func_01B708 the accepted sweep against a shape list. The accepted callers
 *   test the level grid first and then this function with the same contact
 *   record. The names of the kinds are not known. The unused scoped object
 *   only keeps the 4 bytes that the frame reserves.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01BCA0, LEVEL_21.REL + 0x01BCA0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01BCA0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Primitive Primitive;

typedef struct {
    unsigned char count;
    char pad01[3];
    Primitive *items;
} Shapes;

typedef struct {
    char pad00[0xC];
    Shapes *shapes;
    char pad10[4];
    int mesh;
    char pad18[0x34 - 0x18];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
    int mesh;
} ClassInfo;

typedef struct {
    float matrix[16];
    ClassInfo *cls;
    unsigned char model;
} Object;

typedef struct {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Object *object;
} Node;

typedef struct {
    Vec3 normal;
    short part;
    short flags;
    Object *object;
    int kind;
} Hit;

typedef struct {
    char pad00[0x68];
} Pool;

extern "C" {
extern Pool D_00177878[2];
extern Node **D_00177948;

extern int func_079D68(Node **out, Pool *pool, const Vec3 *origin, const Vec3 *direction, int filter_mask, int filter_value, float distance);
extern int func_0DA048(float *distance, Hit *hit, short *part, const Vec3 *origin, const Vec3 *direction, int mesh, Object *object, int reject_flags, float limit);
extern int func_01B708(float *distance, Hit *hit, const Vec3 *origin, const Vec3 *direction, Primitive *items, int count, Object *object, float limit);

int func_01BCA0(float *out, Hit *hit, const Vec3 *origin, const Vec3 *direction, int filter_mask, int filter_value, int reject_flags, float distance);
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static __inline__ Node **Gather(const Vec3 *origin, const Vec3 *direction, int filter_mask, int filter_value, float distance)
{
    Node **out = D_00177948;
    Pool *pool = D_00177878;

    do {
        out += func_079D68(out, pool, origin, direction, filter_mask, filter_value, distance);
        pool++;
    } while (pool < D_00177878 + 2);
    return out;
}

static __inline__ Object *GetShapes(Node *node, int *mesh, Shapes **shapes)
{
    Object *object;

    switch (node->kind) {
    case 2: {
        Object *o = node->object;
        Model *model = &o->cls->models[o->model];

        object = o;
        *mesh = model->mesh;
        *shapes = model->shapes;
        break;
    }
    case 3: {
        Object *o = node->object;

        object = o;
        *mesh = o->cls->mesh;
        *shapes = 0;
        break;
    }
    case 4: {
        Object *o = node->object;

        object = o;
        *mesh = o->cls->mesh;
        *shapes = 0;
        break;
    }
    default:
        *mesh = 0;
        *shapes = 0;
        break;
    }
    return object;
}

int func_01BCA0(float *out, Hit *hit, const Vec3 *origin, const Vec3 *direction, int filter_mask, int filter_value, int reject_flags, float distance)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int found = 0;
    Node **last;
    Node **list;
    Node **p;
    Node **end;
    int count;

    last = Gather(origin, direction, filter_mask, filter_value, distance);
    list = D_00177948;
    count = last - list;
    p = list;
    end = p + count;
    for (; p != end; p++) {
        Node *node = *p;
        int mesh;
        Shapes *shapes;
        Object *object = GetShapes(node, &mesh, &shapes);

        if (mesh != 0) {
            if (func_0DA048(&distance, hit, &hit->part, origin, direction, mesh, object, reject_flags, distance)) {
                found = 1;
                hit->kind = node->kind;
                hit->object = node->object;
            }
        } else if (shapes != 0) {
            if (func_01B708(&distance, hit, origin, direction, shapes->items, shapes->count, object, distance)) {
                found = 1;
                hit->kind = node->kind;
                hit->object = node->object;
                hit->part = 0;
                hit->flags = 0;
            }
        }
    }
    *out = distance;
    return found;
}
