/* RAC5 role
 * Symbol: func_113EB0
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_114368 and
 *   returns nothing.
 * Evidence: func_114368 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x113EB0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x113EB0 */
void func_114368(float *q, float *m);

void func_113EB0(float *q, float *m)
{
    func_114368(q, m);
}
