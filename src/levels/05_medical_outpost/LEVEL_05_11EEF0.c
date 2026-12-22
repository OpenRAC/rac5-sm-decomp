/* RAC5 role
 * Symbol: func_11EEF0
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_11F270 and
 *   returns nothing.
 * Evidence: func_11F270 converts the rotation part of a 4x4 float matrix
 *   into a quaternion written as x, y, z, w. This function adds no work of its
 *   own; the original names of both are unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x11EEF0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x11EEF0 */
void func_11F270(float *q, float *m);

void func_11EEF0(float *q, float *m)
{
    func_11F270(q, m);
}
