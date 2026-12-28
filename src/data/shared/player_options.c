/* Address of the state containing both player records. */
u32 player_state_address[1] = {0}; /* D_L01_001F3FB0 */

/* Formats a default player name from the slot index. */
char player_option_name_format[7] = {
#include "data_inc/D_L01_0020CC70.inc"
};
