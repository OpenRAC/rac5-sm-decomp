/* Column saved before moving the selection */
s32 quick_select_previous_column[1] = {0}; /* D_L01_001FEE60 */

/* Row saved before moving the selection */
s32 quick_select_previous_row[1] = {0}; /* D_L01_001FEE64 */

/* Toggle that prevents movement while set */
u8 quick_select_locked[1] = {0}; /* D_L01_001FEE6C */

/* First animated color updated by quick select */
MenuColorBlend quick_select_first_blend[1] = {
#include "data_inc/D_L01_001FEE78.inc"
};

/* Second animated color updated by quick select */
MenuColorBlend quick_select_second_blend[1] = {
#include "data_inc/D_L01_001FEEA0.inc"
};

/* Entry identifiers indexed by row and column */
QuickSelectRow quick_select_entries[2] = {
#include "data_inc/D_L01_001FEEC8.inc"
};
