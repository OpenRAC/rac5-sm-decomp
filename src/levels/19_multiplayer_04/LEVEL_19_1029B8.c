/* RAC5 role
 * Symbol: func_1029B8
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_102F38 and
 *   returns nothing.
 * Evidence: func_102F38 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1029B8; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1029B8 */
extern void func_102F38(float *out, const float *matrix);

void func_1029B8(float *out, const float *matrix) {
    func_102F38(out, matrix);
}
