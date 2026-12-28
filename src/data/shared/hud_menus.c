/* Interpolated vertical position of the cursor */
s32 grid_cursor_y[1] = {0}; /* D_L01_001FCAC0 */

/* Row index wrapped by vertical movement */
s32 grid_selected_row[1] = {0}; /* D_L01_001FCAC4 */

/* Visible column selected by horizontal movement */
s32 grid_selected_column[1] = {
#include "data_inc/D_L01_001FCAC8.inc"
};

/* Fraction converted to a percentage for display */
s32 grid_percentage[1] = {0}; /* D_L01_001FCACC */

/* Current page scroll coordinate */
s32 grid_scroll_position[1] = {0}; /* D_L01_001FCAD0 */

/* Added to the visible column to select an entry */
s32 grid_first_column[1] = {0}; /* D_L01_001FCADC */

/* Rotation in radians passed to the player preview */
f32 grid_preview_angle[1] = {0}; /* D_L01_001FCAE0 */

/* Options page base split across adjacent blocks */
u16 D_L01_001FEA20[] = {
#include "data_inc/D_L01_001FEA20.inc"
};
