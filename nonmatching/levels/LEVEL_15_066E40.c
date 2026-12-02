/* Provisional C reconstruction.
 * LEVEL_15.REL 0x066E40 2136/2116 bytes, first differing word +0x4, 518 differing words, LEVEL_21.REL 0x066E40 2136/2116 bytes, first differing word +0x4, 518 differing words.
 * Profile gnu-ee-trial-divpad, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Validate the input tag domain from the producer, then compare the separate output and scratch liveness before the named sqrtf sites.
 */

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
    Vec3 min, max;
} Box;

typedef struct {
    char pad00[0xC];
    ShapeList *first, *second;
    Box *box;
} Collision;

extern float sqrtf(float);

static __inline__ float length3(const Vec3 *v)
{
    return sqrtf((v->x * v->x + v->y * v->y) + v->z * v->z);
}

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

extern void func_065880(Sphere *, const Vec3 *, float);

static __inline__ void shape_sphere(Sphere *sphere, const Shape *shape)
{
    switch (shape->kind) {
    case 0:
        sphere->center.x = shape->center.x;
        sphere->center.y = shape->center.y;
        sphere->center.z = shape->center.z;
        sphere->radius = shape->size.x;
        break;
    case 4: {
        float half_height = 0.5f * shape->size.y;
        sphere->center.x = shape->center.x;
        sphere->center.y = shape->center.y + half_height;
        sphere->center.z = shape->center.z;
        sphere->radius = shape->size.x + half_height;
        break;
    }
    case 5:
        sphere->center.x = shape->center.x;
        sphere->center.y = shape->center.y;
        sphere->center.z = shape->center.z;
        sphere->radius = length3(&shape->size);
        break;
    }
}

static __inline__ void list_sphere(Sphere *out, Sphere *next,
                                  const ShapeList *list)
{
    Shape *item = list->items;
    const Shape *end = item + list->count;
    shape_sphere(out, item++);
    while (item != end) {
        shape_sphere(next, item++);
        func_065880(out, &next->center, next->radius);
    }
}

int func_066E40(Sphere *out, const Collision *collision)
{
    const ShapeList *first = collision->first;
    const ShapeList *second = collision->second;
    const Box *box = collision->box;
    Sphere next;
    int have_sphere = 0;
    if (first && first->count) {
        list_sphere(out, &next, first);
        have_sphere = 1;
    }
    if (second && second->count) {
        if (have_sphere) {
            Sphere other, scratch;
            list_sphere(&other, &scratch, second);
            func_065880(out, &other.center, other.radius);
        } else {
            list_sphere(out, &next, second);
            have_sphere = 1;
        }
    }
    if (box) {
        Vec3 half;
        float center_len, radius;
        next.center.x = (box->min.x + box->max.x) * 0.5f;
        next.center.y = (box->min.y + box->max.y) * 0.5f;
        next.center.z = (box->min.z + box->max.z) * 0.5f;
        half.x = next.center.x - box->min.x;
        half.y = next.center.y - box->min.y;
        half.z = next.center.z - box->min.z;
        center_len = length3(&next.center);
        radius = center_len + length3(&half);
        if (have_sphere) {
            func_065880(out, &next.center, radius);
        } else {
            out->center = next.center;
            out->radius = radius;
        }
        have_sphere = 1;
    }
    return have_sphere;
}
