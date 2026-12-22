/* RAC5 role
 * Symbol: func_1020F8
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_102478 and
 *   returns nothing.
 * Evidence: func_102478 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1020F8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1020F8 */
void func_102478(float *q, float *m);

void func_1020F8(float *q, float *m)
{
    func_102478(q, m);
}
