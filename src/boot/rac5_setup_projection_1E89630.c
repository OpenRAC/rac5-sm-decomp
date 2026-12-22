/* RAC5 role
 * Symbol: rac5_setup_projection_1E89630
 * Name: SetupProjectionFromAngles
 * Kind: descriptive
 * Subsystem: Graphics / Projection
 * Confidence: high
 * Behavior: Converts the horizontal and vertical view angles to projection
 *   scales, the reciprocal of the tangent of each half angle, and builds the
 *   projection matrix from them.
 * Evidence: DISPLAY_SetupProjection__Fffff calls this body. func_01E895A8
 *   receives the two scales and the two depth planes. The symbol is a
 *   descriptive name from earlier work.
 * Scope: SCUS_976.15, BOOT 0x01E89630, one placement
 */

/* USA boot 0x01E89630, 168 bytes. The last two arguments pass through in
 * order.
 */
extern float tanf(float);
extern void func_01E895A8(void *projection, float horizontal_scale,
                                      float vertical_scale, float near_plane, float far_plane);

void rac5_setup_projection_1E89630(void *projection, float horizontal, float vertical,
                                   float near_plane, float far_plane) {
    float vertical_scale = 1.0f / tanf(vertical * 0.5f);
    float horizontal_scale = 1.0f / tanf(horizontal * 0.5f);
    func_01E895A8(projection, horizontal_scale, vertical_scale, near_plane, far_plane);
}
