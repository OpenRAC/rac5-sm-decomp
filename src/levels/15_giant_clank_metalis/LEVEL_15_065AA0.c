/* RAC5 role
 * Symbol: func_065AA0
 * Name: GetPartBounds
 * Kind: descriptive
 * Subsystem: Collision / Bounds
 * Confidence: high
 * Behavior: Computes the axis-aligned bounds of the collision part an object
 *   uses, after moving it through a matrix. Up to three boxes are built: one
 *   for each of the two shape groups and one for the box of the part. A shape
 *   is a sphere, a capsule or an oriented box, and spheres and capsules grow
 *   with the length of a matrix axis. The boxes are then joined into the two
 *   output corners. It returns 0 when the object has no part or the part is
 *   empty.
 * Evidence: func_0DF270 gives the bounds of an oriented box from its center,
 *   half sizes and three axes, func_0DF0C8 joins two bounds and func_0EAA88 is
 *   VEC_MulMat4Vec3. LEVEL_01_081DC0 is the variant that scales the result by
 *   the length of the object scale, and LEVEL_15_066630 reads the same shape
 *   types 0, 4 and 5.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x065AA0, LEVEL_21.REL + 0x065AA0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x065AA0 */
typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Axis {
    V3 v;
    float w;
} Axis;

typedef struct Matrix {
    Axis x;
    Axis y;
    Axis z;
    Axis t;
} Matrix;

typedef struct Shape {
    int type;
    V3 center;
    float pad10;
    V3 size;
    char pad20[8];
} Shape;

typedef struct Group {
    unsigned char count;
    char pad01[3];
    Shape *items;
} Group;

typedef struct Box {
    char pad00[0x34];
    V3 min;
    V3 max;
} Box;

typedef struct Part {
    char pad00[0xC];
    Group *first;
    Group *second;
    Box *box;
    char pad18[0x1C];
} Part;

typedef struct Parts {
    char pad00[4];
    Part *items;
} Parts;

typedef struct Object {
    char pad00[0x40];
    Parts *parts;
    unsigned char part;
} Object;

extern float sqrtf(float x);
extern void func_0DF0C8(V3 *lo, V3 *hi, const V3 *firstLo, const V3 *firstHi, const V3 *secondLo, const V3 *secondHi);
extern void func_0DF270(V3 *lo, V3 *hi, const V3 *center, const V3 *half, const V3 *x, const V3 *y, const V3 *z);
extern void func_0EAA88(V3 *out, const Matrix *m, const V3 *v);

static inline void Add(V3 *v, const V3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static inline float Length(const V3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Copy(V3 *d, const V3 *s)
{
    float x = s->x;
    float y = s->y;
    float z = s->z;

    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void AddRadius(V3 *out, const V3 *center, float radius)
{
    out->x = center->x + radius;
    out->y = center->y + radius;
    out->z = center->z + radius;
}

static inline void SubtractRadius(V3 *out, const V3 *center, float radius)
{
    out->x = center->x - radius;
    out->y = center->y - radius;
    out->z = center->z - radius;
}

static inline void Grow(V3 *lo, V3 *hi, const V3 *center, float radius)
{
    SubtractRadius(lo, center, radius);
    AddRadius(hi, center, radius);
}

static inline void TransformBox(V3 *lo, V3 *hi, const V3 *center, const V3 *half, const Matrix *m)
{
    func_0DF270(lo, hi, center, half, &m->x.v, &m->y.v, &m->z.v);
    Add(lo, &m->t.v);
    Add(hi, &m->t.v);
}

static inline void TransformSphere(V3 *lo, V3 *hi, const V3 *center, float radius, const Matrix *m)
{
    V3 c;

    radius *= Length(&m->x.v);
    func_0EAA88(&c, m, center);
    Grow(lo, hi, &c, radius);
}

static inline void TransformCapsule(V3 *lo, V3 *hi, const Shape *shape, const Matrix *m)
{
    V3 c;
    float scale = Length(&m->y.v);
    float radius = shape->size.x * scale;
    float height = shape->size.y * scale;

    func_0EAA88(&c, m, &shape->center);
    Grow(lo, hi, &c, radius);
    hi->y += height;
}

static inline void ShapeBounds(V3 *lo, V3 *hi, const Shape *shape, const Matrix *m)
{
    switch (shape->type) {
    case 5:
        TransformBox(lo, hi, &shape->center, &shape->size, m);
        break;
    case 0:
        TransformSphere(lo, hi, &shape->center, shape->size.x, m);
        break;
    case 4:
        TransformCapsule(lo, hi, shape, m);
        break;
    }
}

static inline void GroupBounds(V3 *lo, V3 *hi, const Shape *shapes, int count, const Matrix *m)
{
    const Shape *shape = shapes;
    const Shape *end = shapes + count;

    if (shape == end)
        return;
    ShapeBounds(lo, hi, shape, m);
    for (shape = shapes + 1; shape != end; shape++) {
        V3 nextLo;
        V3 nextHi;

        ShapeBounds(&nextLo, &nextHi, shape, m);
        func_0DF0C8(lo, hi, lo, hi, &nextLo, &nextHi);
    }
}

static inline void BoxBounds(V3 *lo, V3 *hi, const Box *box, const Matrix *m)
{
    const V3 *min = &box->min;
    const V3 *max = &box->max;
    V3 center;
    V3 half;
    float x = min->x + max->x;
    float y = min->y + max->y;
    float z = min->z + max->z;

    x = x * 0.5f;
    y = y * 0.5f;
    z = z * 0.5f;
    center.x = x;
    center.y = y;
    center.z = z;
    half.x = center.x - min->x;
    half.y = center.y - min->y;
    half.z = center.z - min->z;
    TransformBox(lo, hi, &center, &half, m);
}

int func_065AA0(V3 *outLo, V3 *outHi, const Object *object, const Matrix *m)
{
    Part *part;
    Group *first;
    Group *second;
    Box *box;
    V3 lo[4];
    V3 hi[4];
    int count;
    int i;

    if (object->parts == 0)
        return 0;
    part = &object->parts->items[object->part];
    if (part == 0)
        return 0;
    count = 0;
    first = part->first;
    second = part->second;
    box = part->box;
    if (first != 0 && first->count != 0) {
        GroupBounds(lo, hi, first->items, first->count, m);
        count = 1;
    }
    if (second != 0 && second->count != 0) {
        GroupBounds(&lo[count], &hi[count], second->items, second->count, m);
        count++;
    }
    if (box != 0) {
        BoxBounds(&lo[count], &hi[count], box, m);
        count++;
    }
    if (count != 0) {
        Copy(outLo, &lo[0]);
        Copy(outHi, &hi[0]);
        for (i = 1; i != count; i++)
            func_0DF0C8(outLo, outHi, outLo, outHi, &lo[i], &hi[i]);
        return 1;
    }
    return 0;
}
