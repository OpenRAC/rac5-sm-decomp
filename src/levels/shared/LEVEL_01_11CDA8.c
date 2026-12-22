/* RAC5 role
 * Symbol: func_11CDA8
 * Name: RayHitsVerticalCapsule
 * Kind: descriptive
 * Subsystem: Collision / Ray tests
 * Confidence: high
 * Behavior: Tests whether the ray p + t * v meets a vertical capsule of
 *   radius r and height h that stands on base, with t from 0 to maxT. It first
 *   solves the quadratic for the infinite cylinder, or only checks the
 *   distance when the ray is almost vertical. If the hit height is between 0
 *   and h it returns 1. Otherwise it tests the sphere at the nearer end of the
 *   capsule and returns 1 when that hit is in range, else 0.
 * Evidence: The discriminants and roots are those of the ray against
 *   cylinder and ray against sphere equations, and the end sphere is chosen by
 *   comparing the hit height with 0 and h. The accepted caller at
 *   LEVEL_01:0x020188 uses this function for one shape type of a list.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x11CDA8, LEVEL_02.REL + 0x1230F0,
 *   LEVEL_03.REL + 0x11AFB0 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x11CDA8 */
typedef struct { float x, y, z; } Vec3;

extern float sqrtf(float x);

static __inline__ int CapHit(float dot, float vy, float e, float d2, float rr, float maxT)
{
    float m;
    float c;
    float s;
    float t;

    m = dot + vy * e;
    c = m * m + rr - (d2 + e * e);
    if (c < 0.0f) {
        return 0;
    }
    s = sqrtf(c);
    t = -m - s;
    if (maxT < t) {
        return 0;
    }
    if (t < 0.0f) {
        if (-m + s >= 0.0f) {
            return 1;
        }
        return 0;
    }
    return 1;
}

int func_11CDA8(Vec3 *p, Vec3 *v, float maxT, float r, float h, Vec3 *base)
{
    float rr;
    float l2;
    float dot;
    float d2;
    float dx;
    float dy;
    float dz;
    float disc;
    float inv;
    float s;
    float t;
    float y;
    float t1;
    float t2;
    float bx;
    float by;
    float bz;
    float px;
    float py;
    float pz;
    float vx;
    float vy;
    float vz;

    bx = base->x;
    by = base->y;
    bz = base->z;
    px = p->x;
    py = p->y;
    pz = p->z;
    vx = v->x;
    vy = v->y;
    vz = v->z;
    rr = r * r;
    dx = px - bx;
    dy = py - by;
    dz = pz - bz;
    l2 = vx * vx + vz * vz;
    dot = vx * dx + vz * dz;
    d2 = dx * dx + dz * dz;
    if (l2 < 0.001f) {
        if (d2 > rr) {
            return 0;
        }
        t = 0.0f;
    } else {
        disc = dot * dot - l2 * (d2 - rr);
        if (disc < 0.0f) {
            return 0;
        }
        inv = 1.0f / l2;
        s = sqrtf(disc);
        t1 = (-dot - s) * inv;
        if (t1 > maxT) {
            return 0;
        }
        t2 = (-dot + s) * inv;
        if (t1 < 0.0f) {
            if (t2 < 0.0f) {
                return 0;
            }
            t = 0.0f;
        } else {
            t = t1;
        }
    }
    y = vy * t + dy;
    if (y < 0.0f) {
        return CapHit(dot, vy, dy, d2, rr, maxT);
    }
    if (y > h) {
        return CapHit(dot, vy, dy - h, d2, rr, maxT);
    }
    return 1;
}
