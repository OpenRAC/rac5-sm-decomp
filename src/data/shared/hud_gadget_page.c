/* Horizontal cursor position in the gadget grid. */
s32 gadget_grid_column[1] = {0}; /* D_L01_00201604 */

/* Vertical cursor position in the gadget grid. */
s32 gadget_grid_row[1] = {0}; /* D_L01_00201608 */

/* Column found when locating the equipped gadget. */
s32 gadget_grid_initial_column[1] = {0}; /* D_L01_0020160C */

/* Row found when locating the equipped gadget. */
s32 gadget_grid_initial_row[1] = {0}; /* D_L01_00201610 */

/* Destination slot for a gadget assignment. */
s32 gadget_grid_active_slot[1] = {0}; /* D_L01_00201614 */

/* Gadget identifiers by slot with duplicates cleared on assignment. */
u32 gadget_grid_assignments[8] = {0}; /* D_L01_00201618 */

/* Updated on input and sampled during gadget drawing. */
MenuColorBlend D_L01_00201648[1] = {
#include "data_inc/D_L01_00201648.inc"
};

/* Supplies the color for highlighted tabs and slots. */
MenuColorBlend gadget_grid_highlight_blend[1] = {
#include "data_inc/D_L01_00201670.inc"
};

/* Gadget identifiers indexed by row and column. */
GadgetGridRow gadget_grid_items[3] = {
#include "data_inc/D_L01_00201698.inc"
};
