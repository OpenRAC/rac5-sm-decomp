/* Index into the per player menu slots. */
u32 quick_select_player[1] = {0}; /* D_L01_00201264 */

/* Start of the per player quick select records. */
u8 quick_select_slots[104] = {
#include "data_inc/D_L01_00201518.inc"
};
