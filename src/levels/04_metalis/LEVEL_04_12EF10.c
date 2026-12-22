/* RAC5 role
 * Symbol: func_12EF10
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_12F3C8 and
 *   returns nothing.
 * Evidence: func_12F3C8 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x12EF10; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x12EF10 */
void func_12F3C8(float *q, float *m);

void func_12EF10(float *q, float *m)
{
    func_12F3C8(q, m);
}
