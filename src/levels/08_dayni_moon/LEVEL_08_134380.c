/* RAC5 role
 * Symbol: func_134380
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_134838 and
 *   returns nothing.
 * Evidence: func_134838 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x134380; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x134380 */
void func_134838(float *q, float *m);

void func_134380(float *q, float *m)
{
    func_134838(q, m);
}
