/* RAC5 role
 * Symbol: func_123560
 * Name: MatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Converts the 3x3 rotation part of a 4x4 float matrix into a
 *   quaternion written as x, y, z, w. It selects the largest of the trace and
 *   the three diagonal combinations, takes the square root of that value plus
 *   one, and derives the other components from sums and differences of the
 *   off-diagonal elements. There is no return value.
 * Evidence: The four diagonal combinations, the 0.5 and 0.25 factors and the
 *   paired off-diagonal sums and differences are the standard matrix to
 *   quaternion conversion with a largest-component pivot; sqrtf is the only
 *   call. The original function name is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x123560, LEVEL_02.REL + 0x129840,
 *   LEVEL_03.REL + 0x1218A0 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x123560 */
extern float sqrtf(float x);

void func_123560(float *q, float *m)
{
    float tr;
    float x;
    float y;
    float z;
    float best;
    float s;
    float inv;
    int idx;

    idx = 0;
    tr = m[0] + m[5] + m[10];
    x = m[0] - m[5] - m[10];
    y = m[5] - m[0] - m[10];
    z = m[10] - m[0] - m[5];
    best = tr;
    if (best < x) {
        best = x;
        idx = 1;
    }
    if (best < y) {
        best = y;
        idx = 2;
    }
    if (best < z) {
        best = z;
        idx = 3;
    }
    s = sqrtf(best + 1.0f) * 0.5f;
    inv = 0.25f / s;
    switch (idx) {
    case 0:
        q[3] = s;
        q[0] = (m[6] - m[9]) * inv;
        q[1] = (m[8] - m[2]) * inv;
        q[2] = (m[1] - m[4]) * inv;
        break;
    case 1:
        q[3] = (m[6] - m[9]) * inv;
        q[0] = s;
        q[1] = (m[1] + m[4]) * inv;
        q[2] = (m[8] + m[2]) * inv;
        break;
    case 2:
        q[3] = (m[8] - m[2]) * inv;
        q[0] = (m[1] + m[4]) * inv;
        q[1] = s;
        q[2] = (m[6] + m[9]) * inv;
        break;
    case 3:
        q[3] = (m[1] - m[4]) * inv;
        q[0] = (m[8] + m[2]) * inv;
        q[1] = (m[6] + m[9]) * inv;
        q[2] = s;
        break;
    }
}
