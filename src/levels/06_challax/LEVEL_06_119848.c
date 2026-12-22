/* RAC5 role
 * Symbol: func_119848
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_119BC8 and
 *   returns nothing.
 * Evidence: func_119BC8 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x119848; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x119848 */
void func_119BC8(float *q, float *m);

void func_119848(float *q, float *m)
{
    func_119BC8(q, m);
}
