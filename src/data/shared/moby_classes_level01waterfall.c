/* Resource resolved for waterfall drawing. */
u32 waterfall_draw_handle[1] = {
#include "data_inc/D_L01_002085D4.inc"
};

/* Waterfall emitter called with nonzero angles. */
s32 waterfall_wide_emitter[1] = {
#include "data_inc/D_L01_002085D8.inc"
};

/* Waterfall emitter called with zero angles. */
s32 waterfall_straight_emitter[1] = {
#include "data_inc/D_L01_002085DC.inc"
};

/* Waterfall emitter passed a position and object axis. */
s32 waterfall_axis_emitter[1] = {
#include "data_inc/D_L01_002085E0.inc"
};

/* Sound pointer used with the waterfall voice. */
u32 waterfall_sound[1] = {0}; /* D_L01_002085E4 */

/* Waterfall update alternates the leading word between two states. */
u32 D_L01_002085E8[3] = {
#include "data_inc/D_L01_002085E8.inc"
};

/* Tint sent to the display list before the waterfall mesh. */
Vec4 waterfall_tint[1] = {
#include "data_inc/D_L01_00223660.inc"
};

/* Color sent alongside the waterfall tint. */
Vec4 waterfall_color[1] = {
#include "data_inc/D_L01_00223670.inc"
};

/* Supplies the x components of the waterfall light matrix. */
Vec3 waterfall_light_x[1] = {
#include "data_inc/D_L01_00223680.inc"
};

/* Supplies the y components of the waterfall light matrix. */
Vec3 waterfall_light_y[1] = {
#include "data_inc/D_L01_00223690.inc"
};

/* Supplies the z components of the waterfall light matrix. */
Vec3 waterfall_light_z[1] = {
#include "data_inc/D_L01_002236A0.inc"
};
