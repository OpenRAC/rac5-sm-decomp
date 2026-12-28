/* Head pointer for the opaque object list */
u32 opaque_object_head[1] = {0}; /* D_L01_001F6160 */

/* Head pointer for the transparent object list */
u32 transparent_object_head[1] = {0}; /* D_L01_001F6164 */

/* Flying car setup saves the model count here. */
u32 flying_car_count[3] = {
#include "data_inc/D_L01_002079B0.inc"
};

/* Flying car setup stores the count in the first word. */
u32 alternate_car_count[3] = {
#include "data_inc/D_L01_002079C0.inc"
};

/* First packed key for the initial burst pair. */
u32 mutant_cow_first_key[1] = {
#include "data_inc/D_L01_002087AC.inc"
};

/* Second packed key for the initial burst pair. */
u32 mutant_cow_second_key[1] = {
#include "data_inc/D_L01_002087B0.inc"
};

/* First registered group passed to burst emission. */
s32 mutant_cow_first_group[1] = {
#include "data_inc/D_L01_002087B4.inc"
};

/* Second registered group passed to burst emission. */
s32 mutant_cow_second_group[1] = {
#include "data_inc/D_L01_002087B8.inc"
};

/* Effect handle used with position and forward direction. */
s32 mutant_cow_direction_handle[1] = {
#include "data_inc/D_L01_002087BC.inc"
};

/* First packed key for the alternate burst pair. */
u32 mutant_cow_alt_first_key[1] = {
#include "data_inc/D_L01_00208854.inc"
};

/* Second packed key for the alternate burst pair. */
u32 mutant_cow_alt_second_key[1] = {
#include "data_inc/D_L01_00208858.inc"
};

/* First group of the alternate burst pair. */
s32 mutant_cow_alt_first_group[1] = {
#include "data_inc/D_L01_0020885C.inc"
};

/* Second group of the alternate burst pair. */
s32 mutant_cow_alt_second_group[1] = {
#include "data_inc/D_L01_00208860.inc"
};

/* Alternate handle used with position and direction. */
s32 mutant_cow_alt_direction_handle[1] = {
#include "data_inc/D_L01_00208864.inc"
};

/* Scales the up vector added to the ship position. */
f32 ship_vertical_offset[1] = {
#include "data_inc/D_L01_00208AB4.inc"
};

/* Clank bot setup copies this value into reach. */
f32 clank_bot_initial_reach[1] = {
#include "data_inc/D_L01_0020DAA8.inc"
};

/* Transformed to locate the second rail attack check. */
VectorSlot rail_attack_second_offset[1] = {
#include "data_inc/D_L01_0020E8F8.inc"
};

/* Transformed to locate the first rail attack check. */
VectorSlot rail_attack_first_offset[1] = {
#include "data_inc/D_L01_0020E908.inc"
};

/* Allocation site for entries and their buffer. */
char actor_entries_alloc_source[17] = {
#include "data_inc/D_L01_00210B68.inc"
};

/* Jump table of a switch in SetSwarmActorMode. */
u32 switch_set_swarm_actor_mode[17] = {
#include "data_inc/D_L01_0021B3D0.inc"
};

/* The scout tests the target distance against the leading range. */
u32 scout_attack_tuning[4] = {
#include "data_inc/D_L01_0021B548.inc"
};

/* Jump table of a switch in UpdateEnemyWave. */
u32 switch_update_enemy_wave[5] = {
#include "data_inc/D_L01_00220BB0.inc"
};

/* Jump table of a switch in UpdateExplosiveBee. */
u32 switch_update_explosive_bee[14] = {
#include "data_inc/D_L01_00220DE0.inc"
};

char D_L01_00220E18[24] = {
#include "data_inc/D_L01_00220E18.inc"
};

/* Added to speed for the distance check by level. */
f32 explosive_bee_distance_offsets[8] = {
#include "data_inc/D_L01_00220E30.inc"
};

/* Scale limit selected by bee level. */
f32 explosive_bee_scale_limits[8] = {
#include "data_inc/D_L01_00220E50.inc"
};

/* Resource names follow the settings. */
CarLinks flying_car_link_data_a[1] = {
#include "data_inc/D_L01_002215E0.inc"
};

/* Resource names follow the settings. */
CarLinks flying_car_link_data_b[1] = {
#include "data_inc/D_L01_00221898.inc"
};

/* Resource names follow the settings. */
CarLinks flying_car_link_data_c[1] = {
#include "data_inc/D_L01_00221B38.inc"
};

