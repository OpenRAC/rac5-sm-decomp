/* RAC5 role
 * Symbol: func_002458
 * Name: GetRelativeAngle
 * Kind: descriptive
 * Subsystem: Math / Angles
 * Confidence: high
 * Behavior: Returns the angle of a direction measured in the plane of two
 *   axes of a matrix. Takes the dot products of the direction with the first
 *   and the third row of the matrix and returns their arc tangent.
 * Evidence: atan2f receives both dot products and its result is returned;
 *   the camera turn function uses the result as an angle. The rows are read at
 *   word 0 and word 6 of the second argument, which is the packed three by
 *   three part of the matrix.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x002458, LEVEL_02.REL + 0x002458,
 *   LEVEL_03.REL + 0x002480 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x002458 */
extern float atan2f(float f12, float f13);

float func_002458(float *m, float *v)
{
    float *w = &v[6];
    float r0 = m[0] * v[0] + m[1] * v[1] + m[2] * v[2];
    float r1 = m[0] * w[0] + m[1] * w[1] + m[2] * w[2];

    return atan2f(r1, r0);
}
