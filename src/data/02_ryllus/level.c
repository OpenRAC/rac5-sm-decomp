char D_L02_00203E00[8] = {
#include "data_inc/D_L02_00203E00.inc"
};

/* Texture handle used for the attack target. */
s32 spitter_target_texture[2] = {
#include "data_inc/D_L02_0021C4C4.inc"
};

/* Resolved sound pointer checked before positional playback. */
DataAddress marker_action_sound[1] = {0}; /* D_L02_0021C51C */

/* Sound played when the object breaks into sparks. */
u32 break_sparks_sound[11] = {
#include "data_inc/D_L02_0021C534.inc"
};

/* Initial byte cleared during emitter setup. */
u8 emitter_pending_transform_data[44] = {
#include "data_inc/D_L02_0021C5A0.inc"
};

/* Byte guarding floating camera initialization. */
u8 floating_camera_initialized[1] = {0}; /* D_L02_0021CB0C */

u8 D_L02_0021CB0D[3] = {0}; /* D_L02_0021CB0D */

/* Cached sound pointer read by the camera callback. */
u32 floating_camera_sound[3] = {
#include "data_inc/D_L02_0021CB10.inc"
};

u32 D_L02_0021D5CC[2] = {
#include "data_inc/D_L02_0021D5CC.inc"
};

/* Sound pointer loaded after lookup by the initialization routine. */
AddressBlock8 object_flag_action_sound[1] = {
#include "data_inc/D_L02_0021D5D4.inc"
};

u32 D_L02_0021D5DC[4] = {
#include "data_inc/D_L02_0021D5DC.inc"
};

/* Sound pointer resolved and cached for later playback. */
AddressBlock16 object_event_sound[1] = {
#include "data_inc/D_L02_0021D60C.inc"
};

/* Handle passed with the effect on a breaking hit. */
s32 break_object_effect_handle[1] = {
#include "data_inc/D_L02_0021D62C.inc"
};

u32 D_L02_0021D754[1] = {0}; /* D_L02_0021D754 */

/* Spring settings used to approach the target. */
MoveSpeedData target_approach_speed_spring[1] = {
#include "data_inc/D_L02_002333A0.inc"
};

char D_L02_00233566[122] = {
#include "data_inc/D_L02_00233566.inc"
};

/* Jump table of a switch in UpdateBuryBlossom. */
u32 switch_update_bury_blossom[12] = {
#include "data_inc/D_L02_00233850.inc"
};

/* Jump table of a switch in SetBuryBlossomState. */
u32 switch_set_bury_blossom_state[13] = {
#include "data_inc/D_L02_00233880.inc"
};

u32 D_L02_002338B4[1] = {0}; /* D_L02_002338B4 */

/* Stiffness, damping and velocity limit for turning toward a point. */
MotionSpring target_heading_spring[1] = {
#include "data_inc/D_L02_00233930.inc"
};

u32 D_L02_0023393C[1] = {0}; /* D_L02_0023393C */

/* First parameter block used before clearing the actor update callback. */
BoneTrailSettings bury_blossom_bone_trail_settings[1] = {
#include "data_inc/D_L02_00233940.inc"
};

/* Second parameter block used before clearing the actor update callback. */
BoneSparkSettings bury_blossom_bone_spark_settings[1] = {
#include "data_inc/D_L02_00233970.inc"
};

char D_L02_00233A08[128] = {
#include "data_inc/D_L02_00233A08.inc"
};

/* Settings passed to the newly spawned lobbed object. */
u32 lobbed_object_settings[14] = {
#include "data_inc/D_L02_00233B00.inc"
};

u8 D_L02_00233F6F[1] = {0}; /* D_L02_00233F6F */

/* Partner movement settings include a turn section. */
f32 carrier_follow_settings[12] = {
#include "data_inc/D_L02_00233F70.inc"
};

/* Alternate settings for partner movement. */
u32 carrier_alternate_follow_settings[42] = {
#include "data_inc/D_L02_00233FA0.inc"
};

char D_L02_00234158[120] = {
#include "data_inc/D_L02_00234158.inc"
};

char D_L02_00234287[121] = {
#include "data_inc/D_L02_00234287.inc"
};

char D_L02_002343D0[120] = {
#include "data_inc/D_L02_002343D0.inc"
};

char D_L02_00234756[146] = {
#include "data_inc/D_L02_00234756.inc"
};

u32 D_L02_002348C8[2] = {0}; /* D_L02_002348C8 */

