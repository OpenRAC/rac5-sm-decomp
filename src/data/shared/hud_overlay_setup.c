/* Stage of the cursor movement */
s32 grid_cursor_state[1] = {
#include "data_inc/D_L01_001FCAA4.inc"
};

/* Stage of the page scroll */
s32 grid_scroll_state[1] = {
#include "data_inc/D_L01_001FCAA8.inc"
};

/* Interpolation fraction shared by cursor and scroll updates */
f32 grid_transition_fraction[1] = {0}; /* D_L01_001FCAB4 */

/* Coordinate saved at the start of a scroll */
s32 grid_scroll_start[1] = {0}; /* D_L01_001FCAD4 */

/* Destination coordinate for a page scroll */
s32 grid_scroll_target[1] = {0}; /* D_L01_001FCAD8 */
