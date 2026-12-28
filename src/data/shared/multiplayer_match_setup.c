/* Selects a column of the current level table. */
u32 multiplayer_match_column[1] = {0}; /* D_L16_001B4C28 */

/* Selects the round mask within the current level and mode. */
s32 mp_round_mode[1] = {0}; /* D_L16_001B4C2C */

/* Prevents changes to the mode after player setup. */
u8 mp_mode_locked[1] = {0}; /* D_L16_001B4C30 */

/* Stops a second run of player setup. */
u8 mp_players_set_up[1] = {0}; /* D_L16_001B4C31 */

/* Player setup sets this state and the reset routine clears it. */
s32 mp_setup_state[1] = {0}; /* D_L16_001B4C34 */

/* The low bit selects alternating player sides. */
s32 mp_side_counter[1] = {0}; /* D_L16_001B4C38 */

/* Model keys indexed by skin choice. */
u32 mp_skin_keys[15] = {
#include "data_inc/D_L16_001B4C48.inc"
};

/* Model variants indexed by skin and side. */
MatchSkinVariants mp_skin_variants[16] = {
#include "data_inc/D_L16_001B4C88.inc"
};

/* Object group bits indexed by level then mode and round. */
MatchLevelMasks mp_group_masks[4] = {
#include "data_inc/D_L16_001B8210.inc"
};

/* Text identifiers indexed by player during match setup. */
u32 mp_player_name_keys[2] = {
#include "data_inc/D_L16_001CF668.inc"
};

/* Formats the resolved player name. */
char mp_player_name_format[3] = {
#include "data_inc/D_L16_001CF670.inc"
};
