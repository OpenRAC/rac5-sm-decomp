/* RAC5 role
 * Symbol: func_018DB0
 * Name: SweepSphereAgainstPrimitives
 * Kind: descriptive
 * Subsystem: Collision / Sweep
 * Confidence: high
 * Behavior: Moves a sphere of the given radius from a start point along a
 *   direction and returns the travel distance, shortened by every primitive of
 *   a list. The primitives are placed by a matrix whose first axis gives the
 *   uniform scale: kind 5 is an oriented box (ray against the box, then a
 *   correction when the reached point is closer than the radius) and kind 0 a
 *   sphere treated in the same way. Kind 4 and other kinds are skipped.
 * Evidence: func_0DFD40 is the ray against oriented box test, func_0E0B20
 *   returns the squared distance to a box and func_0DEAE0 the ray against
 *   sphere test. The skipped kind 4 is handled elsewhere or unused; its
 *   meaning is not known.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x018DB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x018DB0 */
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

typedef struct Axes {
    Vec3 x;
    Vec3 y;
    Vec3 z;
} Axes;

typedef struct BoxWork {
    Axes axes;
    float pad24[3];
    Vec4 center;
    Vec4 extent;
    Vec4 point;
    Vec4 closest;
} BoxWork;

typedef struct SphereWork {
    Vec4 center;
    Vec4 point;
} SphereWork;

typedef union Work {
    BoxWork box;
    SphereWork sphere;
} Work;

typedef struct Shape {
    int kind;
    Vec3 center;
    char pad10[4];
    Vec3 extent;
    char pad20[8];
} Shape;

extern float sqrtf(float x);
extern void func_0EAA88(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern int func_0DFD40(float *out, const Vec3 *start, const Vec3 *direction, const Vec3 *center, const Vec3 *extent, const Vec3 *x, const Vec3 *y, const Vec3 *z, float limit);
extern float func_0E0B20(Vec3 *out, const Vec3 *center, const Vec3 *extent, const Vec3 *x, const Vec3 *y, const Vec3 *z, const Vec3 *point);
extern float func_018228(const Vec3 *target, const Vec3 *direction, const Vec3 *point, float squared);
extern float func_018178(const Vec3 *start, const Vec3 *direction, const Vec3 *center, float squared);
extern int func_0DEAE0(float *out, const Vec3 *start, const Vec3 *direction, const Vec3 *center, float limit, float squared);

static inline float Length(const Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(squared);
}

static inline float DistanceSq(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static inline void Scale(Vec3 *out, float s, const Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline void MulAdd(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline int SweepOrientedBox(float *out, const Vec3 *start, const Vec3 *direction, const Vec3 *center, const Vec3 *extent, const Axes *axes, float limit)
{
    return func_0DFD40(out, start, direction, center, extent, &axes->x, &axes->y, &axes->z, limit);
}

static inline float BoxDistanceSq(Vec3 *closest, const Vec3 *center, const Vec3 *extent, const Axes *axes, const Vec3 *point)
{
    return func_0E0B20(closest, center, extent, &axes->x, &axes->y, &axes->z, point);
}

float func_018DB0(const Vec3 *start, const Vec3 *direction, float limit, float radius, const Shape *shapes, int count, const Matrix *matrix)
{
    float scale = Length((const Vec3 *)&matrix->row[0]);
    const Shape *shape = shapes;
    const Shape *end = shape + count;
    Work work;

    for (; shape != end; shape++) {
        switch (shape->kind) {
        case 4:
            break;
        case 5: {
            float inverse = 1.0f / scale;
            float squared = radius * radius;
            float distance;

            func_0EAA88((Vec3 *)&work.box.center, matrix, &shape->center);
            Scale(&work.box.axes.x, inverse, (const Vec3 *)&matrix->row[0]);
            Scale(&work.box.axes.y, inverse, (const Vec3 *)&matrix->row[1]);
            Scale(&work.box.axes.z, inverse, (const Vec3 *)&matrix->row[2]);
            Scale((Vec3 *)&work.box.extent, scale, &shape->extent);
            distance = limit;
            if ((unsigned char)SweepOrientedBox(&distance, start, direction, (Vec3 *)&work.box.center, (Vec3 *)&work.box.extent, &work.box.axes, limit))
                distance -= radius;
            MulAdd((Vec3 *)&work.box.point, start, direction, distance);
            if (BoxDistanceSq((Vec3 *)&work.box.closest, (Vec3 *)&work.box.center, (Vec3 *)&work.box.extent, &work.box.axes, (Vec3 *)&work.box.point) < squared)
                distance -= func_018228((Vec3 *)&work.box.closest, direction, (Vec3 *)&work.box.point, squared);
            limit = distance;
            break;
        }
        case 0: {
            float size;
            float distance;
            float reach;
            float squared;

            func_0EAA88((Vec3 *)&work.sphere.center, matrix, &shape->center);
            size = shape->extent.x * scale;
            distance = limit;
            if (func_0DEAE0(&distance, start, direction, (Vec3 *)&work.sphere.center, limit, size * size))
                distance -= radius;
            MulAdd((Vec3 *)&work.sphere.point, start, direction, distance);
            reach = radius + size;
            squared = reach * reach;
            if (DistanceSq((Vec3 *)&work.sphere.center, (Vec3 *)&work.sphere.point) < squared)
                distance = func_018178(start, direction, (Vec3 *)&work.sphere.center, squared);
            limit = distance;
            break;
        }
        }
    }
    return limit;
}
