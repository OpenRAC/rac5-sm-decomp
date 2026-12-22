/* RAC5 role
 * Symbol: func_11EF18
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_11F498 and
 *   returns nothing.
 * Evidence: func_11F498 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x11EF18; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x11EF18 */
extern void func_11F498(float *out, const float *matrix);

void func_11EF18(float *out, const float *matrix) {
    func_11F498(out, matrix);
}