/* Jump table of a switch in SetGroupEnemyState. */
u32 switch_set_group_enemy_state[24] = {
#include "data_inc/D_L02_002348D0.inc"
};

u32 D_L02_00234A3C[1] = {0}; /* D_L02_00234A3C */

/* Parameters passed to the actor effect on a path node. */
TravelSettings path_node_walk_settings[1] = {
#include "data_inc/D_L02_00234A40.inc"
};

/* Movement settings used when updating an actor on a path. */
TravelSettings path_node_alternate_settings[1] = {
#include "data_inc/D_L02_00234A60.inc"
};

/* Alternate parameters used by the path node update. */
TravelSettings path_node_shared_settings[1] = {
#include "data_inc/D_L02_00234A80.inc"
};

/* Table passed with an entry count when falling onto a path. */
s32 path_fall_states[4] = {
#include "data_inc/D_L02_00234AA0.inc"
};

u32 D_L02_00234D14[1] = {0}; /* D_L02_00234D14 */

/* Reset value for each stage entry. */
StageReset stage_slot_resets[6] = {
#include "data_inc/D_L02_00234D18.inc"
};

/* Lower type bound for each stage. */
u32 stage_first_types[6] = {
#include "data_inc/D_L02_00234D30.inc"
};

/* Upper type bound for each stage. */
u32 stage_last_types[40] = {
#include "data_inc/D_L02_00234D48.inc"
};

/* Upper limit for random delay and turn. */
f32 break_spark_random_limit[1] = {
#include "data_inc/D_L02_00234E60.inc"
};

u32 D_L02_00234E64[1] = {0}; /* D_L02_00234E64 */

u8 D_L02_00234E87[1] = {0}; /* D_L02_00234E87 */

/* First creation argument by slot. */
u32 paired_effect_hashes[2] = {
#include "data_inc/D_L02_00234E88.inc"
};

/* First creation key for the broken replacement. */
u32 broken_object_key[1] = {
#include "data_inc/D_L02_00234E90.inc"
};

u32 D_L02_00234E94[1] = {0}; /* D_L02_00234E94 */

/* Second creation argument by slot. */
s32 paired_effect_variants[2] = {
#include "data_inc/D_L02_00234E98.inc"
};

/* Second creation argument for the broken replacement. */
s32 broken_object_variant[32] = {
#include "data_inc/D_L02_00234EA0.inc"
};

char D_L02_00234FBD[123] = {
#include "data_inc/D_L02_00234FBD.inc"
};

char D_L02_002350D5[123] = {
#include "data_inc/D_L02_002350D5.inc"
};

char D_L02_002351ED[123] = {
#include "data_inc/D_L02_002351ED.inc"
};

char D_L02_00235359[143] = {
#include "data_inc/D_L02_00235359.inc"
};

u8 D_L02_0023549F[1] = {0}; /* D_L02_0023549F */

/* Vector passed with a body and transform. */
VectorSlot ryllus_angle_local_point[1] = {0}; /* D_L02_002354A0 */

u16 D_L02_00237022[3] = {0}; /* D_L02_00237022 */

/* Spring driving the projectile length. */
MotionSpring projectile_length_spring[1] = {
#include "data_inc/D_L02_00237028.inc"
};

u32 D_L02_00237034[1] = {0}; /* D_L02_00237034 */

u16 D_L02_0023715E[1] = {0}; /* D_L02_0023715E */

/* Starts with a vector added to the object position. */
KalidonOffsetWithResources projectile_companion_offset[1] = {
#include "data_inc/D_L02_00237160.inc"
};

u32 D_L02_00237C34[1] = {0}; /* D_L02_00237C34 */

/* First pair supplies the texture scale for the glow quad. */
StackGlowData stack_level_uv_scale[1] = {
#include "data_inc/D_L02_00237C38.inc"
};

/* Jump table of a switch in UpdateFloatingCamera. */
u32 switch_update_floating_camera[9] = {
#include "data_inc/D_L02_002386C0.inc"
};

u32 D_L02_002386E4[3] = {0}; /* D_L02_002386E4 */

/* Jump table of a switch in SetGridHazardState. */
u32 switch_set_grid_hazard_state[10] = {
#include "data_inc/D_L02_002386F0.inc"
};

u16 D_L02_00238736[1] = {0}; /* D_L02_00238736 */

/* Settings passed with the direction while following a path. */
u32 path_follower_turn_settings[4] = {
#include "data_inc/D_L02_00238738.inc"
};

/* Camera spring used with a positive target. */
MotionSpring floating_camera_active_spring[1] = {
#include "data_inc/D_L02_00238748.inc"
};

