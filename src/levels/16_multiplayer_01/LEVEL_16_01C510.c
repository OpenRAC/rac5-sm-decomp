/* RAC5 role
 * Symbol: func_01C510
 * Name: SweepSphereAgainstShapes
 * Kind: descriptive
 * Subsystem: Collision
 * Confidence: medium
 * Behavior: Moves a sphere along a ray against a list of collision shapes
 *   attached to a transform and returns how far it can go. The radius of the
 *   sphere grows with the distance. For an oriented box or a sphere it steps
 *   along the ray by 1.5 times the current radius until the shapes touch, then
 *   corrects the distance to the exact contact point. Shapes of kind 4 are
 *   skipped, and the search stops as soon as the remaining distance is almost
 *   zero.
 * Evidence: LEVEL_01:0x01E928 calls it for the shape list of every nearby
 *   object after the triangle test. func_1044F0 transforms the shape center,
 *   func_0FE0D0 and func_0FD510 test the oriented box, func_01A6B0 and
 *   func_01A600 solve for the contact distance. Sibling function
 *   LEVEL_01:0x01D4A8 does the same with a constant radius.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x01C510; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x01C510 */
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
extern void func_1044F0(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern int func_0FE0D0(const Vec3 *point, const Vec3 *center, const Vec3 *extent, const Vec3 *x, const Vec3 *y, const Vec3 *z, float squared, float scale);
extern float func_0FD510(Vec3 *out, const Vec3 *center, const Vec3 *extent, const Vec3 *x, const Vec3 *y, const Vec3 *z, const Vec3 *point);
extern float func_01A6B0(const Vec3 *target, const Vec3 *direction, const Vec3 *point, float squared);
extern float func_01A600(const Vec3 *start, const Vec3 *direction, const Vec3 *center, float squared);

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

static inline float LengthSq(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline int TouchesBox(const Vec3 *point, const Vec3 *center, const Vec3 *extent, const Axes *axes, float squared, float scale)
{
    return func_0FE0D0(point, center, extent, &axes->x, &axes->y, &axes->z, squared, scale);
}

static inline float BoxDistanceSq(Vec3 *closest, const Vec3 *center, const Vec3 *extent, const Axes *axes, const Vec3 *point)
{
    return func_0FD510(closest, center, extent, &axes->x, &axes->y, &axes->z, point);
}

static inline float MarchBox(const Vec3 *start, const Vec3 *direction, float limit, float radius, float slope, const Vec3 *center, const Vec3 *extent, const Axes *axes, Vec3 *point, Vec3 *closest)
{
    float scale = LengthSq(&axes->z);
    float distance = limit;
    float t = radius * 1.5f;
    float reach;

    while (!(limit < t)) {
        float margin = radius + slope * t;

        MulAdd(point, start, direction, t);
        if ((unsigned char)TouchesBox(point, center, extent, axes, margin * margin, scale)) {
            distance = t;
            break;
        }
        t += margin * 1.5f;
    }
    MulAdd(point, start, direction, distance);
    reach = radius + slope * distance;
    if (BoxDistanceSq(closest, center, extent, axes, point) < reach * reach) {
        distance -= func_01A6B0(closest, direction, point, reach * reach);
    }
    return distance;
}

static inline float SquaredLength(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

static inline float MarchSphere(const Vec3 *start, const Vec3 *direction, float limit, float radius, float slope, const Vec3 *center, float size, Vec3 *point)
{
    float sx = start->x;
    float sy = start->y;
    float sz = start->z;
    float dx = direction->x;
    float dy = direction->y;
    float dz = direction->z;
    float cx = center->x;
    float cy = center->y;
    float cz = center->z;
    float t = radius * 1.5f;
    float distance = limit;
    float reach;
    float squared;

    while (!(limit < t)) {
        float margin = radius + slope * t;

        if (SquaredLength(sx + dx * t - cx, sy + dy * t - cy, sz + dz * t - cz) < (size + margin) * (size + margin)) {
            distance = t;
            break;
        }
        t += margin * 1.5f;
    }
    MulAdd(point, start, direction, distance);
    reach = radius + slope * distance + size;
    squared = reach * reach;
    if (DistanceSq(center, point) < squared) {
        distance = func_01A600(start, direction, center, squared);
    }
    return distance;
}

float func_01C510(const Vec3 *start, const Vec3 *direction, float limit, float radius, float slope, const Shape *shapes, int count, const Matrix *matrix)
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

            func_1044F0((Vec3 *)&work.box.center, matrix, &shape->center);
            Scale(&work.box.axes.x, inverse, (const Vec3 *)&matrix->row[0]);
            Scale(&work.box.axes.y, inverse, (const Vec3 *)&matrix->row[1]);
            Scale(&work.box.axes.z, inverse, (const Vec3 *)&matrix->row[2]);
            Scale((Vec3 *)&work.box.extent, scale, &shape->extent);
            limit = MarchBox(start, direction, limit, radius, slope, (Vec3 *)&work.box.center, (Vec3 *)&work.box.extent, &work.box.axes, (Vec3 *)&work.box.point, (Vec3 *)&work.box.closest);
            break;
        }
        case 0:
            func_1044F0((Vec3 *)&work.sphere.center, matrix, &shape->center);
            limit = MarchSphere(start, direction, limit, radius, slope, (Vec3 *)&work.sphere.center, shape->extent.x * scale, (Vec3 *)&work.sphere.point);
            break;
        }
        if (limit < 0.00048828125f) {
            break;
        }
    }
    return limit;
}
