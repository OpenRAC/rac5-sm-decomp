/* RAC5 role
 * Symbol: func_01E2F0
 * Name: FindGroundBelow
 * Kind: descriptive
 * Subsystem: Collision / Ground probe
 * Confidence: high
 * Behavior: Looks for the nearest surface below a point within a given
 *   depth. It tests the mesh of the level first, gathers the registered
 *   objects whose box touches the vertical segment from both pools, and tests
 *   the mesh or the simple shapes of each one with a limit on the slope. Every
 *   closer hit shortens the depth and fills the hit record with normal,
 *   surface, object and kind. It writes the depth when something was hit and
 *   returns whether that happened.
 * Evidence: func_0F46D8 and func_0F4FE0 test a mesh, func_01D7A0 a list of
 *   shapes, and func_0870C8 collects the entries of the pools at D_001CF6F8
 *   into the list at D_001CF7C8. The caller at 0x014228 passes a height as
 *   depth and 0.8 as the slope limit. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x01E2F0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x01E2F0 */
extern "C" {
typedef struct {
    float x, y, z;
} Vec3;

struct Mesh;

typedef struct {
    unsigned char count;
    char pad01[3];
    void *items;
} Shapes;

typedef struct {
    char pad00[0xC];
    Shapes *shapes;
    int f10;
    Mesh *mesh;
    char pad18[0x1C];
} Part;

typedef struct {
    int f00;
    Part *parts;
    Mesh *mesh;
} Model;

typedef struct {
    char pad00[0x40];
    Model *model;
    unsigned char part;
} Obj;

typedef struct {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Obj *obj;
} Node;

typedef struct {
    char pad00[0x68];
} Cell;

typedef struct {
    short material;
    short face;
} Surface;

typedef struct {
    Vec3 normal;
    Surface surface;
    Obj *obj;
    int kind;
} Hit;

extern Mesh *D_001A7EAC;
extern Cell D_001CF6F8[2];
extern Node **D_001CF7C8;

extern int func_0F46D8(float *depth, Vec3 *normal, Surface *surface, const Vec3 *pos, Mesh *mesh, float steepest);
extern int func_0870C8(Node **list, Cell *cell, Vec3 *lo, const Vec3 *hi, int mask, int value);
extern int func_0F4FE0(float *depth, Vec3 *normal, Surface *surface, const Vec3 *pos, Mesh *mesh, float steepest, Obj *obj);
extern int func_01D7A0(float *depth, Vec3 *normal, const Vec3 *pos, void *items, int count, Obj *obj);

static inline void Lower(Vec3 *d, const Vec3 *s, float height)
{
    d->x = s->x;
    d->y = s->y - height;
    d->z = s->z;
}

static inline Node **Gather(Vec3 *lo, const Vec3 *hi, int a, int b)
{
    Node **list = D_001CF7C8;
    Cell *cell = D_001CF6F8;

    do {
        list += func_0870C8(list, cell, lo, hi, a, b);
        cell++;
    } while (cell < D_001CF6F8 + 2);
    return list;
}

static inline Obj *GetShape(Node *node, Mesh **mesh, Shapes **shapes)
{
    Obj *obj;
    Obj *owner;
    Part *part;

    switch (node->kind) {
    case 2:
        owner = node->obj;
        part = &owner->model->parts[owner->part];
        *mesh = part->mesh;
        *shapes = part->shapes;
        obj = owner;
        break;
    case 3:
        obj = node->obj;
        *mesh = obj->model->mesh;
        *shapes = 0;
        break;
    case 4:
        obj = node->obj;
        *mesh = obj->model->mesh;
        *shapes = 0;
        break;
    default:
        *mesh = 0;
        *shapes = 0;
        break;
    }
    return obj;
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

int func_01E2F0(float *out, Hit *hit, const Vec3 *pos, int mask, int value, float depth, float steepest)
{
    Vec3 lo;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    Mesh *mesh;
    Shapes *shapes;
    Node **list;
    Node **it;
    Node **end;
    Obj *obj;
    int count;
    int found = 0;

    if (func_0F46D8(&depth, &hit->normal, &hit->surface, pos, D_001A7EAC, steepest)) {
        found = 1;
        hit->kind = 1;
    }
    Lower(&lo, pos, depth);
    list = Gather(&lo, pos, mask, value);
    count = list - D_001CF7C8;
    it = D_001CF7C8;
    end = it + count;
    for (; it != end; it++) {
        Node *node = *it;

        obj = GetShape(node, &mesh, &shapes);
        if (mesh != 0) {
            if (func_0F4FE0(&depth, &hit->normal, &hit->surface, pos, mesh, steepest, obj)) {
                found = 1;
                hit->kind = node->kind;
                hit->obj = node->obj;
            }
        } else if (shapes != 0) {
            if (func_01D7A0(&depth, &hit->normal, pos, shapes->items, shapes->count, obj)) {
                found = 1;
                hit->kind = node->kind;
                hit->obj = node->obj;
                hit->surface.material = 0;
                hit->surface.face = 0;
            }
        }
    }
    if (found)
        *out = depth;
    return found;
}
}
