/* RAC5 role
 * Symbol: func_0FC3D8
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_0FC758 and
 *   returns nothing.
 * Evidence: func_0FC758 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0FC3D8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0FC3D8 */
void func_0FC758(float *q, float *m);

void func_0FC3D8(float *q, float *m)
{
    func_0FC758(q, m);
}
