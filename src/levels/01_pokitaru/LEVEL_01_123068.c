/* RAC5 role
 * Symbol: func_123068
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_123560 and
 *   returns nothing.
 * Evidence: func_123560 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x123068; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x123068 */
void func_123560(float *q, float *m);

void func_123068(float *q, float *m)
{
    func_123560(q, m);
}
