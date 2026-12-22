/* RAC5 role
 * Symbol: func_126470
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_126928 and
 *   returns nothing.
 * Evidence: func_126928 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x126470; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x126470 */
void func_126928(float *q, float *m);

void func_126470(float *q, float *m)
{
    func_126928(q, m);
}
