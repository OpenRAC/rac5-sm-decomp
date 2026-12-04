/* USA LEVEL_01.REL:0x021608. gnu-ee-trial-divpad links 1188 of 1284 bytes.
 * 316 differing words, first at +0x0. No matching credit.
 * Confirm the independent up-vector binding and compare the accepted-hit copy schedule.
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

extern Vec3 D_00217E88;
extern int func_11F2A0(float *, const Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *,
                      float, float);
extern int func_11F620(float *, float *, const Vec3 *, const Vec3 *, const Vec3 *,
                      const Vec3 *, const Vec3 *, float, float, float);
extern int func_120818(float *, Vec3 *, Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *,
                      const Vec3 *, const Vec3 *, const Matrix *, float, float);

static __inline__ void trajectory(Vec3 *out, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel, float t)
{
    float half_t_squared = t * 0.5f * t;
    out->x = start->x + velocity->x * t + accel->x * half_t_squared;
    out->y = start->y + velocity->y * t + accel->y * half_t_squared;
    out->z = start->z + velocity->z * t + accel->z * half_t_squared;
}

static __inline__ void offset_point(Vec3 *out, const Vec3 *center,
                                   const Vec3 *normal, float radius)
{
    out->x = center->x + normal->x * radius;
    out->y = center->y + normal->y * radius;
    out->z = center->z + normal->z * radius;
}

int func_021608(float *time_out, Vec3 *point_out, Vec3 *normal_out,
                const Vec3 *start, const Vec3 *velocity, const Vec3 *accel,
                const Shape *shape, int count, const Matrix *matrix,
                float radius, float duration)
{
    const Shape *end = shape + count;
    float scale_sq = length_squared(&matrix->x.value);
    Vec3 best_point;
    Vec3 best_normal;
    int hit = 0;

    for (; shape != end; ++shape) {
        Vec3 center;
        float shape_radius;
        float time;

        if (shape->type == 0) {
            float combined;
            shape_radius = shape->extent.x * sqrtf(scale_sq);
            func_125E78(&center, matrix, &shape->center);
            combined = shape_radius + radius;
            if (func_11F2A0(&time, start, velocity, accel, &center, duration, combined)) {
                Vec3 point;
                trajectory(&point, start, velocity, accel, time);
                difference(&best_normal, &point, &center);
                scale_vector(&best_normal, &best_normal, 1.0f / combined);
                offset_point(&best_point, &center, &best_normal, shape_radius);
                duration = time;
                hit = 1;
            }
        } else if (shape->type == 4) {
            float scale = sqrtf(scale_sq);
            float height = shape->extent.y * scale;
            float local_y;

            shape_radius = shape->extent.x * scale;
            func_125E78(&center, matrix, &shape->center);
            if (func_11F620(&time, &local_y, start, velocity, accel, &center, &D_00217E88,
                             duration, height, shape_radius)) {
                Vec3 point;
                Vec3 delta;
                trajectory(&point, start, velocity, accel, time);
                center.y += local_y;
                difference(&delta, &point, &center);
                scale_vector(&best_normal, &delta, 1.0f / sqrtf(length_squared(&delta)));
                offset_point(&best_point, &center, &best_normal, shape_radius);
                duration = time;
                hit = 1;
            }
        } else if (shape->type == 5 &&
                   func_120818(&time, &best_point, &best_normal, start, velocity, accel,
                               &shape->center, &shape->extent, matrix, radius, duration)) {
            duration = time;
            hit = 1;
        }
    }

    if (hit) {
        *time_out = duration;
        *point_out = best_point;
        *normal_out = best_normal;
    }
    return hit;
}
