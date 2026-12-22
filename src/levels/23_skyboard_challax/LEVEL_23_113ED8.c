/* RAC5 role
 * Symbol: func_113ED8
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_114590 and
 *   returns nothing.
 * Evidence: func_114590 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x113ED8; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x113ED8 */
extern void func_114590(float *out, const float *matrix);

void func_113ED8(float *out, const float *matrix) {
    func_114590(out, matrix);
}
