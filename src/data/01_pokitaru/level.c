char D_L01_001EF180[8] = {
#include "data_inc/D_L01_001EF180.inc"
};

u32 D_L01_00207A54[1] = {0}; /* D_L01_00207A54 */

u32 D_L01_002085AC[2] = {
#include "data_inc/D_L01_002085AC.inc"
};

/* Base grid spacing before applying the model scale. */
f32 scenery_cell_size[1] = {
#include "data_inc/D_L01_00208F7C.inc"
};

/* Horizontal scale also used to compute grid spacing. */
f32 scenery_model_scale[1] = {
#include "data_inc/D_L01_00208F80.inc"
};

/* Accumulated time used to oscillate vertical scale. */
f32 scenery_scale_time[1] = {0}; /* D_L01_00208F84 */

char D_L01_0021DD48[120] = {
#include "data_inc/D_L01_0021DD48.inc"
};

u8 D_L01_0021DF43[5] = {0}; /* D_L01_0021DF43 */

/* Smooths the butterfly heading toward its direction. */
PaddedSpring butterfly_turn_spring[1] = {
#include "data_inc/D_L01_0021DF48.inc"
};

/* Smooths the flutter offset. */
PaddedSpring butterfly_flutter_spring[1] = {
#include "data_inc/D_L01_0021DF58.inc"
};

/* Resource names follow the settings. */
SpringNames butterfly_rate_spring[1] = {
#include "data_inc/D_L01_0021DF68.inc"
};

/* Components scale the guard axes along its path. */
Vec4 guard_path_offset[1] = {
#include "data_inc/D_L01_0021E9F8.inc"
};

/* Transformed relative to the hand when placing the held object. */
Vec4 held_object_hand_offset[1] = {
#include "data_inc/D_L01_0021EA08.inc"
};

char D_L01_0021EAB0[120] = {
#include "data_inc/D_L01_0021EAB0.inc"
};

u8 D_L01_0021EC3F[1] = {0}; /* D_L01_0021EC3F */

/* Resource names follow the settings. */
EffectVector slot_basis_vector[1] = {
#include "data_inc/D_L01_0021EC40.inc"
};

/* Repeated resource names. */
ResourceNamesAfter12 D_L01_0021FF74[1] = {
#include "data_inc/D_L01_0021FF74.inc"
};

/* Jump table of a switch. */
u32 switch_update_level1_boat[7] = {
#include "data_inc/D_L01_00222C70.inc"
};

u32 D_L01_00222C8C[1] = {0}; /* D_L01_00222C8C */

u8 D_L01_00222D2F[1] = {0}; /* D_L01_00222D2F */

/* Components scale the attachment axes on the boat. */
VectorSlot boat_attachment_scales[1] = {
#include "data_inc/D_L01_00222D30.inc"
};

/* Smooths boat speed toward the requested speed. */
MotionSpring boat_speed_spring[1] = {
#include "data_inc/D_L01_00222D40.inc"
};

u32 D_L01_00222D4C[1] = {0}; /* D_L01_00222D4C */

/* Resource names follow the settings. */
SpringNames boat_heading_spring[1] = {
#include "data_inc/D_L01_00222D50.inc"
};

/* Repeated resource names. */
ResourceNamesAfter3 D_L01_00222F1D[1] = {
#include "data_inc/D_L01_00222F1D.inc"
};

u8 D_L01_0022304F[1] = {0}; /* D_L01_0022304F */

/* The leading spring smooths the door speed. */
SpringBlock door_target_speed_spring[1] = {
#include "data_inc/D_L01_00223050.inc"
};

/* Repeated hint shown while the pause flag is temporarily clear. */
char pokitaru_periodic_hint[14] = {
#include "data_inc/D_L01_00223158.inc"
};

u16 D_L01_00223166[1] = {0}; /* D_L01_00223166 */

/* Shown once when the idle timer reaches its limit. */
char pokitaru_idle_hint[18] = {
#include "data_inc/D_L01_00223168.inc"
};

u16 D_L01_0022317A[3] = {0}; /* D_L01_0022317A */

/* Shown on selected entries into the first help zone. */
char pokitaru_first_zone_hint[16] = {
#include "data_inc/D_L01_00223180.inc"
};

/* Shown after repeated door interactions. */
char pokitaru_door_hint[17] = {
#include "data_inc/D_L01_00223190.inc"
};

u8 D_L01_002231A1[7] = {0}; /* D_L01_002231A1 */

/* Shown on selected entries into the second help zone. */
char pokitaru_second_zone_hint[16] = {
#include "data_inc/D_L01_002231A8.inc"
};

/* Help shown on zone entry or when the zone timer expires. */
char pokitaru_timed_zone_help[19] = {
#include "data_inc/D_L01_002231B8.inc"
};

u8 D_L01_002231CB[5] = {0}; /* D_L01_002231CB */

/* Help shown in the zone before the weapon has been seen. */
char pokitaru_weapon_zone_help[19] = {
#include "data_inc/D_L01_002231D0.inc"
};

u8 D_L01_002231E3[5] = {0}; /* D_L01_002231E3 */

/* Help gated by the zone visit counter. */
char pokitaru_help_9[19] = {
#include "data_inc/D_L01_002231E8.inc"
};

