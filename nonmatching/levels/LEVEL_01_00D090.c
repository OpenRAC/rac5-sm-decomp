/* LEVEL_01.REL:0x00D090 transforms and dispatches the supported collision primitives. */
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    struct {
        Vec3 vector;
        float w;
    } columns[4];
} Transform;
typedef struct {
    int type;
    Vec3 center;
    float field_10;
    Vec3 extents;
    char padding_20[8];
} Primitive;
typedef struct {
    char padding_00[0x18];
    Vec3 origin;
} Query;
typedef struct {
    Vec3 axes[3];
    Vec3 center;
    Vec3 extents;
} Box;
typedef struct {
    Vec3 center;
    float radius;
} Sphere;

extern float sqrtf(float);
extern void func_125E78(Vec3 *, const Transform *, const Vec3 *);
extern void func_00F1E0(void *, const Query *, const Box *);
extern void func_0102D0(void *, const Query *, const Sphere *);

static inline void scale(Vec3 *out, const Vec3 *a, float factor)
{
    out->x = factor * a->x;
    out->y = factor * a->y;
    out->z = factor * a->z;
}

static inline void subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void func_00D090(void *result, const Query *query, const Primitive *primitives, int count,
                 const Transform *matrix)
{
    const Primitive *end = primitives + count;
    const Vec3 *x = &matrix->columns[0].vector;
    const Vec3 *y = &matrix->columns[1].vector;
    const Vec3 *z = &matrix->columns[2].vector;
    float length = sqrtf(x->x * x->x + x->y * x->y + x->z * x->z);

    for (; primitives != end; primitives++) {
        switch (primitives->type) {
        case 5: {
            Box box;
            float inv = 1.0f / length;

            func_125E78(&box.center, matrix, &primitives->center);
            subtract(&box.center, &box.center, &query->origin);
            scale(&box.axes[0], x, inv);
            scale(&box.axes[1], y, inv);
            scale(&box.axes[2], z, inv);
            scale(&box.extents, &primitives->extents, length);
            func_00F1E0(result, query, &box);
            break;
        }
        case 0: {
            Sphere sphere;
            func_125E78(&sphere.center, matrix, &primitives->center);
            subtract(&sphere.center, &sphere.center, &query->origin);
            sphere.radius = primitives->extents.x * length;
            func_0102D0(result, query, &sphere);
            break;
        }
        }
    }
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 20 isolated placements.
 * Representative body 620/632 bytes, 155 differing words, first difference +0x0.
 * Remaining work
 * Verify the level-local matrix helper and release-specific primitive layouts before revisiting
 * spill order.
 */
