/* USA boot reconstruction. Pinned GNU emits 152 of 168 bytes, first difference +0x18, 31 differing words.
   Revisit how the half-angle and reciprocal constants stay live across tanf. */
/* Convert the two angular extents to projection scales. */
extern float tanf(float);
extern void projection_scales_01E895A8(void *projection, float horizontal_scale,
                                      float vertical_scale, float far_plane, float near_plane);

void rac5_setup_projection_1E89630(void *projection, float horizontal, float vertical,
                                   float near_plane, float far_plane) {
    float vertical_scale = 1.0f / tanf(vertical * 0.5f);
    float horizontal_scale = 1.0f / tanf(horizontal * 0.5f);
    projection_scales_01E895A8(projection, horizontal_scale, vertical_scale, far_plane, near_plane);
}
