/* Horizontal cursor position for the collection and preview. */
s32 weapon_grid_column[1] = {0}; /* D_L01_002049A4 */

/* Vertical cursor position for the collection and preview. */
s32 weapon_grid_row[1] = {0}; /* D_L01_002049A8 */

/* Wrap limit for horizontal input outside the short row. */
s32 weapon_grid_last_column[1] = {
#include "data_inc/D_L01_002049BC.inc"
};

/* Wrap limit for vertical input and index of the short row. */
s32 weapon_grid_last_row[1] = {
#include "data_inc/D_L01_002049C0.inc"
};

/* Updated on movement and sampled for item color. */
MenuColorBlend weapon_grid_item_blend[1] = {
#include "data_inc/D_L01_002049C8.inc"
};

/* Supplies the slot cursor color. */
MenuColorBlend weapon_grid_cursor_blend[1] = {
#include "data_inc/D_L01_002049F0.inc"
};
