/* RAC5 role
 * Symbol: func_1213E8
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_1218A0 and
 *   returns nothing.
 * Evidence: func_1218A0 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1213E8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1213E8 */
void func_1218A0(float *q, float *m);

void func_1213E8(float *q, float *m)
{
    func_1218A0(q, m);
}
