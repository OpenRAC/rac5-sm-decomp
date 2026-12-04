/*
 * USA LEVEL_01.REL candidate [0x0810B0, 0x08121C).
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Linked body exact in LEVEL_01.REL (364 bytes).
 * Other placements require their local symbol bindings.
 * Resolve the per-module shape-5 helper bindings with the coordinator and
 * rerun the named-import and complete body comparison at each lead.
 */
typedef union {
    struct { float x, y, z; } coordinates;
    float values[3];
} Vec3;

struct Shape {
    int kind;
    Vec3 center;
    float word10;
    float dimensions[3];
};

extern void func_080FE0(float *, float *, float *, float *);
extern float sqrtf(float);

static __inline__ float LengthXZSquared(Vec3 *center)
{
    return center->coordinates.x * center->coordinates.x + center->coordinates.z * center->coordinates.z;
}

void func_0810B0(Vec3 *low, Vec3 *high, struct Shape *shape)
{
    switch (shape->kind) {
    case 5:
        func_080FE0(low->values, high->values, shape->center.values, shape->dimensions);
        break;
    case 0: {
        Vec3 *center = &shape->center;
        float base = shape->dimensions[0];
        float radius = sqrtf(LengthXZSquared(center)) + base;

        float bottom = center->coordinates.y - base;
        float upper;

        low->coordinates.x = -radius;
        low->coordinates.y = bottom;
        low->coordinates.z = -radius;
        upper = center->coordinates.y;
        high->coordinates.x = radius;
        upper += base;
        high->coordinates.z = radius;
        high->coordinates.y = upper;
        break;
    }
    case 4: {
        Vec3 *center = &shape->center;
        float base = shape->dimensions[0];
        float extension = shape->dimensions[1];
        float radius = sqrtf(LengthXZSquared(center)) + base;

        float bottom = center->coordinates.y - base;
        float upper;

        low->coordinates.x = -radius;
        low->coordinates.y = bottom;
        low->coordinates.z = -radius;
        upper = center->coordinates.y;
        high->coordinates.x = radius;
        upper += base;
        high->coordinates.z = radius;
        high->coordinates.y = upper + extension;
        break;
    }
    }
}
