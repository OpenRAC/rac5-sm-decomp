/* RAC5 role
 * Symbol: func_01CEA8
 * Name: PushSphereOutOfWorld
 * Kind: descriptive
 * Subsystem: Collision / Queries
 * Confidence: high
 * Behavior: Records in the push table of the caller how a sphere has to move
 *   to leave everything around it. It tests the sphere against the level grid,
 *   collects the objects whose entries touch the box around the sphere from
 *   both object grids, and tests each object with its collision mesh or, when
 *   it has none, with its list of shapes.
 * Evidence: func_0DB8D8, func_0DB530 and func_01C928 are the accepted tests
 *   against the level grid, a mesh and a shape list; each keeps the shortest
 *   push per main direction in the table. The accepted caller at 0x022C50
 *   passes six empty entries. The meaning of the mask, the value and the skip
 *   flags is not established. The scoped object without data in the source
 *   stands for 4 bytes of the retail frame that no retail instruction touches.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01CEA8, LEVEL_21.REL + 0x01CEA8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01CEA8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[3][3];
} Matrix3;

typedef struct {
    Vec3 offset;
    float distance;
} Push;

typedef struct Mesh Mesh;
typedef struct Shape Shape;

typedef struct {
    unsigned char count;
    char pad_01[3];
    Shape *items;
} ShapeList;

typedef struct {
    char pad_00[0xC];
    ShapeList *shapes;
    char pad_10[4];
    Mesh *mesh;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    Mesh *mesh;
} Model;

typedef struct {
    float matrix[16];
    Model *model;
    unsigned char part;
} Object;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Object *object;
} Item;

typedef struct {
    char pad_00[0x68];
} Pool;

/* An object without data: its constructor and destructor have no code. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" {
extern Mesh *D_0015B71C;
extern Pool D_00177878[2];
extern Item **D_00177948;

extern void func_0DB8D8(Push *pushes, const Matrix3 *rotation, float radius, const Vec3 *center, Mesh *mesh, unsigned int skip_flags);
extern int func_079960(Item **out, Pool *pool, Vec3 *low, Vec3 *high, int mask, int value);
extern void func_0DB530(Push *pushes, const Matrix3 *rotation, const Vec3 *center, float radius, Mesh *mesh, const float *matrix, unsigned int skip_flags);
extern void func_01C928(Push *pushes, const Matrix3 *rotation, const Vec3 *center, float radius, const Shape *shapes, int count, const float *matrix);
}

static inline void AddScalar(Vec3 *d, const Vec3 *a, float s)
{
    d->x = a->x + s;
    d->y = a->y + s;
    d->z = a->z + s;
}

static inline void SubScalar(Vec3 *d, const Vec3 *a, float s)
{
    d->x = a->x - s;
    d->y = a->y - s;
    d->z = a->z - s;
}

static inline int Collect(Vec3 *low, Vec3 *high, int mask, int value)
{
    Item **out = D_00177948;
    unsigned int i;

    for (i = 0; i < 2; i++)
        out += func_079960(out, &D_00177878[i], low, high, mask, value);
    return out - D_00177948;
}

static inline void Describe(Item *item, Object **object, Mesh **mesh, ShapeList **shapes)
{
    Object *owner;
    Part *part;

    switch (item->kind) {
    case 2:
        owner = item->object;
        part = &owner->model->parts[owner->part];
        *object = owner;
        *mesh = part->mesh;
        *shapes = part->shapes;
        break;
    case 3:
        *object = item->object;
        *mesh = (*object)->model->mesh;
        *shapes = 0;
        break;
    case 4:
        *object = item->object;
        *mesh = (*object)->model->mesh;
        *shapes = 0;
        break;
    default:
        *mesh = 0;
        *shapes = 0;
        break;
    }
}

extern "C" void func_01CEA8(Push *pushes, const Matrix3 *rotation, const Vec3 *center, int mask, int value, unsigned int skip_flags, float radius)
{
    Vec3 low;
    Vec3 high;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    Item **it;
    Item **end;
    int count;

    func_0DB8D8(pushes, rotation, radius, center, D_0015B71C, skip_flags);
    SubScalar(&low, center, radius);
    AddScalar(&high, center, radius);
    count = Collect(&low, &high, mask, value);
    it = D_00177948;
    end = it + count;
    for (; it != end; it++) {
        Object *object;
        Mesh *mesh;
        ShapeList *shapes;

        Describe(*it, &object, &mesh, &shapes);
        if (mesh != 0)
            func_0DB530(pushes, rotation, center, radius, mesh, object->matrix, skip_flags);
        else if (shapes != 0)
            func_01C928(pushes, rotation, center, radius, shapes->items, shapes->count, object->matrix);
    }
}
