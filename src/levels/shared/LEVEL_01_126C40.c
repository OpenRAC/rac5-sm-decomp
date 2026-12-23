/* RAC5 role
 * Symbol: func_126C40
 * Name: VEC_MulInvertMat3Vec3
 * Kind: descriptive
 * Subsystem: Vector math / Matrix
 * Confidence: high
 * Behavior: Multiplies a vector by the inverse of a 3 by 3 matrix whose axes
 *   are perpendicular: each result is the dot product with one axis divided by
 *   the squared length of that axis. The last argument, 0 in the known call,
 *   is not read.
 * Evidence: The three quotients undo a rotation with a scale per axis. The
 *   same function in OpenRAC/rac-sac-decomp is named VEC_MulInvertMat3Vec3;
 *   its last parameter is a hint that the matrix is orthogonal.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x126C40, LEVEL_02.REL + 0x12CF78,
 *   LEVEL_03.REL + 0x124E00 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x126C40 */
void func_126C40(float *out, float *m, float *v, int unused)
{
    float *c0 = m;
    float *c1 = m + 3;
    float *c2 = m + 6;
    float inv0 = 1.0f / (c0[0] * c0[0] + c0[1] * c0[1] + c0[2] * c0[2]);
    float inv1 = 1.0f / (c1[0] * c1[0] + c1[1] * c1[1] + c1[2] * c1[2]);
    float inv2 = 1.0f / (c2[0] * c2[0] + c2[1] * c2[1] + c2[2] * c2[2]);
    float r0 = (v[0] * c0[0] + v[1] * c0[1] + v[2] * c0[2]) * inv0;
    float r1 = (v[0] * c1[0] + v[1] * c1[1] + v[2] * c1[2]) * inv1;
    float r2 = (v[0] * c2[0] + v[1] * c2[1] + v[2] * c2[2]) * inv2;
    out[0] = r0;
    out[1] = r1;
    out[2] = r2;
}
