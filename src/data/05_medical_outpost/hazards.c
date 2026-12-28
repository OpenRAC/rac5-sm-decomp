/* Controller sets the inner radius of the swirl effect. */
f32 outpost_swirl_inner_radius[1] = {
#include "data_inc/D_L05_001F7698.inc"
};

/* Capped counter selects thresholds when the eye is slowed. */
u32 outpost_eye_slowdown_count[1] = {0}; /* D_L05_001F76BC */

/* Eye update plays this when the voice slot is free. */
DataAddress outpost_eye_voice_sound[1] = {0}; /* D_L05_001F76C0 */

/* Image index inserted before drawing the beam glow. */
u32 outpost_eye_glow_flags[1] = {
#include "data_inc/D_L05_001F76EC.inc"
};

/* Image index inserted before drawing the flare. */
u32 outpost_eye_flare_flags[1] = {
#include "data_inc/D_L05_001F76F0.inc"
};

/* Packed image flags passed with the draw parameters. */
u32 outpost_eye_draw_flags[1] = {
#include "data_inc/D_L05_001F76F4.inc"
};

/* Packed image flags used to draw the scrolling beam. */
u32 outpost_eye_beam_flags[1] = {
#include "data_inc/D_L05_001F76F8.inc"
};

/* First word used for the effect emitted from a point along a direction. */
DrawWordBlock16 outpost_eye_spark_flags[1] = {
#include "data_inc/D_L05_001F76FC.inc"
};

/* First word receives an image index for drawing the light trail. */
DrawWordBlock16 outpost_light_trail_flags[1] = {
#include "data_inc/D_L05_001F770C.inc"
};

/* Bounds the loop rebasing live platform actors. */
u32 outpost_platform_base_count[1] = {
#include "data_inc/D_L05_001F77FC.inc"
};

/* Limits the enabled links processed within the base loop. */
u32 outpost_platform_link_count[1] = {
#include "data_inc/D_L05_001F7800.inc"
};

/* Each spark plays this sound through its own slot. */
DataAddress outpost_platform_spark_sound[1] = {0}; /* D_L05_001F7810 */

/* Played on the platform without saving a voice. */
DataAddress outpost_platform_sound[1] = {0}; /* D_L05_001F7814 */

u16 D_L05_002109A2[3] = {0}; /* D_L05_002109A2 */

/* Colour selected for each output vertex. */
u32 outpost_eye_vertex_colors[8] = {
#include "data_inc/D_L05_002109A8.inc"
};

/* Vertex index selects the factor applied to width or length. */
f32 outpost_eye_vertex_factors[8] = {
#include "data_inc/D_L05_002109C8.inc"
};

/* Opening pair gives the wrapped texture scroll increments. */
EyeScrollBlock outpost_eye_scroll_step[1] = {
#include "data_inc/D_L05_002109F0.inc"
};

u8 D_L05_002112DD[3] = {0}; /* D_L05_002112DD */

/* Copied to the platform matrix position. */
Vec3 outpost_platform_start[1] = {
#include "data_inc/D_L05_002112E0.inc"
};

u32 D_L05_002112EC[1] = {0}; /* D_L05_002112EC */

/* Subtracting the origin gives each forward direction. */
Vec3 outpost_platform_targets[3] = {
#include "data_inc/D_L05_002112F0.inc"
};
