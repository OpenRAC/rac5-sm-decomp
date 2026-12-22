/* RAC5 role
 * Symbol: func_0FC400
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_0FC980 and
 *   returns nothing.
 * Evidence: func_0FC980 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0FC400; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0FC400 */
extern void func_0FC980(float *out, const float *matrix);

void func_0FC400(float *out, const float *matrix) {
    func_0FC980(out, matrix);
}
