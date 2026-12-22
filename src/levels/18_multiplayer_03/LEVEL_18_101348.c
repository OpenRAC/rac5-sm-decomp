/* RAC5 role
 * Symbol: func_101348
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_1018C8 and
 *   returns nothing.
 * Evidence: func_1018C8 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x101348; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x101348 */
extern void func_1018C8(float *out, const float *matrix);

void func_101348(float *out, const float *matrix) {
    func_1018C8(out, matrix);
}
