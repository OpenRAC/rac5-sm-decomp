/* RAC5 role
 * Symbol: func_11C668
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_11C9E8 and
 *   returns nothing.
 * Evidence: func_11C9E8 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x11C668; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x11C668 */
void func_11C9E8(float *q, float *m);

void func_11C668(float *q, float *m)
{
    func_11C9E8(q, m);
}
