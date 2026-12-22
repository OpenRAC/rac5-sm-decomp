/* RAC5 role
 * Symbol: func_0024C0
 * Name: GetHeadingInFrame
 * Kind: descriptive
 * Subsystem: Camera / Orientation
 * Confidence: high
 * Behavior: Returns the angle of a vector in the plane of the first and
 *   third axis of a frame: atan2f of the negated third component and the
 *   negated first component. The vector and the frame are not changed.
 * Evidence: The two dot products use the first three floats of the frame and
 *   the three floats at 0x18. The camera update passes a reference vector and
 *   the axes of the camera and uses the result as a heading.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0024C0, LEVEL_02.REL + 0x0024C0,
 *   LEVEL_03.REL + 0x0024E8 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0024C0 */
extern float atan2f(float a, float b);

float func_0024C0(float *a0, float *a1)
{
    float *r = a1 + 6;
    float d0 = a0[0] * a1[0] + a0[1] * a1[1] + a0[2] * a1[2];
    float d1 = a0[0] * r[0] + a0[1] * r[1] + a0[2] * r[2];

    return atan2f(-d1, -d0);
}
