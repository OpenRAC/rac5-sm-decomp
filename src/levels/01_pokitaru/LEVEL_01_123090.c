/* RAC5 role
 * Symbol: func_123090
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_123788 and
 *   returns nothing.
 * Evidence: func_123788 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x123090; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x123090 */
extern void func_123788(float *out, const float *matrix);

void func_123090(float *out, const float *matrix) {
    func_123788(out, matrix);
}
