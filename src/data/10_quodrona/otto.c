u32 D_L10_002117DC[1] = {0}; /* D_L10_002117DC */

/* Row pointers indexed by pattern and then by step. */
DataAddress otto_pattern_rows[1] = {
#include "data_inc/D_L10_002117E0.inc"
};

u32 D_L10_002117E4[1] = {
#include "data_inc/D_L10_002117E4.inc"
};

u32 D_L10_002117E8[1] = {
#include "data_inc/D_L10_002117E8.inc"
};

/* Shared by the ribbons between the paired points. */
s32 otto_ribbon_handle[3] = {
#include "data_inc/D_L10_002117EC.inc"
};

/* First slot supplies the handle for bomb bolt trails. */
u32 psychic_bomb_bolt_handle[2] = {
#include "data_inc/D_L10_0021192C.inc"
};

/* First slot supplies the effect transform handle. */
u32 psychic_effect_handle[3] = {
#include "data_inc/D_L10_00211934.inc"
};

/* Raised and capped while the hands update. */
u32 psychic_hands_glow_level[8] = {
#include "data_inc/D_L10_00211940.inc"
};

u32 D_L10_00211960[1] = {
#include "data_inc/D_L10_00211960.inc"
};

u32 D_L10_0022DB18[2] = {0}; /* D_L10_0022DB18 */

/* Jump table of a switch in SetOttoState. */
u32 switch_set_otto_state[47] = {
#include "data_inc/D_L10_0022DB20.inc"
};

/* Jump table of a switch in UpdatePsychicBoss. */
u32 switch_update_psychic_boss[29] = {
#include "data_inc/D_L10_0022DC40.inc"
};

u8 D_L10_0022DD2B[5] = {0}; /* D_L10_0022DD2B */

/* Used as the divisor for the remaining health fraction. */
f32 otto_health_scale[2] = {
#include "data_inc/D_L10_0022DD30.inc"
};

/* Supplies the shield value and its display scale. */
f32 otto_shield_strength[2] = {
#include "data_inc/D_L10_0022DD38.inc"
};

/* Passed when starting the scaled effect. */
u32 otto_effect_settings[4] = {
#include "data_inc/D_L10_0022DD40.inc"
};

/* Passed after setting the horizontal path goal. */
OttoSteering otto_goal_steering[1] = {
#include "data_inc/D_L10_0022DD50.inc"
};

/* Supplies turn tuning during attacks and movement. */
OttoSteering otto_turn_steering[1] = {
#include "data_inc/D_L10_0022DD80.inc"
};

/* Used after setting the alternate path goal. */
OttoSteering otto_alternate_steering[1] = {
#include "data_inc/D_L10_0022DDB0.inc"
};

/* Vertical offset added to the base height by index. */
Vec3 otto_position_offsets[2] = {
#include "data_inc/D_L10_0022DDE0.inc"
};

s8 otto_pattern_row_0[8] = {
#include "data_inc/D_L10_0022DDF8.inc"
};

s8 otto_pattern_row_1[8] = {
#include "data_inc/D_L10_0022DE00.inc"
};

s8 otto_pattern_row_2[8] = {
#include "data_inc/D_L10_0022DE08.inc"
};

/* Offset for each ribbon endpoint. */
Vec3 otto_ribbon_offsets[2] = {0}; /* D_L10_0022DE10 */

/* Shared settings for the pair of ribbons. */
u32 otto_ribbon_settings[8] = {
#include "data_inc/D_L10_0022DE28.inc"
};

/* Transformed into the matrix position. */
Vec3 otto_local_offset[1] = {
#include "data_inc/D_L10_0022DE48.inc"
};

u32 D_L10_0022DE54[1] = {0}; /* D_L10_0022DE54 */

/* Local point transformed by a bone matrix. */
VectorSlot otto_pose_sample_point[1] = {
#include "data_inc/D_L10_0022DE58.inc"
};

