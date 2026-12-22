/* RAC5 role
 * Symbol: func_12EF38
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_12F5F0 and
 *   returns nothing.
 * Evidence: func_12F5F0 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x12EF38; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x12EF38 */
extern void func_12F5F0(float *out, const float *matrix);

void func_12EF38(float *out, const float *matrix) {
    func_12F5F0(out, matrix);
}
