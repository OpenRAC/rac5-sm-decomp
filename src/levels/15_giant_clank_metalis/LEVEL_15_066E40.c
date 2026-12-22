/* RAC5 role
 * Symbol: func_066E40
 * Name: ComputeBoundingSphere
 * Kind: descriptive
 * Subsystem: Collision / Bounds
 * Confidence: high
 * Behavior: Computes a bounding sphere for a collision object. Each entry of
 *   the first and the second shape list gives a sphere by its kind, and the
 *   spheres are merged into the output. The box, if present, adds a sphere
 *   around its middle with a radius made of the length of the middle point and
 *   half the diagonal. Returns 1 when at least one part contributed and 0
 *   otherwise.
 * Evidence: func_065880 grows a sphere so that it contains a second one;
 *   kinds 0, 4 and 5 use the shape radius, the radius plus half the height,
 *   and the length of the size vector; the caller LEVEL_15:11D478 replaces the
 *   sphere with a default when the result is 0.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x066E40, LEVEL_21.REL + 0x066E40; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x066E40 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int kind;
    Vec3 center;
    float pad10;
    Vec3 size;
    float pad20[2];
} Shape;

typedef struct {
    unsigned char count;
    Shape *items;
} ShapeList;

typedef struct {
    char pad00[0x34];
    Vec3 min;
    Vec3 max;
} Box;

typedef struct {
    char pad00[0xC];
    const ShapeList *first;
    const ShapeList *second;
    const Box *box;
} Collision;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

extern float sqrtf(float x);
extern void func_065880(Sphere *sphere, const Vec3 *center, float radius);

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Middle(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Set(out, (a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void BoundShape(Sphere *out, const Shape *shape)
{
    switch (shape->kind) {
    case 5:
        Copy(&out->center, &shape->center);
        out->radius = Length(&shape->size);
        break;
    case 0:
        Copy(&out->center, &shape->center);
        out->radius = shape->size.x;
        break;
    case 4: {
        float half = shape->size.y * 0.5f;

        out->center.x = shape->center.x;
        out->center.y = shape->center.y + half;
        out->center.z = shape->center.z;
        out->radius = shape->size.x + half;
        break;
    }
    }
}

static __inline__ int Count(const ShapeList *list)
{
    return list->count;
}

static __inline__ const Shape *End(const ShapeList *list)
{
    return list->items + list->count;
}

static __inline__ int HasShapes(const ShapeList *list)
{
    return list->count != 0;
}

static __inline__ int IsEmpty(const ShapeList *list)
{
    return list->count == 0;
}

static __inline__ void BoundList(Sphere *out, const Shape *shapes, unsigned int count)
{
    const Shape *shape = shapes;
    const Shape *end = shapes + count;

    BoundShape(out, shape);
    for (shape++; shape != end; shape++) {
        Sphere next;

        BoundShape(&next, shape);
        func_065880(out, &next.center, next.radius);
    }
}

int func_066E40(Sphere *out, const Collision *collision)
{
    const ShapeList *first = collision->first;
    const ShapeList *second = collision->second;
    const Box *box = collision->box;
    int found = 0;

    if (first != 0 && first->count != 0) {
        BoundList(out, first->items, first->count);
        found = 1;
    }
    if (second != 0 && second->count != 0) {
        if (found) {
            {
                Sphere other;

                BoundList(&other, second->items, second->count);
                func_065880(out, &other.center, other.radius);
            }
        } else {
            BoundList(out, second->items, second->count);
            found = 1;
        }
    }
    if (box != 0) {
        Vec3 center;
        Vec3 half;
        float radius;

        Middle(&center, &box->min, &box->max);
        Subtract(&half, &center, &box->min);
        radius = Length(&center) + Length(&half);
        if (found) {
            func_065880(out, &center, radius);
        } else {
            out->center = center;
            out->radius = radius;
            found = 1;
        }
    }
    return found;
}
