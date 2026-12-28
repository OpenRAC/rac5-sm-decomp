/* Storage passed with its capacity to menu setup */
u8 menu_item_buffer[4096] = {0}; /* D_L01_001FCB58 */

/* The item selection menu reads identifiers by row. */
s32 D_L01_002127B0[52] = {
#include "data_inc/D_L01_002127B0.inc"
};
