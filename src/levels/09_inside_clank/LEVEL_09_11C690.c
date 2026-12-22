/* RAC5 role
 * Symbol: func_11C690
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_11CC10 and
 *   returns nothing.
 * Evidence: func_11CC10 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x11C690; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x11C690 */
extern void func_11CC10(float *out, const float *matrix);

void func_11C690(float *out, const float *matrix) {
    func_11CC10(out, matrix);
}
