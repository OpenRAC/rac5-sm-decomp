/* Level selection passes the saved value to the mode change routine. */
u32 D_L01_001F3FCC[1] = {
#include "data_inc/D_L01_001F3FCC.inc"
};

/* Sets the x coordinate of the base image. */
u16 level_select_base_x[1] = {
#include "data_inc/D_L01_001FEF3C.inc"
};

/* Sets the y coordinate of the base image. */
u16 level_select_base_y[1] = {
#include "data_inc/D_L01_001FEF40.inc"
};

/* Sets the width of the base image. */
u16 level_select_base_width[1] = {
#include "data_inc/D_L01_001FEF44.inc"
};

/* Sets the height of the base image. */
u16 level_select_base_height[1] = {
#include "data_inc/D_L01_001FEF48.inc"
};

/* Sets the x coordinate of the planet image. */
u16 level_select_planet_x[1] = {
#include "data_inc/D_L01_001FEF4C.inc"
};

/* Sets the y coordinate of the planet image. */
u16 level_select_planet_y[1] = {
#include "data_inc/D_L01_001FEF50.inc"
};

/* Sets the width of the planet image. */
u16 level_select_planet_width[1] = {
#include "data_inc/D_L01_001FEF54.inc"
};

/* Sets the height of the planet image. */
u16 level_select_planet_height[1] = {
#include "data_inc/D_L01_001FEF58.inc"
};

/* Horizontal destination of the selected picture. */
s32 level_select_target_x[1] = {
#include "data_inc/D_L01_001FEF5C.inc"
};

/* Vertical destination of the selected picture. */
s32 level_select_target_y[1] = {
#include "data_inc/D_L01_001FEF60.inc"
};

/* Destination side length of the selected picture. */
s32 level_select_target_size[1] = {
#include "data_inc/D_L01_001FEF64.inc"
};

/* Identifies the slot drawn at the interpolated size. */
s32 level_select_animated_slot[1] = {
#include "data_inc/D_L01_001FEF68.inc"
};

/* Counts down before switching slots and up after the switch. */
s32 level_select_blend_step[1] = {
#include "data_inc/D_L01_001FEF6C.inc"
};

/* Divides the current step to interpolate position and size. */
s32 level_select_blend_length[1] = {
#include "data_inc/D_L01_001FEF70.inc"
};

/* Selection requested by the level menu. */
s32 planet_screen_requested_slot[1] = {
#include "data_inc/D_L01_001FEF84.inc"
};

/* Blocks menu updates and drawing until the panel resumes. */
u8 level_select_suspended[1] = {0}; /* D_L01_001FF000 */

/* Color passed to the image draw calls. */
s32 level_select_image_color[1] = {
#include "data_inc/D_L01_001FF004.inc"
};

/* Formats completed and total counts for level selection. */
char level_select_progress_format[6] = {
#include "data_inc/D_L01_00212CB8.inc"
};

/* Alternate text selected by the level menu. */
char level_select_alt_text[4] = {
#include "data_inc/D_L01_00212CC0.inc"
};
