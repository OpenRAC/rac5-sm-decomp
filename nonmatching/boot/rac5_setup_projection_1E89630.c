/* USA boot 0x01E89630, 168 bytes.
 * Measured 12 December 2026: all 168 body bytes are exact on
 * gnu-ee-trial-divpad with the GNU assembler, and both call targets resolve
 * to their retail addresses. The last two arguments are passed on in their
 * incoming order. Rebuilt tools; unaccepted witness.
 */
/* Convert the two angular extents to projection scales. */
extern float tanf(float);
extern void projection_scales_01E895A8(void *projection, float horizontal_scale,
                                      float vertical_scale, float near_plane, float far_plane);

void rac5_setup_projection_1E89630(void *projection, float horizontal, float vertical,
                                   float near_plane, float far_plane) {
    float vertical_scale = 1.0f / tanf(vertical * 0.5f);
    float horizontal_scale = 1.0f / tanf(horizontal * 0.5f);
    projection_scales_01E895A8(projection, horizontal_scale, vertical_scale, near_plane, far_plane);
}
