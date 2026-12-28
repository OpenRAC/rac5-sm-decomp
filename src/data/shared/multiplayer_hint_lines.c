/* Updated when a player or team exceeds the previous lead. */
s32 mp_leading_score[1] = {0}; /* D_L16_001B8354 */

/* Player or team used for the result and lead announcements. */
s32 mp_leader_id[1] = {
#include "data_inc/D_L16_001B8358.inc"
};

/* A nonzero target is checked against the player score. */
u32 mp_player_score_limit[1] = {0}; /* D_L16_001B8368 */

/* Hint shown when the score panel changes leader. */
char mp_lead_taken_hint[16] = {
#include "data_inc/D_L16_001CF928.inc"
};
