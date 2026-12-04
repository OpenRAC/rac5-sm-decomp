/* USA LEVEL_04.REL body at 0x19C740. Retained C reconstruction.
 * Linked using the gnu-ee-trial-divpad compiler route and GNU EE as.
 * 416 of 432 bytes, 93 differing words.
 * First differing word at +0x0 in the representative placement.
 * Recover the original segment/plane predicate and vector-temporary schedule.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 lateral;
    char unknown_0c[0x14];
    Vec3 normal;
    char unknown_2c[4];
    Vec3 center;
} Plane;

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_19C740(const Plane *plane, const Vec3 *start, const Vec3 *end)
{
    Vec3 delta;
    Vec3 hit;
    float projection;
    float planeDistance;
    float t;
    unsigned char parallel;

    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    projection = Dot(&delta, &plane->normal);
    planeDistance = Dot(&plane->center, &plane->normal);
    parallel = __builtin_fabsf(projection) <= 0.00001f;
    if (parallel)
        return 0;

    t = (planeDistance - Dot(start, &plane->normal)) / projection;
    if (t < 0.0f)
        return 0;
    if (1.0f < t)
        return 0;

    hit.x = start->x + delta.x * t;
    hit.y = start->y + delta.y * t;
    hit.z = start->z + delta.z * t;
    hit.x -= plane->center.x;
    hit.y -= plane->center.y;
    hit.z -= plane->center.z;
    if (0.75f < __builtin_fabsf(hit.y - 2.0f))
        return 0;
    return __builtin_fabsf(Dot(&hit, &plane->lateral)) < 1.5f;
}
