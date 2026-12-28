/* Team used to identify the side behind in objectives. */
u32 mp_last_objective_team[1] = {
#include "data_inc/D_L16_001BDC28.inc"
};

/* Prevents repeated hints for each player. */
u8 mp_objective_hint_sent[2] = {0}; /* D_L16_001BDC30 */

/* Incremented for missing markers before spawning. */
u32 mp_marker_spawn_counter[1] = {0}; /* D_L16_001BDC40 */

/* Shown after the initial delay if the player has not seen it. */
char mp_opening_objective_hint[19] = {
#include "data_inc/D_L16_001D4DC8.inc"
};

/* Shown above the player health threshold. */
char mp_objective_health_hint[21] = {
#include "data_inc/D_L16_001D4DE0.inc"
};

/* The controller marks this hint as shown for each player. */
char mp_objective_once_hint[21] = {
#include "data_inc/D_L16_001D4DF8.inc"
};
