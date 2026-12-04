/* USA LEVEL_15 / LEVEL_21:0DA500, measured with pinned.
 * Linked 1240/1208 bytes; 307 differing words at fixed offsets, first word at +0x0.
 * Reopen after recovering the liveness of the output cache and triangle basis; reassess the related family before qualification.
 */

/* USA LEVEL_15.REL and LEVEL_21.REL:0x0DA500. Intersects a segment with triangles in a scaled frame. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 origin;
} Transform;

typedef struct __attribute__((packed)) {
    unsigned short flags;
    unsigned short field_02;
} Surface;

typedef struct {
    unsigned char unknown_00[8];
    Vec3 normal;
    float constant;
} PlanePrefix;

typedef struct {
    Vec3 normal;
    float constant;
} Plane;

typedef struct {
    PlanePrefix face;
    Plane edge[3];
    Surface surface;
} Triangle;

typedef struct {
    unsigned char unknown_00[4];
    unsigned int count;
    int field_08;
    Triangle *triangles;
    unsigned char unknown_10[0x24];
    Vec3 low, high;
} Box;

extern float sqrtf(float);
extern void func_0EABF0(float *, float *, float *);
extern void func_0EA938(Vec3 *, float *, Vec3 *);

static __inline__ float dot(Vec3 *v, Vec3 *axis)
{
    return v->x * axis->x + v->y * axis->y + v->z * axis->z;
}

static __inline__ void subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void scale(Vec3 *v, float factor)
{
    v->x *= factor;
    v->y *= factor;
    v->z *= factor;
}

extern float fabsf(float);
extern int func_0DFDE0(float *, Vec3 *, Vec3 *, Vec3 *, Vec3 *,
                       Vec3 *, Vec3 *, Vec3 *, float, float);

int func_0DA500(float *distance_out, Vec3 *normal_out, Surface *surface_out,
                Vec3 *start, Vec3 *direction, Box *box, Transform *m,
                unsigned int excluded, float distance)
{
    Vec3 center, world_center, extents, d, local, ray, hit;
    Triangle *triangle, *end, *selected;
    float squared_scale, scale_factor, inverse, inverse_squared;
    float box_entry, half_distance, denom, t;

    center.x = (box->low.x + box->high.x) * 0.5f;
    center.y = (box->low.y + box->high.y) * 0.5f;
    center.z = (box->low.z + box->high.z) * 0.5f;
    squared_scale = dot(&m->axis[0], &m->axis[0]);
    func_0EABF0(&world_center.x, &m->axis[0].x, &center.x);
    subtract(&extents, &center, &box->low);
    if ((unsigned char)func_0DFDE0(&box_entry, start, direction, &world_center, &extents,
                                   &m->axis[0], &m->axis[1], &m->axis[2],
                                   distance, squared_scale) == 0)
        return 0;

    scale_factor = sqrtf(squared_scale);
    subtract(&d, start, &m->origin);
    inverse = 1.0f / scale_factor;
    inverse_squared = inverse * inverse;
    distance *= inverse;
    ray.x = dot(direction, &m->axis[0]) * inverse;
    ray.y = dot(direction, &m->axis[1]) * inverse;
    ray.z = dot(direction, &m->axis[2]) * inverse;
    local.x = dot(&d, &m->axis[0]) * inverse_squared;
    local.y = dot(&d, &m->axis[1]) * inverse_squared;
    local.z = dot(&d, &m->axis[2]) * inverse_squared;

    half_distance = distance * 0.5f;
    triangle = box->triangles;
    end = triangle + box->count;
    selected = 0;
    for (; triangle != end; triangle++) {
        if (triangle->surface.flags & excluded)
            continue;
        denom = dot(&ray, &triangle->face.normal);
        if (fabsf(denom) < 0.00048828125f)
            continue;
        t = -(dot(&local, &triangle->face.normal) + triangle->face.constant) / denom;
        if (half_distance < fabsf(t - half_distance))
            continue;
        hit.x = local.x + t * ray.x;
        hit.y = local.y + t * ray.y;
        hit.z = local.z + t * ray.z;
        if (0.0f < dot(&hit, &triangle->edge[0].normal) + triangle->edge[0].constant ||
            0.0f < dot(&hit, &triangle->edge[1].normal) + triangle->edge[1].constant ||
            0.0f < dot(&hit, &triangle->edge[2].normal) + triangle->edge[2].constant)
            continue;

        distance = t;
        half_distance = distance * 0.5f;
        selected = triangle;
    }
    if (selected == 0)
        return 0;

    *distance_out = distance * scale_factor;
    func_0EA938(normal_out, &m->axis[0].x, &selected->face.normal);
    scale(normal_out, inverse);
    *surface_out = selected->surface;
    return 1;
}
