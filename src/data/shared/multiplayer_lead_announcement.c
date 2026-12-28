/* Suppresses repeated lead announcements. */
u8 mp_lead_announced[1] = {0}; /* D_L16_001B8376 */

/* The first word identifies the side in the last domination announcement. */
s32 mp_last_announced_side[8] = {
#include "data_inc/D_L16_001B8378.inc"
};

/* Substitute text when no leader name is available. */
char mp_missing_leader_name[8] = {0}; /* D_L16_001CF8F0 */

/* Hint for a dominant blue side. */
char mp_blue_domination_hint[18] = {
#include "data_inc/D_L16_001CF8F8.inc"
};

/* Hint for a dominant red side. */
char mp_red_domination_hint[17] = {
#include "data_inc/D_L16_001CF910.inc"
};
