/* USA LEVEL_15.REL and LEVEL_21.REL:0x0D7930. Finds a sphere contact against a transformed set of triangles. */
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

extern int func_0D6578(Vec3 *, Triangle *, int, float *, float);

unsigned char func_0D7930(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Surface *surface_out,
                Vec3 *center, Box *box, Transform *m, unsigned int excluded, float radius)
{
    Vec3 d, local, hit, separation;
    Triangle *triangle, *end, *selected;
    int geometry;
    float scale_factor, inverse, inverse_squared;

    scale_factor = sqrtf(dot(&m->axis[0], &m->axis[0]));
    subtract(&d, center, &m->origin);
    inverse = 1.0f / scale_factor;
    inverse_squared = inverse * inverse;
    radius *= inverse;
    local.x = dot(&d, &m->axis[0]) * inverse_squared;
    local.y = dot(&d, &m->axis[1]) * inverse_squared;
    local.z = dot(&d, &m->axis[2]) * inverse_squared;

    if (local.x + radius < box->low.x || local.y + radius < box->low.y ||
        local.z + radius < box->low.z || box->high.x < local.x - radius ||
        box->high.y < local.y - radius || box->high.z < local.z - radius)
        return 0;

    triangle = box->triangles;
    end = triangle + box->count;
    geometry = box->field_08;
    selected = 0;
    for (; triangle != end; triangle++) {
        if ((triangle->surface.flags & excluded) == 0 &&
            func_0D6578(&hit, triangle, geometry, &local.x, radius) != 0) {
            subtract(&separation, &hit, &local);
            selected = triangle;
            radius = sqrtf(dot(&separation, &separation));
        }
    }
    if (selected != 0) {
        func_0EABF0(&position_out->x, &m->axis[0].x, &hit.x);
        *radius_out = radius * scale_factor;
        func_0EA938(normal_out, &m->axis[0].x, &selected->face.normal);
        scale(normal_out, inverse);
        *surface_out = selected->surface;
        return 1;
    }
    return 0;
}
