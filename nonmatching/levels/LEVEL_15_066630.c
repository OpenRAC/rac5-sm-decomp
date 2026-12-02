/* Provisional C reconstruction.
 * LEVEL_15.REL 0x066630 2100/2060 bytes, first differing word +0x0, 489 differing words, LEVEL_21.REL 0x066630 2100/2060 bytes, first differing word +0x0, 489 differing words.
 * Profile gnu-ee-trial-divpad, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Recover the address-based max temporaries and sqrt fallback ordering. The divpad route is closer and still moves named sites.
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

static __inline__ float shape_radius(const Shape *shape)
{
    switch (shape->kind) {
    case 0:
        return length3(&shape->center) + shape->size.x;
    case 4:
        return (length3(&shape->center) + shape->size.x) + shape->size.y;
    case 5: {
        float center = length3(&shape->center);
        return center + length3(&shape->size);
    }
    default:
        return 0.0f;
    }
}

static __inline__ float max_radius(float old, float next)
{
    return next < old ? old : next;
}

static __inline__ float list_radius(Shape *item, const Shape *end)
{
    float radius = shape_radius(item++);
    while (item != end) {
        radius = max_radius(radius, shape_radius(item++));
    }
    return radius;
}

float func_066630(const Collision *collision)
{
    const ShapeList *first = collision->first;
    const ShapeList *second = collision->second;
    const Box *box = collision->box;
    float radius = 0.0f;
    if (first && first->count) {
        Shape *start = first->items;
        Shape *end = start + first->count;
        if (start != end) {
            radius = list_radius(start, end);
        }
    }
    if (second && second->count) {
        Shape *start = second->items;
        Shape *end = start + second->count;
        if (start != end) {
            radius = max_radius(radius, list_radius(start, end));
        }
    }
    if (box) {
        Vec3 center, half;
        float distance;
        center.x = (box->min.x + box->max.x) * 0.5f;
        center.y = (box->min.y + box->max.y) * 0.5f;
        center.z = (box->min.z + box->max.z) * 0.5f;
        half.x = center.x - box->min.x;
        half.y = center.y - box->min.y;
        half.z = center.z - box->min.z;
        distance = length3(&center);
        radius = max_radius(radius, distance + length3(&half));
    }
    return radius;
}
