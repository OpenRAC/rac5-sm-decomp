/* RAC5 role
 * Symbol: func_101320
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_1016A0 and
 *   returns nothing.
 * Evidence: func_1016A0 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x101320; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x101320 */
void func_1016A0(float *q, float *m);

void func_101320(float *q, float *m)
{
    func_1016A0(q, m);
}
