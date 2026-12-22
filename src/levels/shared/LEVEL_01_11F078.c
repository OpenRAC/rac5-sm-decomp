/* RAC5 role
 * Symbol: func_11F078
 * Name: FirstTimeToPlane
 * Kind: descriptive
 * Subsystem: Collision / Moving point
 * Confidence: medium
 * Behavior: Projects a position, a velocity and an acceleration on a normal
 *   and finds the first time at which the moving point reaches the plane given
 *   by the offset. When the projected acceleration is below 0.00048828125 the
 *   equation is treated as linear, and otherwise both roots of the quadratic
 *   are tried, the earlier one first. A time is accepted when it lies between
 *   zero and the limit and the point still moves against the normal. The time
 *   is stored and 1 is returned, or 0 is returned when no time qualifies.
 * Evidence: The three dot products share the fifth argument, and the
 *   discriminant is the squared speed minus twice the acceleration times the
 *   distance, followed by sqrtf. The callers and the exact meaning of the
 *   offset are not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x11F078, LEVEL_02.REL + 0x1253C0,
 *   LEVEL_03.REL + 0x11D280 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x11F078 */
extern float sqrtf(float value);
extern float fabsf(float x);

int func_11F078(float *out, float *p, float *v, float *u, float *n, float limit, float k)
{
    float a;
    float b;
    float c;
    float t;
    float disc;
    float root;
    float inv;
    float mid;
    float w;
    float lo;
    float hi;
    float nx;
    float ny;
    float nz;

    nx = n[0];
    ny = n[1];
    nz = n[2];
    b = p[0] * nx + p[1] * ny + p[2] * nz;
    c = v[0] * nx + v[1] * ny + v[2] * nz;
    a = u[0] * nx + u[1] * ny + u[2] * nz;
    if (fabsf(a) < 0.00048828125f) {
        if (-0.00048828125f < c) {
            return 0;
        }
        t = -(b + k) / c;
        if (0.0f <= t) {
            if (t <= limit) {
                *out = t;
                return 1;
            }
        }
        return 0;
    }
    disc = c * c - (a + a) * (b + k);
    if (disc < 0.0f) {
        return 0;
    }
    root = sqrtf(disc);
    inv = 1.0f / a;
    mid = -c * inv;
    w = root * fabsf(inv);
    lo = mid - w;
    if (0.0f <= lo) {
        if (lo <= limit) {
            if (c + a * lo < 0.0f) {
                *out = lo;
                return 1;
            }
        }
    }
    hi = mid + w;
    if (0.0f <= hi) {
        if (hi <= limit) {
            if (c + a * hi < 0.0f) {
                *out = hi;
                return 1;
            }
        }
    }
    return 0;
}
