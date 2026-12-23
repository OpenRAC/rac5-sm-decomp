/* RAC5 role
 * Symbol: func_01B0D8
 * Name: SweepSphereAgainstWorld
 * Kind: descriptive
 * Subsystem: Collision / Sphere tests
 * Confidence: high
 * Behavior: Tests a sphere against the level grid and against every object
 *   whose entry overlaps its box. Each test can shorten the radius and write a
 *   new position, normal and surface; the hit record then gets the kind of the
 *   entry, 1 for the level grid, and its object. For shape lists the surface
 *   is cleared. It returns the final radius, which equals the given one when
 *   nothing was hit.
 * Evidence: func_079960 collects the entries from the two grids at
 *   D_00177878, func_0D8860 tests the grid D_0015B71C, func_0D75C8 is the
 *   accepted sphere test against a collision box and func_01A828 tests a list
 *   of shapes. The callers compare the result with the radius they passed. The
 *   scoped object without data in the source stands for 4 bytes of the retail
 *   frame that no retail instruction touches.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01B0D8, LEVEL_21.REL + 0x01B0D8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01B0D8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct {
    unsigned char count;
    char pad_01[3];
    int *items;
} ShapeList;

typedef struct {
    char pad_00[0xC];
    ShapeList *shapes;
    char pad_10[4];
    void *box;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    void *box;
} Model;

typedef struct {
    Matrix transform;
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
    short part;
    short flags;
} Surface;

typedef struct {
    Vec3 normal;
    Surface surface;
    Object *object;
    int kind;
} Hit;

extern "C" {
extern Grid D_00177878[2];
extern Item **D_00177948;
extern void *D_0015B71C;

extern int func_0D8860(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Surface *surface_out, const Vec3 *center, void *grid, unsigned int excluded, float radius);
extern int func_079960(Item **out, Grid *grid, Vec3 *low, Vec3 *high, int mask, int value);
extern unsigned char func_0D75C8(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Surface *surface_out, const Vec3 *center, void *box, Object *object, unsigned int excluded, float radius);
extern int func_01A828(float radius, float *radius_out, Vec3 *position_out, Vec3 *normal_out, const Vec3 *center, int *items, int count, Object *object);

}

/* An object without data: its constructor and destructor have no code. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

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

static inline Object *Describe(Item *item, void **box, ShapeList **shapes)
{
    Object *object;
    Object *owner;
    Part *part;

    switch (item->kind) {
    case 2:
        owner = item->object;
        part = &owner->model->parts[owner->part];
        *box = part->box;
        *shapes = part->shapes;
        object = owner;
        break;
    case 3:
        object = item->object;
        *box = object->model->box;
        *shapes = 0;
        break;
    case 4:
        object = item->object;
        *box = object->model->box;
        *shapes = 0;
        break;
    default:
        *box = 0;
        *shapes = 0;
        break;
    }
    return object;
}

extern "C" float func_01B0D8(Vec3 *position, Hit *hit, const Vec3 *center, int mask, int value, unsigned int excluded, float radius)
{
    Vec3 low;
    Vec3 high;
    Item **it;
    Item **end;
    int count;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */

    if (func_0D8860(&radius, position, &hit->normal, &hit->surface, center, D_0015B71C, excluded, radius))
        hit->kind = 1;
    SubScalar(&low, center, radius);
    AddScalar(&high, center, radius);
    count = Collect(&low, &high, mask, value);
    it = D_00177948;
    end = it + count;
    for (; it != end; it++) {
        Item *item = *it;
        void *box;
        ShapeList *shapes;
        Object *object = Describe(item, &box, &shapes);

        if (box != 0) {
            if (func_0D75C8(&radius, position, &hit->normal, &hit->surface, center, box, object, excluded, radius)) {
                hit->kind = item->kind;
                hit->object = item->object;
            }
        } else if (shapes != 0) {
            if (func_01A828(radius, &radius, position, &hit->normal, center, shapes->items, shapes->count, object)) {
                hit->kind = item->kind;
                hit->object = item->object;
                hit->surface.part = 0;
                hit->surface.flags = 0;
            }
        }
    }
    return radius;
}
