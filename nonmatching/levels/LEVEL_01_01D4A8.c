/* USA LEVEL_01.REL:0x01D4A8. gnu-ee-trial-divpad links 992 of 980 bytes.
 * 229 differing words, first at +0x0. No matching credit.
 * Compare the two shape branches and recover the stack lifetimes of the normalized axes.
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

extern int func_11A7E8(float *, const Vec3 *, const Vec3 *, const Vec3 *, float, float);
extern unsigned char func_11BFC8(float *, const Vec3 *, const Vec3 *, const Vec3 *,
                                 const Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *, float);

float func_01D4A8(const Vec3 *start, const Vec3 *direction, const Shape *shape,
                  int count, const Matrix *matrix, float distance, float radius)
{
    float scale = sqrtf(length_squared(&matrix->x.value));
    const Shape *end = shape + count;

    for (; shape != end; ++shape) {
        if (shape->type == 0) {
            Vec3 center;
            Vec3 position;
            float r = shape->extent.x * scale;
            float candidate = distance;

            func_125E78(&center, matrix, &shape->center);
            if (func_11A7E8(&candidate, start, direction, &center, distance, r * r)) {
                candidate -= radius;
            }
            at_distance(&position, start, direction, candidate);
            r += radius;
            difference(&position, &center, &position);
            if (length_squared(&position) < r * r) {
                candidate = func_01BF90(start, direction, &center, r * r);
            }
            distance = candidate;
        } else if (shape->type == 5) {
            Vec3 center;
            Vec3 extent;
            Vec3 x, y, z;
            Vec3 position;
            Vec3 closest;
            float inverse_scale = 1.0f / scale;
            float candidate = distance;
            float radius_sq = radius * radius;

            func_125E78(&center, matrix, &shape->center);
            scale_vector(&x, &matrix->x.value, inverse_scale);
            scale_vector(&y, &matrix->y.value, inverse_scale);
            scale_vector(&z, &matrix->z.value, inverse_scale);
            scale_vector(&extent, &shape->extent, scale);
            if (func_11BFC8(&candidate, start, direction, &center, &extent, &x, &y, &z, distance)) {
                candidate -= radius;
            }
            at_distance(&position, start, direction, candidate);
            if (func_11D150(&closest, &center, &extent, &x, &y, &z, &position) < radius_sq) {
                candidate -= func_01C040(&closest, direction, &position, radius_sq);
            }
            distance = candidate;
        }
    }
    return distance;
}
