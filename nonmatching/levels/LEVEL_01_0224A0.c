/* USA LEVEL_01.REL:0x0224A0. gnu-ee-trial-divpad links 1420 of 1408 bytes.
 * 304 differing words, first at +0x14. No matching credit.
 * Recover the per-shape vector lifetimes and shared contact-store path.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 value;
    float w;
} Vec4;

typedef struct {
    Vec4 x, y, z, translation;
} Matrix;

typedef struct {
    int type;
    Vec3 center;
    char reserved_10[4];
    Vec3 extent;
    char reserved_20[8];
} Shape;

extern float sqrtf(float);
extern void func_125E78(Vec3 *, const Matrix *, const Vec3 *);

static __inline__ float length_squared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void difference(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void scale_vector(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

typedef struct {
    float values[9];
} Rotation;

typedef struct {
    Vec3 delta;
    float distance_squared;
} Contact;

extern void func_125C08(Vec3 *, const Rotation *, const Vec3 *);
extern int func_11DB30(float *, Vec3 *, Vec3 *, const Vec3 *, const Vec3 *, float, float, float);
extern float func_11D330(Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *,
                         const Vec3 *, const Vec3 *);

static __inline__ void record(Contact *contacts, const Rotation *frame, const Vec3 *delta)
{
    Vec3 local;
    int index;
    float ax, ay, az;
    float dist_sq;

    func_125C08(&local, frame, delta);
    ax = __builtin_fabsf(local.x);
    ay = __builtin_fabsf(local.y);
    az = __builtin_fabsf(local.z);
    if (ay <= ax && az <= ax) {
        index = local.x < 0.0f ? 0 : 1;
    } else if (az <= ay) {
        index = local.y < 0.0f ? 2 : 3;
    } else {
        index = local.z < 0.0f ? 4 : 5;
    }
    dist_sq = length_squared(&local);
    if (dist_sq < contacts[index].distance_squared) {
        contacts[index].delta = local;
        contacts[index].distance_squared = dist_sq;
    }
}

void func_0224A0(Contact *contacts, const Rotation *frame, const Vec3 *point,
                 const Shape *shape, int count, const Matrix *matrix, float radius)
{
    const Shape *end = shape + count;
    float scale_sq = length_squared(&matrix->x.value);

    for (; shape != end; ++shape) {
        Vec3 center;
        if (shape->type == 0) {
            float shape_radius = shape->extent.x * sqrtf(scale_sq);
            float combined = radius + shape_radius;
            Vec3 delta;
            float dist_sq;

            func_125E78(&center, matrix, &shape->center);
            difference(&delta, point, &center);
            dist_sq = length_squared(&delta);
            if (dist_sq < combined * combined) {
                Vec3 correction;
                if (dist_sq < 2.3841858e-7f) {
                    correction.x = 0.0f;
                    correction.y = 0.0f;
                    correction.z = 0.0f;
                } else {
                    float dist = sqrtf(dist_sq);
                    float excess = dist - shape_radius;
                    float factor = -((excess + __builtin_fabsf(excess)) * 0.5f) / dist;
                    scale_vector(&correction, &delta, factor);
                }
                record(contacts, frame, &correction);
            }
        } else if (shape->type == 4) {
            float scale = sqrtf(scale_sq);
            float shape_radius = shape->extent.x * scale;
            float height = shape->extent.y * scale;
            Vec3 closest;
            Vec3 normal;
            float distance;

            func_125E78(&center, matrix, &shape->center);
            if (func_11DB30(&distance, &closest, &normal, point, &center, radius, shape_radius, height)) {
                difference(&closest, &closest, point);
                record(contacts, frame, &closest);
            }
        } else if (shape->type == 5) {
            Vec3 closest;
            func_125E78(&center, matrix, &shape->center);
            if (func_11D330(&closest, &center, &shape->extent, &matrix->x.value,
                            &matrix->y.value, &matrix->z.value, point) < radius * radius) {
                difference(&closest, &closest, point);
                record(contacts, frame, &closest);
            }
        }
    }
}
