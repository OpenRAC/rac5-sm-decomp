/* RAC5 role
 * Symbol: func_0200A8
 * Name: SweepPointExceptObject
 * Kind: descriptive
 * Subsystem: Collision
 * Confidence: high
 * Behavior: Sweeps a point from one position to another. It first tests the
 *   level grid, then gathers the nearby objects of two pools and tests each of
 *   them except one ignored object. Objects with an exact shape list use it,
 *   others use their normal shape list or their mesh. It keeps the nearest
 *   contact in the hit record, writes back the reached fraction and returns
 *   whether anything was hit.
 * Evidence: func_107B28 is the grid sweep, func_01E718 the shape-list sweep
 *   and func_107E40 the mesh sweep; func_08B8C8 fills the list at D_001FCC48
 *   from the two pools at D_001FCB78. The hit kind is 1 for the grid and the
 *   node kind for objects.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0200A8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0200A8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Primitive Primitive;
typedef struct Grid Grid;

typedef struct {
    unsigned char count;
    char pad01[3];
    Primitive *items;
} Shapes;

typedef struct {
    char pad00[0xC];
    Shapes *shapes;
    Shapes *exact;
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
extern Pool D_001FCB78[2];
extern Node **D_001FCC48;
extern Grid *D_001DA19C;

extern int func_107B28(float *fraction, Hit *hit, short *part, const Vec3 *from, const Vec3 *to, Grid *grid, unsigned int mode, float limit);
extern int func_08B8C8(Node **out, Pool *pool, const Vec3 *from, const Vec3 *to, float fraction, int mask, int filter);
extern int func_107E40(float *fraction, Hit *hit, short *part, const Vec3 *from, const Vec3 *to, int mesh, Object *object, int mode, float limit);
extern int func_01E718(float *fraction, Hit *hit, const Vec3 *from, const Vec3 *to, Primitive *items, int count, Object *object, float limit);

int func_0200A8(float *out, Hit *hit, const Vec3 *from, const Vec3 *to, int mask, int filter, Object *ignored, float fraction);
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline Node **Gather(const Vec3 *from, const Vec3 *to, int mask, int filter, float fraction)
{
    Node **out = D_001FCC48;
    Pool *pool = D_001FCB78;
    Pool *stop = pool + 2;

next:
    out += func_08B8C8(out, pool, from, to, fraction, mask, filter);
    pool++;
    if (pool < stop)
        goto next;
    return out;
}

static inline Object *Probe(Node *node, int *mesh, Shapes **shapes)
{
    Object *object;

    switch (node->kind) {
    case 2: {
        Object *o = node->object;
        Model *model = &o->cls->models[o->model];

        *mesh = model->mesh;
        *shapes = model->shapes;
        object = o;
        break;
    }
    case 3:
        object = node->object;
        *mesh = object->cls->mesh;
        *shapes = 0;
        break;
    case 4:
        object = node->object;
        *mesh = object->cls->mesh;
        *shapes = 0;
        break;
    default:
        *mesh = 0;
        *shapes = 0;
        break;
    }
    return object;
}

static inline Shapes *GetExact(Node *node)
{
    if (node->kind == 2) {
        Object *o = node->object;
        Model *model = &o->cls->models[o->model];

        return model->exact;
    }
    return 0;
}

int func_0200A8(float *out, Hit *hit, const Vec3 *from, const Vec3 *to, int mask, int filter, Object *ignored, float fraction)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int found = 0;
    Node **last;
    Node **list;
    Node **p;
    Node **end;
    int count;

    if (func_107B28(&fraction, hit, &hit->part, from, to, D_001DA19C, 0, fraction)) {
        found = 1;
        hit->kind = 1;
    }
    last = Gather(from, to, mask, filter, fraction);
    list = D_001FCC48;
    count = last - list;
    p = list;
    end = p + count;
    for (; p != end; p++) {
        Node *node = *p;
        Object *object;
        Shapes *shapes;
        Shapes *used;
        int mesh;

        if (node->kind == 2 && node->object == ignored)
            continue;
        object = Probe(node, &mesh, &shapes);
        used = GetExact(node);
        if (used == 0)
            used = shapes;
        if (used != 0) {
            if (func_01E718(&fraction, hit, from, to, used->items, used->count, object, fraction)) {
                found = 1;
                hit->kind = node->kind;
                hit->object = node->object;
                hit->part = 0;
                hit->flags = 0;
            }
        } else if (mesh != 0) {
            if (func_107E40(&fraction, hit, &hit->part, from, to, mesh, object, 0, fraction)) {
                found = 1;
                hit->kind = node->kind;
                hit->object = node->object;
            }
        }
    }
    *out = fraction;
    return found;
}
