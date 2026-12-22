/* RAC5 role
 * Symbol: func_102990
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_102D10 and
 *   returns nothing.
 * Evidence: func_102D10 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x102990; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x102990 */
void func_102D10(float *q, float *m);

void func_102990(float *q, float *m)
{
    func_102D10(q, m);
}
