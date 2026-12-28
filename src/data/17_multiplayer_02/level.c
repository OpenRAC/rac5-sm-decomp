char D_L17_0018E200[8] = {
#include "data_inc/D_L17_0018E200.inc"
};

/* Proximity checks start at this entry pointer. */
DataAddress mp_proximity_begin[1] = {0}; /* D_L17_001B11A4 */

/* Exclusive end of the proximity entry scan. */
DataAddress mp_proximity_end[1] = {0}; /* D_L17_001B11A8 */

/* Played at the object position when available. */
DataAddress mp_proximity_sound[1] = {0}; /* D_L17_001B11AC */

/* Start of the object range scanned for turret targets. */
DataAddress mp_turret_targets[1] = {0}; /* D_L17_001B11BC */

/* Exclusive end of the turret target scan. */
DataAddress mp_turret_targets_end[1] = {0}; /* D_L17_001B11C0 */

/* Incremented before dividing the activation delay and then wrapped. */
u32 hover_mine_activation_counter[1] = {0}; /* D_L17_001B11C4 */

/* Resolved during setup and played on a turret state change. */
DataAddress mp_turret_state_sound[1] = {0}; /* D_L17_001B11C8 */

/* First object range cached by multiplayer base setup. */
DataAddress mp_base_first_range[1] = {0}; /* D_L17_001B11F4 */

/* Exclusive end computed from the first record count. */
DataAddress mp_base_first_range_end[1] = {0}; /* D_L17_001B11F8 */

char D_L17_001C64B5[131] = {
#include "data_inc/D_L17_001C64B5.inc"
};

/* Announced to both players after tether placement for blue. */
char mp_blue_placement_message[17] = {
#include "data_inc/D_L17_001C6C80.inc"
};

u8 D_L17_001C6C91[7] = {0}; /* D_L17_001C6C91 */

/* Announced to both players after tether placement for red. */
char mp_red_placement_message[16] = {
#include "data_inc/D_L17_001C6C98.inc"
};

/* Sent to the matching player when the attraction hint is enabled. */
char mp_attract_mines_hint[19] = {
#include "data_inc/D_L17_001C6CA8.inc"
};

u8 D_L17_001C6CBB[5] = {0}; /* D_L17_001C6CBB */

/* Sent to the matching player when the base hint is enabled. */
char mp_place_on_base_hint[19] = {
#include "data_inc/D_L17_001C6CC0.inc"
};

u8 D_L17_001C6CD3[5] = {0}; /* D_L17_001C6CD3 */

/* Sent when the other object belongs to the recorded owner. */
char mp_avoid_mines_hint[17] = {
#include "data_inc/D_L17_001C6E08.inc"
};

u8 D_L17_001C6E19[7] = {0}; /* D_L17_001C6E19 */

/* Controls acceleration and braking during pursuit. */
MotionSpring mp_chase_speed_spring[1] = {
#include "data_inc/D_L17_001C6E20.inc"
};

u32 D_L17_001C6E2C[1] = {0}; /* D_L17_001C6E2C */

/* Controls the approach to the desired chase direction. */
SpringBlock mp_chase_direction_spring[1] = {
#include "data_inc/D_L17_001C6E30.inc"
};

char D_L17_001C6F38[120] = {
#include "data_inc/D_L17_001C6F38.inc"
};

MatchTextPoolBlock D_L17_001C72B6[1] = {
#include "data_inc/D_L17_001C72B6.inc"
};

/* Jump table of a switch in UpdateSumoNinjaMP. */
u32 switch_update_sumo_ninja_mp[20] = {
#include "data_inc/D_L17_001C9E70.inc"
};

/* Jump table of a switch in ChangeCreatureState. */
u32 switch_change_creature_state[22] = {
#include "data_inc/D_L17_001C9EC0.inc"
};

u8 D_L17_001C9F83[5] = {0}; /* D_L17_001C9F83 */

/* Passed with the current path node and goal. */
u32 sumo_ninja_goal_settings[4] = {
#include "data_inc/D_L17_001C9F88.inc"
};

/* Passed to the collision test with the owner and proxy. */
u32 sumo_ninja_proxy_settings[12] = {
#include "data_inc/D_L17_001C9FB8.inc"
};

/* Passed with the target position to the path test. */
u32 sumo_ninja_target_settings[41] = {
#include "data_inc/D_L17_001C9FF4.inc"
};

char D_PAL_L17_0018F680[8] = {
#include "data_inc/D_PAL_L17_0018F680.inc"
};
