/* RAC5 role
 * Symbol: func_119870
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_119DF0 and
 *   returns nothing.
 * Evidence: func_119DF0 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x119870; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x119870 */
extern void func_119DF0(float *out, const float *matrix);

void func_119870(float *out, const float *matrix) {
    func_119DF0(out, matrix);
}
