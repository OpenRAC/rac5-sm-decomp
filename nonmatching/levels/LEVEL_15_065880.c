/* USA LEVEL_15.REL [0x065880, 0x065A90).
 * Isolated link with gnu-ee-trial-divpad (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_15, LEVEL_21: 524/528 linked bytes, 93 differing words,
 * first differing word +0x78.
 *
 * Retry: Recover the normalization result lowering after the first square root and compare the
 * second sqrtf offset.
 */

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    Point center;
    float radius;
} Sphere;

static __inline__ unsigned char normalize(Point *out, const Point *in)
{
    float distanceSquared = in->x * in->x + in->y * in->y + in->z * in->z;
    float inverseLength;

    if (distanceSquared < 2.3841858e-7f)
        return 0;
    inverseLength = 1.0f / __builtin_sqrtf(distanceSquared);
    out->x = in->x * inverseLength;
    out->y = in->y * inverseLength;
    out->z = in->z * inverseLength;
    return 1;
}

void func_065880(Sphere *sphere, const Point *center, float radius)
{
    Point delta;
    Point normal;
    Point oldEdge;
    Point newEdge;
    float oldRadius;
    float newRadius;

    delta.x = sphere->center.x - center->x;
    delta.y = sphere->center.y - center->y;
    delta.z = sphere->center.z - center->z;
    if (normalize(&normal, &delta)) {
        oldRadius = sphere->radius;
        newRadius = -radius;
        oldEdge.x = sphere->center.x + normal.x * oldRadius;
        oldEdge.y = sphere->center.y + normal.y * oldRadius;
        oldEdge.z = sphere->center.z + normal.z * oldRadius;
        newEdge.x = center->x + normal.x * newRadius;
        newEdge.y = center->y + normal.y * newRadius;
        newEdge.z = center->z + normal.z * newRadius;

        sphere->center.x = (newEdge.x + oldEdge.x) * 0.5f;
        oldEdge.x -= sphere->center.x;
        sphere->center.y = (newEdge.y + oldEdge.y) * 0.5f;
        oldEdge.y -= sphere->center.y;
        sphere->center.z = (newEdge.z + oldEdge.z) * 0.5f;
        oldEdge.z -= sphere->center.z;
        sphere->radius = __builtin_sqrtf(oldEdge.x * oldEdge.x + oldEdge.y * oldEdge.y
                                      + oldEdge.z * oldEdge.z);
    } else {
        oldRadius = sphere->radius;
        sphere->radius = (oldRadius + radius + __builtin_fabsf(radius - oldRadius)) * 0.5f;
    }
}
