/* RAC5 role
 * Symbol: func_121490
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_121810 and
 *   returns nothing.
 * Evidence: func_121810 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x121490; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x121490 */
void func_121810(float *q, float *m);

void func_121490(float *q, float *m)
{
    func_121810(q, m);
}