u8 D_L01_002231FB[5] = {0}; /* D_L01_002231FB */

/* Help shown after repeated zone entries. */
char pokitaru_help_10[13] = {
#include "data_inc/D_L01_00223200.inc"
};

u8 D_L01_0022320D[3] = {0}; /* D_L01_0022320D */

char D_L01_00223318[120] = {
#include "data_inc/D_L01_00223318.inc"
};

char D_L01_00223450[120] = {
#include "data_inc/D_L01_00223450.inc"
};

u32 D_L01_00223AA4[1] = {0}; /* D_L01_00223AA4 */

/* Point transformed by the object matrix during the camera update. */
LunaCameraData luna_camera_local_point[1] = {
#include "data_inc/D_L01_00223AA8.inc"
};

u32 D_L01_00223CE8[2] = {0}; /* D_L01_00223CE8 */

/* Jump table of a switch in LunaNPC_Update. */
u32 switch_luna_npc_update[17] = {
#include "data_inc/D_L01_00223CF0.inc"
};

u32 D_L01_00223D34[3] = {0}; /* D_L01_00223D34 */

/* Movement parameters used during Luna's jump. */
f32 luna_jump_settings[5] = {
#include "data_inc/D_L01_00223E3C.inc"
};

/* Joint selected for each exhaust transform. */
s32 twin_exhaust_joints[2] = {
#include "data_inc/D_L01_00223E50.inc"
};

/* Emitter count sets the spacing between the exhaust groups. */
TwinExhaustData twin_exhaust_config[1] = {
#include "data_inc/D_L01_00223E58.inc"
};

char D_L01_00223FC1[127] = {
#include "data_inc/D_L01_00223FC1.inc"
};

/* Jump table of a switch in PathAnimal_Update. */
u32 switch_path_animal_update[5] = {
#include "data_inc/D_L01_00224DF0.inc"
};

u32 D_L01_00224E04[1] = {0}; /* D_L01_00224E04 */

u8 D_L01_00224E31[7] = {0}; /* D_L01_00224E31 */

/* Turn settings passed with the path animal direction. */
f32 path_animal_turn_settings[4] = {
#include "data_inc/D_L01_00224E38.inc"
};

char D_L01_0022659F[121] = {
#include "data_inc/D_L01_0022659F.inc"
};

u8 D_L01_0022900B[5] = {0}; /* D_L01_0022900B */

/* Passed with the object and path to the waypoint routine. */
WaypointData waypoint_follower_settings[1] = {
#include "data_inc/D_L01_00229010.inc"
};

/* Jump table of a switch in SetCreatureState. */
u32 switch_set_creature_state[16] = {
#include "data_inc/D_L01_00229440.inc"
};

/* First motion parameter indexed by damage reaction. */
f32 group_damage_motion_first[4] = {
#include "data_inc/D_L01_00229540.inc"
};

/* Second motion parameter indexed by damage reaction. */
f32 group_damage_motion_second[4] = {
#include "data_inc/D_L01_00229550.inc"
};

/* Vector passed with the burst position and kind. */
VectorSlot particle_burst_vector[1] = {
#include "data_inc/D_L01_002295B0.inc"
};

char D_L01_00229628[128] = {
#include "data_inc/D_L01_00229628.inc"
};

/* Vector rotated into the local buffer. */
VectorSlot thrown_piece_local_direction[1] = {
#include "data_inc/D_L01_00229738.inc"
};

/* Flight settings include a lifetime threshold. */
f32 fragment_flight_settings[6] = {
#include "data_inc/D_L01_00229758.inc"
};

/* Flight parameters passed with the rotated direction. */
DebrisLaunch thrown_piece_launch_ranges[1] = {
#include "data_inc/D_L01_00229788.inc"
};

char D_L01_00229D88[8] = {
#include "data_inc/D_L01_00229D88.inc"
};

/* First vector copied when drawing the model field. */
Vec3 model_field_first_vector[1] = {
#include "data_inc/D_L01_00229D90.inc"
};

u32 D_L01_00229D9C[1] = {0}; /* D_L01_00229D9C */

/* Second vector copied when drawing the model field. */
Vec3 model_field_second_vector[1] = {
#include "data_inc/D_L01_00229DA0.inc"
};

u32 D_L01_00229DAC[1] = {0}; /* D_L01_00229DAC */

/* Third vector copied when drawing the model field. */
Vec3 model_field_third_vector[1] = {
#include "data_inc/D_L01_00229DB0.inc"
};

u32 D_L01_00229DBC[1] = {0}; /* D_L01_00229DBC */

char D_PAL_L01_001F0600[8] = {
#include "data_inc/D_PAL_L01_001F0600.inc"
};

DataAddress pal_level01_boat_switch[7] = {
#include "data_inc/D_PAL_L01_00224090.inc"
};

u32 D_PAL_L01_002240AC[1] = {0}; /* D_PAL_L01_002240AC */

u8 D_PAL_L01_0022462D[3] = {0}; /* D_PAL_L01_0022462D */

/* Message passed to the tutorial display routine for a zone containing the player. */
char pal_tutorial_zone_message[12] = {
#include "data_inc/D_PAL_L01_00224630.inc"
};

u32 D_PAL_L01_0022463C[1] = {0}; /* D_PAL_L01_0022463C */
