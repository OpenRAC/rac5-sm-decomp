/* Opacity of the double gauge. */
s32 mp_double_gauge_alpha[1] = {0}; /* D_L16_001B854C */

/* Visibility flags indexed by slot and player. */
u8 mp_status_shown[8] = {0}; /* D_L16_001B9220 */

/* The first word offsets the panel in single mode. */
s32 D_L16_001B922C[3] = {
#include "data_inc/D_L16_001B922C.inc"
};

/* Second colour in each gauge blend. */
u32 mp_double_gauge_end_colours[2] = {
#include "data_inc/D_L16_001CFD28.inc"
};

/* First pair supplies the starting gauge colours. */
u32 mp_double_gauge_start_colours[32] = {
#include "data_inc/D_L16_001CFD30.inc"
};

/* Left edges by layout and side. */
MatchPanelPair mp_panel_left[5] = {
#include "data_inc/D_L16_001CFE30.inc"
};

/* Right edges by layout and side. */
MatchPanelPair mp_panel_right[5] = {
#include "data_inc/D_L16_001CFE58.inc"
};

/* Top edges by layout and side. */
MatchPanelPair mp_panel_top[5] = {
#include "data_inc/D_L16_001CFE80.inc"
};

/* Bottom edges by layout and side. */
MatchPanelPair mp_panel_bottom[5] = {
#include "data_inc/D_L16_001CFEA8.inc"
};

/* Individual display colours by layout and side. */
MatchPanelPair mp_panel_colours[5] = {
#include "data_inc/D_L16_001CFED0.inc"
};

/* Team display colours by layout and side. */
MatchPanelPair mp_team_panel_colours[5] = {
#include "data_inc/D_L16_001CFEF8.inc"
};

/* Icon width factors indexed by entry kind. */
f32 mp_panel_widths[8] = {
#include "data_inc/D_L16_001CFF50.inc"
};

/* Icon height factors indexed by entry kind at the start of the block. */
u32 mp_panel_heights[36] = {
#include "data_inc/D_L16_001CFF70.inc"
};
