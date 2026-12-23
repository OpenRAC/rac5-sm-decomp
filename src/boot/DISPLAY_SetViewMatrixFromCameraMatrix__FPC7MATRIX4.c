/* RAC5 role
 * Symbol: DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4
 * Name: DISPLAY_SetViewMatrixFromCameraMatrix
 * Kind: recovered
 * Subsystem: Graphics / Projection
 * Confidence: high
 * Behavior: Builds the global view matrix from a camera matrix.
 * Evidence: The boot symbol table names this address. func_01E896D8 writes
 *   the inverse of the camera transform to g_viewMat, with the x and z axes
 *   reversed.
 * Scope: SCUS_976.15, BOOT 0x01E88A70, one placement
 */

/* USA boot 0x01E88A70, 36 bytes. */
extern char g_viewMat[]; /* 0x01F7A840 */
extern void func_01E896D8(void *view, const void *camera);

void DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4(const void *camera_matrix) {
    func_01E896D8(g_viewMat, camera_matrix);
}
