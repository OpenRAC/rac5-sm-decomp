/* RAC5 role
 * Symbol: func_126628
 * Name: InvertScaledRotation
 * Kind: descriptive
 * Subsystem: Math / Matrix
 * Confidence: high
 * Behavior: Writes the inverse of the 3 by 3 part of a matrix that holds a
 *   rotation with one uniform scale. It transposes the nine values and
 *   multiplies them by 1 divided by the squared length of the first row. The
 *   fourth column and the position of the output are not written. The third
 *   argument, 0 in the known call, is not read.
 * Evidence: All nine values are read before the first one is written.
 *   LEVEL_01:0x016A98 passes a reference matrix, sets the position of the
 *   output itself and transforms vectors into the reference frame with it.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x126628, LEVEL_02.REL + 0x12C960,
 *   LEVEL_03.REL + 0x1247E8 and 5 more placements of this source; 8 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x126628 */
void func_126628(float *a0, float *a1, int unused)
{
    float m00 = a1[0];
    float m01 = a1[1];
    float m02 = a1[2];
    float m10 = a1[4];
    float m11 = a1[5];
    float m12 = a1[6];
    float m20 = a1[8];
    float m21 = a1[9];
    float m22 = a1[10];
    float s = 1.0f / (m00 * m00 + m01 * m01 + m02 * m02);

    a0[0] = m00 * s;
    a0[1] = m10 * s;
    a0[2] = m20 * s;
    a0[4] = m01 * s;
    a0[5] = m11 * s;
    a0[6] = m21 * s;
    a0[8] = m02 * s;
    a0[9] = m12 * s;
    a0[10] = m22 * s;
}
