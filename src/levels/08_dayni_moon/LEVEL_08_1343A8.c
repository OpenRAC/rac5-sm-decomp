/* RAC5 role
 * Symbol: func_1343A8
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_134A60 and
 *   returns nothing.
 * Evidence: func_134A60 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1343A8; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1343A8 */
extern void func_134A60(float *out, const float *matrix);

void func_1343A8(float *out, const float *matrix) {
    func_134A60(out, matrix);
}
