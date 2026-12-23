/* RAC5 role
 * Symbol: func_126F70
 * Name: VEC_MulInvertMat4x3Vec3
 * Kind: descriptive
 * Subsystem: Vector math / Matrix
 * Confidence: high
 * Behavior: Moves a point into the space of a frame with three perpendicular
 *   axes and an origin: it subtracts the origin and divides the dot product
 *   with each axis by the squared length of that axis. The last argument, 0 in
 *   the known call, is not read.
 * Evidence: The origin follows the three axes in the matrix. The same
 *   function in OpenRAC/rac-sac-decomp is named VEC_MulInvertMat4x3Vec3; its
 *   last parameter is a hint that the matrix is orthogonal.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x126F70, LEVEL_02.REL + 0x12D2A8,
 *   LEVEL_03.REL + 0x125130 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x126F70 */
static inline void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static inline float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void func_126F70(float *out, float *m, float *b, int unused)
{
    float d[3];
    float x;
    float y;
    float z;

    Sub3(d, b, m + 9);
    x = Dot3(d, m) * (1.0f / Dot3(m, m));
    y = Dot3(d, m + 3) * (1.0f / Dot3(m + 3, m + 3));
    z = Dot3(d, m + 6) * (1.0f / Dot3(m + 6, m + 6));
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
