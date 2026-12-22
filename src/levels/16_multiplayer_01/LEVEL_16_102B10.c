/* RAC5 role
 * Symbol: func_102B10
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_103090 and
 *   returns nothing.
 * Evidence: func_103090 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x102B10; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x102B10 */
extern void func_103090(float *out, const float *matrix);

void func_102B10(float *out, const float *matrix) {
    func_103090(out, matrix);
}
