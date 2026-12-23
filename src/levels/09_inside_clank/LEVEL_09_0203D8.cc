/* RAC5 role
 * Symbol: func_0203D8
 * Name: SweepAgainstObjectsWithTarget
 * Kind: descriptive
 * Subsystem: Collision / Sweeps
 * Confidence: high
 * Behavior: Sweeps a point from one position to another against every object
 *   that two collision pools report for the given masks. Objects with exact
 *   shapes are tested with func_01F338, the others with their mesh through
 *   func_10FCC8, and each contact shortens the remaining fraction. Fills the
 *   hit record with kind, object and part, stores the object with exact shapes
 *   or null in the target output, writes the final fraction and returns
 *   whether anything was hit.
 * Evidence: func_092600 fills the shared node list D_00216F48 from the two
 *   pools at D_00216E78, as in the queries of this module; func_01F338 is the
 *   test of a shape list. The meaning of the node kinds 2, 3 and 4 is known
 *   only from the fields read for each.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0203D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0203D8 */
typedef struct {
    float x;
    float y;
    float z;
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
extern Pool D_00216E78[2];
extern Node **D_00216F48;

extern int func_092600(Node **out, Pool *pool, const Vec3 *from, const Vec3 *to, int mask, int filter, float fraction);
extern int func_10FCC8(float *fraction, Hit *hit, short *part, const Vec3 *from, const Vec3 *to, int mesh, Object *object, int mode, float limit);
extern int func_01F338(float *fraction, Hit *hit, const Vec3 *from, const Vec3 *to, Primitive *items, int count, Object *object, float limit);

int func_0203D8(float *out, Hit *hit, Object **target, const Vec3 *from, const Vec3 *to, int mask, int filter, float fraction);
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline Node **Gather(const Vec3 *from, const Vec3 *to, int mask, int filter, float fraction)
{
    Node **out = D_00216F48;
    Pool *pool = D_00216E78;

    do {
        out += func_092600(out, pool, from, to, mask, filter, fraction);
        pool++;
    } while (pool < D_00216E78 + 2);
    return out;
}

static inline bool GetShapes(Node *node, Object **object, Shapes **shapes, int *mesh, Object **target)
{
    switch (node->kind) {
    case 2: {
        Object *o = node->object;
        Model *model = &o->cls->models[o->model];

        *object = o;
        if (model->exact != 0) {
            *shapes = model->exact;
            *mesh = 0;
        } else {
            *mesh = model->mesh;
            *shapes = model->shapes;
        }
        *target = o;
        return true;
    }
    case 3: {
        Object *o = node->object;

        *object = o;
        *shapes = 0;
        *mesh = o->cls->mesh;
        *target = 0;
        return true;
    }
    case 4: {
        Object *o = node->object;

        *object = o;
        *shapes = 0;
        *mesh = o->cls->mesh;
        *target = 0;
        return true;
    }
    }
    return false;
}

int func_0203D8(float *out, Hit *hit, Object **target, const Vec3 *from, const Vec3 *to, int mask, int filter, float fraction)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int found = 0;
    Node **last;
    Node **list;
    Node **p;
    Node **end;
    int count;

    *target = 0;
    last = Gather(from, to, mask, filter, fraction);
    list = D_00216F48;
    count = last - list;
    p = list;
    end = p + count;
    for (; p != end; p++) {
        Node *node = *p;
        Object *object;
        Shapes *shapes;
        int mesh;
        Object *candidate;

        if (GetShapes(node, &object, &shapes, &mesh, &candidate)) {
            if (mesh != 0) {
                if (func_10FCC8(&fraction, hit, &hit->part, from, to, mesh, object, 0, fraction)) {
                    found = 1;
                    *target = candidate;
                    hit->kind = node->kind;
                    hit->object = node->object;
                }
            } else if (shapes != 0) {
                if (func_01F338(&fraction, hit, from, to, shapes->items, shapes->count, object, fraction)) {
                    found = 1;
                    *target = candidate;
                    hit->kind = node->kind;
                    hit->object = node->object;
                    hit->part = 0;
                    hit->flags = 0;
                }
            }
        }
    }
    *out = fraction;
    return found;
}
