/* RAC5 role
 * Symbol: func_119000
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_1194B8 and
 *   returns nothing.
 * Evidence: func_1194B8 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x119000; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x119000 */
void func_1194B8(float *q, float *m);

void func_119000(float *q, float *m)
{
    func_1194B8(q, m);
}
