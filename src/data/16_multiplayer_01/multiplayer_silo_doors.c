/* Sound read by the silo door update. */
MatchSoundRef mp_silo_door_sound[1] = {0}; /* D_L16_001BE304 */

/* Used for the second team in the alternate round mode. */
char mp_silo_team_notice[17] = {
#include "data_inc/D_L16_001D8268.inc"
};

/* Used for the remaining silo door announcements. */
char mp_silo_default_notice[16] = {
#include "data_inc/D_L16_001D8280.inc"
};
