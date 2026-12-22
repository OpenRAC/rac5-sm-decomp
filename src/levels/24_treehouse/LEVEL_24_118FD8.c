/* RAC5 role
 * Symbol: func_118FD8
 * Name: MatrixFromQuaternion
 * Kind: descriptive
 * Subsystem: Math / Matrix
 * Confidence: high
 * Behavior: Builds a matrix from a quaternion with func_118F10 and returns
 *   the address of the matrix.
 * Evidence: A caller passes a matrix and the quaternion of a pose.
 *   func_118F10 writes the output; this function adds only the returned
 *   address.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x118FD8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x118FD8 */
extern void func_118F10(float *m, float *q);

float *func_118FD8(float *m, float *q) {
    func_118F10(m, q);
    return m;
}
