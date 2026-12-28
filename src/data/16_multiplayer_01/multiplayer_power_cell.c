/* First record visited in the power cell texture range. */
MatchObjectRef mp_power_cell_begin[1] = {0}; /* D_L16_001BE004 */

/* End of the range computed from the texture block count. */
MatchObjectRef mp_power_cell_end[1] = {0}; /* D_L16_001BE008 */

/* Sound read when a player picks up a power cell. */
MatchSoundRef mp_power_cell_pickup_sound[1] = {0}; /* D_L16_001BE014 */

/* Matrix copied when the power cell activates or drops. */
MatchCellMatrix mp_cell_orientation[1] = {
#include "data_inc/D_L16_001D65D8.inc"
};

/* Announces a cell dropped by the second team. */
char mp_second_team_drop_hint[18] = {
#include "data_inc/D_L16_001D6600.inc"
};

/* Announces a cell dropped by the first team. */
char mp_first_team_drop_hint[17] = {
#include "data_inc/D_L16_001D6618.inc"
};

/* Power cell hint selected by the third flag bit. */
char D_L16_001D6630[21] = {
#include "data_inc/D_L16_001D6630.inc"
};

/* Power cell hint selected by the second flag bit. */
char D_L16_001D6648[20] = {
#include "data_inc/D_L16_001D6648.inc"
};

/* Additional hint for the same player under the second flag bit. */
char D_L16_001D6660[23] = {
#include "data_inc/D_L16_001D6660.inc"
};

/* Passed with the position when a cell is destroyed. */
u32 D_L16_001D66B8[70] = {
#include "data_inc/D_L16_001D66B8.inc"
};

/* Shown to the player carrying the cell. */
char mp_deliver_cell_hint[18] = {
#include "data_inc/D_L16_001D6C08.inc"
};