/* Jump table of a switch in MutantCow_Update. */
u32 switch_mutant_cow_update[7] = {
#include "data_inc/D_L01_00224A40.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_mutant_mad_cow[6] = {
#include "data_inc/D_L01_00224B80.inc"
};

/* First data argument after the player in the sound call. */
ActorSampleSlot actor_setup_first_sample[1] = {
#include "data_inc/D_L01_00225038.inc"
};

/* Second data argument after the player in the sound call. */
ActorSampleSlot actor_setup_second_sample[1] = {0}; /* D_L01_00225048 */

/* Begins with the point transformed during linked actor removal. */
PositionBlock linked_actor_removal_point[1] = {
#include "data_inc/D_L01_002286F0.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_tm_robot_head_b[27] = {
#include "data_inc/D_L01_002287F0.inc"
};

/* Speed and turn settings for robot head movement. */
RobotHeadTuning robot_head_move_tuning[1] = {
#include "data_inc/D_L01_002289C0.inc"
};

/* Offset transformed when starting the robot head. */
VectorSlot robot_head_local_offset[1] = {
#include "data_inc/D_L01_002289F0.inc"
};

/* Four bytes passed by value to path movement. */
u8 robot_head_gait[4] = {
#include "data_inc/D_L01_00228A20.inc"
};

/* Jump table of a switch in TMRobotTorsoB_update. */
u32 switch_tmrobot_torso_b_update[33] = {
#include "data_inc/D_L01_00228B80.inc"
};

/* Time thresholds indexed by movement step. */
f32 robot_torso_step_times[2] = {
#include "data_inc/D_L01_00228DF0.inc"
};

/* Movement and turn springs followed by speed settings. */
RobotTorsoTuning robot_torso_move_tuning[1] = {
#include "data_inc/D_L01_00228E38.inc"
};

/* Animation choices for walking, running, stopping and turning. */
RobotGait robot_torso_gait[1] = {
#include "data_inc/D_L01_00228E78.inc"
};

/* First response parameter indexed by hit strength. */
f32 robot_head_hit_first[4] = {
#include "data_inc/D_L02_0023D580.inc"
};

/* Second response parameter indexed by hit strength. */
f32 robot_head_hit_second[4] = {
#include "data_inc/D_L02_0023D590.inc"
};

/* Starts with a pointer to the current object. */
u32 kalidon_linked_actor_slot[] = {
#include "data_inc/D_L03_0021F828.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_clank_bot_flinger_vehicle[7] = {
#include "data_inc/D_L04_002378D0.inc"
};

/* Jump table of a switch in UpdateEnemyBotFlingerVehicle. */
u32 switch_update_enemy_bot_flinger_vehicle[5] = {
#include "data_inc/D_L04_0023A1B0.inc"
};

/* Stored in the later pointer slot of the flinger defaults. */
u32 flinger_static_last_table[2] = {
#include "data_inc/D_L04_0023A220.inc"
};

/* Stored in the earlier pointer slot of the flinger defaults. */
u32 flinger_static_first_table[12] = {
#include "data_inc/D_L04_0023A228.inc"
};

/* Jump table of a switch in MicroBotSurvival_Update. */
u32 switch_micro_bot_survival_update[7] = {
#include "data_inc/D_L04_0023D320.inc"
};

/* Doubled when initialising the flinger record. */
f32 flinger_static_factor[1] = {
#include "data_inc/D_L04_0023D618.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_smasher_bot[6] = {
#include "data_inc/D_L04_00240770.inc"
};

/* Attack state selects timing offset radius strength and spark count. */
SmasherAttack smasher_attacks[3] = {
#include "data_inc/D_L04_002408A0.inc"
};

/* Passed with the first object during activation. */
u32 smasher_activation_hook[6] = {
#include "data_inc/D_L04_00240900.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_survival_bot[31] = {
#include "data_inc/D_L04_00241500.inc"
};

/* Two rows of movement parameters for the ram torso. */
f32 clank_ram_tuning[22] = {
#include "data_inc/D_L04_002447B8.inc"
};

/* Minimum shape height tested during the third phase. */
f32 saw_torso_height_threshold[1] = {
#include "data_inc/D_L04_00244A40.inc"
};

/* Jump table of a switch in UpdateBustyNurse. */
u32 switch_update_busty_nurse[17] = {
#include "data_inc/D_L06_0020C8E0.inc"
};

/* Vector passed to nearby hit callbacks. */
Vec3 nearby_actor_hit_vector[1] = {
#include "data_inc/D_L10_00220E18.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_explosive_bee_l16[14] = {
#include "data_inc/D_L16_001D3DB0.inc"
};
