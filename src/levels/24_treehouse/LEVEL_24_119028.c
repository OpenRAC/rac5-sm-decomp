/* RAC5 role
 * Symbol: func_119028
 * Name: ForwardMatrixToQuaternion
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Passes an output quaternion and a matrix to func_1196E0 and
 *   returns nothing.
 * Evidence: func_1196E0 converts the rotation part of a matrix into a
 *   quaternion. This function adds no work of its own. The camera history
 *   passes the address of a quaternion and the axes of the camera.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x119028; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x119028 */
extern void func_1196E0(float *out, const float *matrix);

void func_119028(float *out, const float *matrix) {
    func_1196E0(out, matrix);
}
