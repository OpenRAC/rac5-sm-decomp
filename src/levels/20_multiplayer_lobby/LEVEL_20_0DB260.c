/* RAC5 role
 * Symbol: func_0DB260
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_0DB7E0 and
 *   returns nothing.
 * Evidence: func_0DB7E0 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0DB260; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0DB260 */
extern void func_0DB7E0(float *out, const float *matrix);

void func_0DB260(float *out, const float *matrix) {
    func_0DB7E0(out, matrix);
}
