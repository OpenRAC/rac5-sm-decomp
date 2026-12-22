/* RAC5 role
 * Symbol: func_121410
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_121AC8 and
 *   returns nothing.
 * Evidence: func_121AC8 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x121410; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x121410 */
extern void func_121AC8(float *out, const float *matrix);

void func_121410(float *out, const float *matrix) {
    func_121AC8(out, matrix);
}
