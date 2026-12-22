/* RAC5 role
 * Symbol: func_102AE8
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_102E68 and
 *   returns nothing.
 * Evidence: func_102E68 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x102AE8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x102AE8 */
void func_102E68(float *q, float *m);

void func_102AE8(float *q, float *m)
{
    func_102E68(q, m);
}
