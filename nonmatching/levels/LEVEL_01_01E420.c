/* USA LEVEL_01.REL:0x01E420. pinned links 1288 of 1288 bytes.
 * 319 differing words, first at +0x0. No matching credit.
 * Trace the sampling-loop scheduling and the closest-point output lifetime.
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

extern float func_11D150(Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *,
                         const Vec3 *, const Vec3 *, const Vec3 *);
extern float func_01BF90(const Vec3 *, const Vec3 *, const Vec3 *, float);
extern float func_01C040(const Vec3 *, const Vec3 *, const Vec3 *, float);

static __inline__ void at_distance(Vec3 *out, const Vec3 *start, const Vec3 *direction, float t)
{
    out->x = start->x + direction->x * t;
    out->y = start->y + direction->y * t;
    out->z = start->z + direction->z * t;
}

extern unsigned char func_11DD10(const Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *,
                                 const Vec3 *, const Vec3 *, float, float);

float func_01E420(const Vec3 *start, const Vec3 *direction, const Shape *shape,
                  int count, const Matrix *matrix, float distance, float radius, float expansion)
{
    float scale = sqrtf(length_squared(&matrix->x.value));
    const Shape *end = shape + count;

    for (; shape != end; ++shape) {
        if (shape->type == 0) {
            Vec3 center;
            Vec3 position;
            float t = radius * 1.5f;
            float r;

            func_125E78(&center, matrix, &shape->center);
            while (!(distance < t)) {
                float current_radius = radius + expansion * t;
                float combined = shape->extent.x * scale + current_radius;
                at_distance(&position, start, direction, t);
                difference(&position, &position, &center);
                if (length_squared(&position) < combined * combined) {
                    distance = t;
                    break;
                }
                t += current_radius * 1.5f;
            }
            at_distance(&position, start, direction, distance);
            r = radius + expansion * distance + shape->extent.x * scale;
            difference(&position, &center, &position);
            if (length_squared(&position) < r * r) {
                distance = func_01BF90(start, direction, &center, r * r);
            }
        } else if (shape->type == 5) {
            Vec3 center;
            Vec3 extent;
            Vec3 x, y, z;
            Vec3 position;
            Vec3 closest;
            float t = radius * 1.5f;
            float inverse_scale = 1.0f / scale;
            float axis_sq;
            float r;

            func_125E78(&center, matrix, &shape->center);
            scale_vector(&x, &matrix->x.value, inverse_scale);
            scale_vector(&y, &matrix->y.value, inverse_scale);
            scale_vector(&z, &matrix->z.value, inverse_scale);
            scale_vector(&extent, &shape->extent, scale);
            axis_sq = length_squared(&z);
            while (!(distance < t)) {
                r = radius + expansion * t;
                at_distance(&position, start, direction, t);
                if (func_11DD10(&position, &center, &extent, &x, &y, &z, r * r, axis_sq)) {
                    distance = t;
                    break;
                }
                t += r * 1.5f;
            }
            at_distance(&position, start, direction, distance);
            r = radius + expansion * distance;
            if (func_11D150(&closest, &center, &extent, &x, &y, &z, &position) < r * r) {
                distance -= func_01C040(&closest, direction, &position, r * r);
            }
        }

        if (distance < 0.00048828125f) {
            return distance;
        }
    }
    return distance;
}
