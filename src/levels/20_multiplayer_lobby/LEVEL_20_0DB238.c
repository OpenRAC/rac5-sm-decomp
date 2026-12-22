/* RAC5 role
 * Symbol: func_0DB238
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_0DB5B8 and
 *   returns nothing.
 * Evidence: func_0DB5B8 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0DB238; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0DB238 */
void func_0DB5B8(float *q, float *m);

void func_0DB238(float *q, float *m)
{
    func_0DB5B8(q, m);
}