u32 D_L02_00238754[1] = {0}; /* D_L02_00238754 */

/* Camera spring used with a zero target. */
MotionSpring floating_camera_rest_spring[1] = {
#include "data_inc/D_L02_00238758.inc"
};

u32 D_L02_00238764[1] = {0}; /* D_L02_00238764 */

/* Spring driving the remaining path distance toward zero. */
MotionSpring path_pull_spring[1] = {
#include "data_inc/D_L02_00238768.inc"
};

u32 D_L02_00238774[1] = {0}; /* D_L02_00238774 */

/* Configuration shared by camera activation and effect emission. */
u32 floating_camera_effect_config[6] = {
#include "data_inc/D_L02_00238778.inc"
};

u32 D_L02_00238790[1] = {
#include "data_inc/D_L02_00238790.inc"
};

u32 D_L02_00238794[1] = {
#include "data_inc/D_L02_00238794.inc"
};

CameraEffectWithResources floating_camera_effect_points[1] = {
#include "data_inc/D_L02_00238798.inc"
};

/* Repeated resource names. */
char D_L02_0023A1A0[120] = {
#include "data_inc/D_L02_0023A1A0.inc"
};

/* Shown in the start zone or after a short glide. */
char ryllus_glide_help[21] = {
#include "data_inc/D_L02_0023AB48.inc"
};

u8 D_L02_0023AB5D[3] = {0}; /* D_L02_0023AB5D */

/* Shown after repeated soil attempts or a long open interval. */
char ryllus_soil_help[16] = {
#include "data_inc/D_L02_0023AB60.inc"
};

/* Shown on entering the sprout zone. */
char ryllus_sprout_zone_help[18] = {
#include "data_inc/D_L02_0023AB70.inc"
};

u16 D_L02_0023AB82[3] = {0}; /* D_L02_0023AB82 */

/* Shown when the sprout reaches its exploded state. */
char ryllus_sprout_explosion_help[22] = {
#include "data_inc/D_L02_0023AB88.inc"
};

u16 D_L02_0023AB9E[1] = {0}; /* D_L02_0023AB9E */

u8 D_L02_0023ABB1[7] = {0}; /* D_L02_0023ABB1 */

/* Shown after repeated wrench attempts. */
char ryllus_wrench_help[19] = {
#include "data_inc/D_L02_0023ABB8.inc"
};

u8 D_L02_0023ABCB[5] = {0}; /* D_L02_0023ABCB */

/* Shown when the launcher reaches the trigger state. */
char ryllus_launcher_help[20] = {
#include "data_inc/D_L02_0023ABD0.inc"
};

u32 D_L02_0023ABE4[1] = {0}; /* D_L02_0023ABE4 */

/* Shown when the soil counter reaches its threshold. */
char ryllus_soil_repeat_help[21] = {
#include "data_inc/D_L02_0023ABE8.inc"
};

u8 D_L02_0023ABFD[3] = {0}; /* D_L02_0023ABFD */

/* Repeated resource names. */
char D_L02_0023ACDB[125] = {
#include "data_inc/D_L02_0023ACDB.inc"
};

/* Repeated resource names. */
char D_L02_0023AE13[125] = {
#include "data_inc/D_L02_0023AE13.inc"
};

/* Repeated resource names. */
char D_L02_0023B229[127] = {
#include "data_inc/D_L02_0023B229.inc"
};

/* Parameters passed with the linked child during flight. */
u32 linked_effect_update_settings[6] = {
#include "data_inc/D_L02_0023B328.inc"
};

/* Parameters passed with the launch direction. */
u32 linked_effect_launch_settings[6] = {
#include "data_inc/D_L02_0023B340.inc"
};

/* Initial vector used to build the launch direction. */
u32 linked_effect_direction[34] = {
#include "data_inc/D_L02_0023B358.inc"
};

u32 D_L02_0023B63C[1] = {0}; /* D_L02_0023B63C */

/* Update parameters passed with the attached record. */
u32 attached_effect_update_settings[6] = {
#include "data_inc/D_L02_0023B640.inc"
};

/* Parameters passed with the direction on retirement. */
u32 attached_effect_launch_settings[6] = {
#include "data_inc/D_L02_0023B658.inc"
};

/* First vector copied and scaled when retiring the effect. */
u32 attached_effect_direction[38] = {
#include "data_inc/D_L02_0023B670.inc"
};

u16 D_L02_0023C306[1] = {0}; /* D_L02_0023C306 */

