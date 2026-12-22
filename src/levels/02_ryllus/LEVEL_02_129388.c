/* RAC5 role
 * Symbol: func_129388
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_129840 and
 *   returns nothing.
 * Evidence: func_129840 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x129388; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x129388 */
void func_129840(float *q, float *m);

void func_129388(float *q, float *m)
{
    func_129840(q, m);
}
