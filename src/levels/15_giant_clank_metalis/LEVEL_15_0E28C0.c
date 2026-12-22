/* RAC5 role
 * Symbol: func_0E28C0
 * Name: IntersectRaySphere
 * Kind: descriptive
 * Subsystem: Collision / Intersection
 * Confidence: high
 * Behavior: Intersects a ray with a sphere whose radius is the sum of the
 *   two given radii. Returns 1 and stores the entry distance when it is not
 *   negative and not above the limit; stores 0 and returns 1 when the ray
 *   starts inside the sphere; returns 0 when the ray misses or the entry is
 *   too far.
 * Evidence: The body solves the quadratic for a unit direction: the square
 *   root of the discriminant comes from sqrtf and the root nearer to the start
 *   is used. The caller at 0x0E29F0 passes origin, direction, limit, center
 *   and two radii and builds the contact point from the stored distance.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0E28C0, LEVEL_21.REL + 0x0E28C0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0E28C0 */
typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

extern float sqrtf(float x);

int func_0E28C0(float *t_out, V3 *origin, V3 *dir, float t_max, V3 *center, float sphere_radius, float radius)
{
    float sum = sphere_radius + radius;
    float sum2 = sum * sum;
    float px;
    float py;
    float pz;
    float dx;
    float dy;
    float dz;
    float along;
    float dist2;
    float disc;
    float root;
    float t;

    px = origin->x;
    py = origin->y;
    pz = origin->z;
    dx = px - center->x;
    dy = py - center->y;
    dz = pz - center->z;
    along = dir->x * dx + dir->y * dy + dir->z * dz;
    dist2 = dx * dx + dy * dy + dz * dz;
    disc = along * along + sum2 - dist2;
    if (disc < 0.0f)
        return 0;
    root = sqrtf(disc);
    t = -root - along;
    if (t_max < t)
        return 0;
    if (t >= 0.0f) {
        *t_out = t;
        return 1;
    }
    if (!(along <= root))
        return 0;
    *t_out = 0.0f;
    return 1;
}
