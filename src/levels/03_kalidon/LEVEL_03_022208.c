/* RAC5 role
 * Symbol: func_022208
 * Name: CollectSpherePushes
 * Kind: descriptive
 * Subsystem: Collision / Push out
 * Confidence: high
 * Behavior: Tests a sphere (center and radius) against a list of primitives
 *   placed by a matrix: kind 0 is a sphere, kind 4 an upright capsule with a
 *   size and a height, kind 5 a box along the matrix axes. For every primitive
 *   that touches the sphere it takes the vector that separates them, turns it
 *   by a second matrix and files it under one of six directions, chosen by its
 *   largest component and the sign of that component. A direction keeps only
 *   the shortest vector with its squared length. Nothing is returned.
 * Evidence: func_11B538 is the squared distance to a box with its closest
 *   point and func_11BD38 the sphere against capsule test. That the six
 *   records are cleared by the caller and used to resolve a body against walls
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x022208; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x022208 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 row[4];
} Matrix;

typedef struct Matrix3 {
    Vec3 row[3];
} Matrix3;

typedef struct Push {
    Vec3 offset;
    float distance;
} Push;

typedef struct Volume {
    Vec3 center;
    float pad0C;
    Vec3 size;
} Volume;

typedef struct Shape {
    int kind;
    Volume volume;
    char pad20[8];
} Shape;

#define ALIGNED __attribute__((aligned(16)))

/* The vectors of the three shape kinds share one stack area; each starts on a quadword. */
typedef struct SphereWork {
    Vec3 base ALIGNED;
    Vec3 delta ALIGNED;
    Vec3 offset ALIGNED;
    Vec3 result ALIGNED;
} SphereWork;

typedef struct CapsuleWork {
    Vec3 base ALIGNED;
    Vec3 point ALIGNED;
    Vec3 normal ALIGNED;
    char pad30[0x10];
    Vec3 offset ALIGNED;
    Vec3 result ALIGNED;
    float depth ALIGNED;
} CapsuleWork;

typedef struct BoxWork {
    Vec3 base ALIGNED;
    Vec3 point ALIGNED;
    Vec3 offset ALIGNED;
    Vec3 result ALIGNED;
} BoxWork;

typedef union Work {
    SphereWork sphere;
    CapsuleWork capsule;
    BoxWork box;
} Work;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_124060(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern void func_123DF0(Vec3 *out, const Matrix3 *matrix, const Vec3 *v);
extern int func_11BD38(float *depth, Vec3 *point, Vec3 *normal, const Vec3 *center, float radius, const Vec3 *base, float size, float height);
extern float func_11B538(Vec3 *out, const Vec3 *center, const Vec3 *extent, const Vec4 *x, const Vec4 *y, const Vec4 *z, const Vec3 *point);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSq(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, float s, const Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline float ClampLow(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

static inline int MainDirection(const Vec3 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;
    float across = fabsf(x);
    float up = fabsf(y);
    float along = fabsf(z);
    int direction;

    if (across >= up && across >= along)
        direction = x < 0.0f ? 0 : 1;
    else if (up >= along)
        direction = y < 0.0f ? 2 : 3;
    else
        direction = z < 0.0f ? 4 : 5;
    return direction;
}

static inline void AddPush(Push *pushes, const Vec3 *offset)
{
    Push *push = &pushes[MainDirection(offset)];
    float distance = LengthSq(offset);

    if (distance < push->distance) {
        push->offset = *offset;
        push->distance = distance;
    }
}

void func_022208(Push *pushes, const Matrix3 *local, const Vec3 *center, const Shape *shapes, int count, const Matrix *matrix, float radius)
{
    const Shape *end = shapes + count;
    float squared = LengthSq((const Vec3 *)&matrix->row[0]);
    Work work;

    for (; shapes != end; shapes++) {
        switch (shapes->kind) {
        case 0: {
            const Volume *volume = &shapes->volume;
            float size = volume->size.x * Sqrt(squared);
            float reach;
            float distance;

            func_124060(&work.sphere.base, matrix, &volume->center);
            Sub(&work.sphere.delta, center, &work.sphere.base);
            distance = LengthSq(&work.sphere.delta);
            reach = radius + size;
            if (distance < reach * reach) {
                if (distance < 2.384185791015625e-7f) {
                    work.sphere.offset.x = 0.0f;
                    work.sphere.offset.y = 0.0f;
                    work.sphere.offset.z = 0.0f;
                } else {
                    float length = Sqrt(distance);

                    Scale(&work.sphere.offset, -ClampLow(length - size) / length, &work.sphere.delta);
                }
                func_123DF0(&work.sphere.result, local, &work.sphere.offset);
                AddPush(pushes, &work.sphere.result);
            }
            break;
        }
        case 4: {
            const Volume *volume = &shapes->volume;
            float scale = Sqrt(squared);
            float size = volume->size.x * scale;
            float height = volume->size.y * scale;

            func_124060(&work.capsule.base, matrix, &volume->center);
            if (func_11BD38(&work.capsule.depth, &work.capsule.point, &work.capsule.normal, center, radius, &work.capsule.base, size, height)) {
                Sub(&work.capsule.offset, &work.capsule.point, center);
                func_123DF0(&work.capsule.result, local, &work.capsule.offset);
                AddPush(pushes, &work.capsule.result);
            }
            break;
        }
        case 5:
            func_124060(&work.box.base, matrix, &shapes->volume.center);
            if (func_11B538(&work.box.point, &work.box.base, &shapes->volume.size, &matrix->row[0], &matrix->row[1], &matrix->row[2], center) < radius * radius) {
                Sub(&work.box.offset, &work.box.point, center);
                func_123DF0(&work.box.result, local, &work.box.offset);
                AddPush(pushes, &work.box.result);
            }
            break;
        }
    }
}
