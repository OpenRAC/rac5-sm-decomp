/* RAC5 role
 * Symbol: func_11D150
 * Name: ClosestPointOnBox
 * Kind: descriptive
 * Subsystem: Collision / Geometry
 * Confidence: high
 * Behavior: Finds the point of an oriented box that is nearest to a given
 *   point. The box has a centre, three half extents and three axis vectors.
 *   The offset from the centre is projected on each axis and clamped to the
 *   extent of that axis. The function stores the resulting point and returns
 *   the sum of the squared differences between the projections and their
 *   clamped values, which is 0 for a point inside the box.
 * Evidence: The three projections are compared with the negated and the
 *   positive extent, and the clamped values multiply the same three axes that
 *   gave the projections before the centre is added.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x11D150, LEVEL_02.REL + 0x123498,
 *   LEVEL_03.REL + 0x11B358 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x11D150 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*high < *value) {
        return high;
    }
    return value;
}

float func_11D150(Vec3 *out, const Vec3 *center, const float *extents, const Vec3 *u, const Vec3 *v,
                  const Vec3 *w, const Vec3 *point)
{
    float cx = center->x;
    float cy = center->y;
    float cz = center->z;
    float ux = u->x;
    float uy = u->y;
    float uz = u->z;
    float vx = v->x;
    float vz = v->z;
    float wx = w->x;
    float wy = w->y;
    float wz = w->z;
    float vy = v->y;
    float dx = point->x - cx;
    float dy = point->y - cy;
    float dz = point->z - cz;
    float a = dx * ux + dy * uy + dz * uz;
    float b = dx * vx + dy * vy + dz * vz;
    float c = dx * wx + dy * wy + dz * wz;
    float low0;
    float low1;
    float low2;
    float s;
    float t;
    float r;
    float x;
    float y;
    float z;
    float uzs;
    float ds;
    float dt;
    float dr;
    float distance2;

    low0 = -extents[0];
    s = *Clamp(&a, &low0, &extents[0]);
    low1 = -extents[1];
    t = *Clamp(&b, &low1, &extents[1]);
    low2 = -extents[2];
    r = *Clamp(&c, &low2, &extents[2]);
    uzs = uz * s;
    x = cx + ux * s;
    y = cy + uy * s;
    z = cz + uzs;
    ds = s - a;
    dt = t - b;
    dr = r - c;
    distance2 = ds * ds + dt * dt;
    out->x = x + vx * t + wx * r;
    out->y = y + vy * t + wy * r;
    out->z = z + vz * t + wz * r;
    return distance2 + dr * dr;
}
