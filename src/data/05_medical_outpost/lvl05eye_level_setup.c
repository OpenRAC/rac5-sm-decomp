/* Eye update plays this when the voice slot is free. */
ResolvedSoundSlot outpost_eye_voice_sound[1] = {0}; /* D_L05_001F76C0 */

/* Packed image flags passed with the draw parameters. */
u32 outpost_eye_draw_flags[1] = {
#include "data_inc/D_L05_001F76F4.inc"
};

/* Packed image flags used to draw the scrolling beam. */
u32 outpost_eye_beam_flags[1] = {
#include "data_inc/D_L05_001F76F8.inc"
};

/* First word used for the effect emitted from a point along a direction. */
u32 D_L05_001F76FC[4] = {
#include "data_inc/D_L05_001F76FC.inc"
};

/* Colour selected for each output vertex. */
u32 outpost_eye_vertex_colors[8] = {
#include "data_inc/D_L05_002109A8.inc"
};

/* Vertex index selects the factor applied to width or length. */
f32 outpost_eye_vertex_factors[8] = {
#include "data_inc/D_L05_002109C8.inc"
};