/* Profiles selected by object hash and read by profile index. */
MovingPropData moving_prop_profiles[1] = {
#include "data_inc/D_L02_0023C308.inc"
};

/* Repeated resource names. */
char D_L02_0023C439[127] = {
#include "data_inc/D_L02_0023C439.inc"
};

/* Repeated resource names. */
char D_L02_0023C58E[122] = {
#include "data_inc/D_L02_0023C58E.inc"
};

/* Repeated resource names. */
char D_L02_0023C716[130] = {
#include "data_inc/D_L02_0023C716.inc"
};

/* Repeated resource names. */
char D_L02_0023D31E[122] = {
#include "data_inc/D_L02_0023D31E.inc"
};

char D_L02_0023D660[120] = {
#include "data_inc/D_L02_0023D660.inc"
};

/* First of two indexed arguments to the response routine. */
f32 guard_launch_horizontal_speeds[4] = {
#include "data_inc/D_L02_0023D8E8.inc"
};

/* Second of two indexed arguments to the response routine. */
f32 guard_launch_vertical_speeds[4] = {
#include "data_inc/D_L02_0023D8F8.inc"
};

/* Parameters passed during the bounds registration check. */
GuardFollowerSettings guard_player_follow_settings[1] = {
#include "data_inc/D_L02_0023D908.inc"
};

char D_L02_0023D998[128] = {
#include "data_inc/D_L02_0023D998.inc"
};

/* Jump table of a switch in UpdateRazorback. */
u32 switch_update_razorback[24] = {
#include "data_inc/D_L02_0023E480.inc"
};

/* Jump table of a switch in SetEnemyState. */
u32 switch_set_enemy_state_2[25] = {
#include "data_inc/D_L02_0023E4E0.inc"
};

u32 D_L02_0023E544[1] = {0}; /* D_L02_0023E544 */

u16 D_L02_0023E606[1] = {0}; /* D_L02_0023E606 */

/* Spring for turning toward the target. */
MotionSpring razorback_turn_spring[1] = {
#include "data_inc/D_L02_0023E608.inc"
};

u32 D_L02_0023E614[1] = {0}; /* D_L02_0023E614 */

/* Movement settings passed by the guarding actor. */
GuardFollowerSettings guard_path_follow_settings[1] = {
#include "data_inc/D_L02_0023E618.inc"
};

/* Speed and turn springs used during path movement. */
RazorbackTuning razorback_path_tuning[1] = {
#include "data_inc/D_L02_0023E648.inc"
};

/* Alternate movement settings used with the turn spring. */
RazorbackTuning razorback_alternate_tuning[1] = {
#include "data_inc/D_L02_0023E678.inc"
};

/* Joint indices used to position volley shots. */
s32 razorback_volley_joints[4] = {
#include "data_inc/D_L02_0023E6A8.inc"
};

char D_L02_0023E718[128] = {
#include "data_inc/D_L02_0023E718.inc"
};

/* Entries read during skill point activation and updates. */
s32 skill_point_entries[36] = {
#include "data_inc/D_L02_0023F880.inc"
};

u8 D_L02_0023FF8B[5] = {0}; /* D_L02_0023FF8B */

char ryllus_resource_names[120] = {
#include "data_inc/D_L02_0023FF90.inc"
};

char D_L02_00240088[128] = {
#include "data_inc/D_L02_00240088.inc"
};

/* Jump table of a switch in StoneIdolUpdate. */
u32 switch_stone_idol_update[11] = {
#include "data_inc/D_L02_00240180.inc"
};

u32 D_L02_002401AC[1] = {0}; /* D_L02_002401AC */

/* Jump table of a switch in EnterTargetingState. */
u32 switch_enter_targeting_state[12] = {
#include "data_inc/D_L02_002401B0.inc"
};

/* Parameters passed with the idol movement fields. */
u32 stone_idol_move_settings[9] = {
#include "data_inc/D_L02_0024033C.inc"
};

/* Lookup table passed with an entry count of three. */
s32 stone_idol_transform_inputs[4] = {
#include "data_inc/D_L02_00240360.inc"
};

char D_L02_002403A0[120] = {
#include "data_inc/D_L02_002403A0.inc"
};

char D_PAL_L02_00205300[8] = {
#include "data_inc/D_PAL_L02_00205300.inc"
};

u32 D_PAL_L02_00221778[1] = {
#include "data_inc/D_PAL_L02_00221778.inc"
};

char D_PAL_L02_0022177C[124] = {
#include "data_inc/D_PAL_L02_0022177C.inc"
};
