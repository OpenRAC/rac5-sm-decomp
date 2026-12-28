/* Starting coordinate for the smooth cursor move */
f32 grid_cursor_start[1] = {0}; /* D_L01_001FCAAC */

/* Destination coordinate for the smooth cursor move */
f32 grid_cursor_target[1] = {0}; /* D_L01_001FCAB0 */

/* Increment applied during cursor movement */
f32 grid_cursor_step[1] = {
#include "data_inc/D_L01_001FCAB8.inc"
};

/* Step passed to the page scroll interpolator */
f32 grid_scroll_step[1] = {
#include "data_inc/D_L01_001FCABC.inc"
};
