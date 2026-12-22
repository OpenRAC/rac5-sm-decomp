/* RAC5 role
 * Symbol: func_102120
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_1026A0 and
 *   returns nothing.
 * Evidence: func_1026A0 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x102120; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x102120 */
extern void func_1026A0(float *out, const float *matrix);

void func_102120(float *out, const float *matrix) {
    func_1026A0(out, matrix);
}