/* Keys resolved by level setup. */
s32 otto_resource_keys[16] = {
#include "data_inc/D_L10_0022DE68.inc"
};

/* Transformed by the bone matrix before copying to object state. */
Vec4 otto_chase_pose_vector[1] = {
#include "data_inc/D_L10_0022E0F0.inc"
};

/* Jump table of a switch in SetGiantState. */
u32 switch_set_giant_state[14] = {
#include "data_inc/D_L10_0022E220.inc"
};

/* Jump table of a switch in UpdateGiantMovement. */
u32 switch_update_giant_movement[12] = {
#include "data_inc/D_L10_0022E2A0.inc"
};

u16 D_L10_0022E2F6[1] = {0}; /* D_L10_0022E2F6 */

/* Muzzle offsets for the first hand transform. */
Vec3 giant_otto_first_muzzles[6] = {
#include "data_inc/D_L10_0022E2F8.inc"
};

/* Muzzle offsets for the second hand transform. */
Vec3 giant_otto_second_muzzles[6] = {
#include "data_inc/D_L10_0022E340.inc"
};

/* Passed with the steering state during movement. */
f32 giant_otto_path_settings[12] = {
#include "data_inc/D_L10_0022E388.inc"
};

/* Used with the actor position and heading. */
f32 giant_otto_heading_settings[3] = {
#include "data_inc/D_L10_0022E3B8.inc"
};

/* Passed when turning toward the player. */
u32 giant_otto_player_turn[9] = {
#include "data_inc/D_L10_0022E3C4.inc"
};

/* Passed with the object position during movement. */
GiantWalkerTuning giant_otto_walker_tuning[1] = {
#include "data_inc/D_L10_0022E3E8.inc"
};

/* Used with the push direction and turn rates. */
f32 giant_otto_push_turn[4] = {
#include "data_inc/D_L10_0022E418.inc"
};

/* Hit callback argument selected at runtime. */
f32 psychic_bomb_hit_amounts[2] = {
#include "data_inc/D_L10_0022ED40.inc"
};

/* Used for both groups of bomb bolts. */
QuodronaTrailData psychic_bomb_trail_settings[1] = {
#include "data_inc/D_L10_0022ED48.inc"
};

/* Default offset from the player to the collision center. */
VectorSlot psychic_girder_center_offset[1] = {
#include "data_inc/D_L10_0022EE58.inc"
};

/* Alternate player mode offset for the collision center. */
VectorSlot psychic_girder_alternate_offset[1] = {
#include "data_inc/D_L10_0022EE68.inc"
};

/* Damage selected when the girder hits. */
f32 psychic_girder_damage[2] = {
#include "data_inc/D_L10_0022EE78.inc"
};

/* Passed with the effect handle at initialization. */
u32 psychic_transform_preset[42] = {
#include "data_inc/D_L10_0022EE80.inc"
};

/* Jump table of a switch in UpdatePsychicHands. */
u32 switch_update_psychic_hands[5] = {
#include "data_inc/D_L10_0022EFA0.inc"
};

u32 D_L10_0022EFB4[1] = {0}; /* D_L10_0022EFB4 */

/* Transformed by the hand matrix to find the hit center. */
Vec3 psychic_hand_local_point[1] = {
#include "data_inc/D_L10_0022EFB8.inc"
};

u32 D_L10_0022EFC4[1] = {0}; /* D_L10_0022EFC4 */

/* Hit callback argument selected at runtime. */
f32 psychic_hand_hit_amounts[2] = {
#include "data_inc/D_L10_0022EFC8.inc"
};

/* Damage passed to the target callback. */
f32 psychic_hand_damage[2] = {
#include "data_inc/D_L10_0022EFD0.inc"
};

/* Settings used to spawn the hand effect at the raised position. */
u32 psychic_hands_matrix_settings[8] = {
#include "data_inc/D_L10_0022EFD8.inc"
};

u32 D_L10_0022EFF8[36] = {
#include "data_inc/D_L10_0022EFF8.inc"
};
