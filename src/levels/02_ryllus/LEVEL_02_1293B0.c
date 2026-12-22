/* RAC5 role
 * Symbol: func_1293B0
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_129A68 and
 *   returns nothing.
 * Evidence: func_129A68 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1293B0; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1293B0 */
extern void func_129A68(float *out, const float *matrix);

void func_1293B0(float *out, const float *matrix) {
    func_129A68(out, matrix);
}
