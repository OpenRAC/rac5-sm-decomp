char D_L10_001F8180[8] = {
#include "data_inc/D_L10_001F8180.inc"
};

/* Stream used for the larger tracer with positive pitch. */
s32 quodrona_tracer_core[1] = {
#include "data_inc/D_L10_0020FE74.inc"
};

/* Stream used for the smaller tracer with zero pitch. */
s32 quodrona_tracer_center[1] = {
#include "data_inc/D_L10_0020FE78.inc"
};

/* Stream used twice with opposite pitch angles. */
s32 quodrona_tracer_pair[2] = {
#include "data_inc/D_L10_0020FE7C.inc"
};

/* Level setup stores the handle used by the machine effect. */
s32 int_machine_effect_handle[3] = {
#include "data_inc/D_L10_00210A84.inc"
};

/* Used to emit particles from the platform box. */
s32 collapsing_platform_burst_handle[2] = {
#include "data_inc/D_L10_0021146C.inc"
};

/* Used with the door particle settings. */
u32 crate_door_effect_handle[1] = {
#include "data_inc/D_L10_00211474.inc"
};

/* First word holds the resolved sound checked before playback. */
u32 crate_door_sound[6] = {
#include "data_inc/D_L10_00211478.inc"
};

/* Door activation compares part keys and setup resolves sound keys. */
DoorSoundEntry quodrona_door_kinds[7] = {
#include "data_inc/D_L10_00211490.inc"
};

/* Used to start a burst at each emitter center. */
u32 quodrona_burst_handle[4] = {
#include "data_inc/D_L10_002114E4.inc"
};

/* Passed with the scripted walk along the view path. */
u32 quodrona_walk_settings[3] = {
#include "data_inc/D_L10_002117F8.inc"
};

/* Resolved sound used at the start of a random trail. */
DataAddress quodrona_trail_sound[1] = {0}; /* D_L10_00211814 */

/* Sound record used by the timed blast. */
DataAddress quodrona_blast_sound[1] = {0}; /* D_L10_00211818 */

u32 D_L10_00211964[9] = {
#include "data_inc/D_L10_00211964.inc"
};

/* Set when the replay sequence starts. */
u8 replay_prompt_started[16] = {
#include "data_inc/D_L10_00211A1C.inc"
};

u32 D_L10_00211A44[2] = {0}; /* D_L10_00211A44 */

u8 D_L10_00211CE4[1] = {0}; /* D_L10_00211CE4 */

u8 D_L10_00211CE5[1] = {0}; /* D_L10_00211CE5 */

u16 D_L10_00211CE6[1] = {0}; /* D_L10_00211CE6 */

u32 D_L10_00214350[1] = {
#include "data_inc/D_L10_00214350.inc"
};

char D_L10_00214354[164] = {
#include "data_inc/D_L10_00214354.inc"
};

char D_L10_00225468[128] = {
#include "data_inc/D_L10_00225468.inc"
};

/* Local point transformed before the distance calculation. */
EffectVector quodrona_aim_point[1] = {
#include "data_inc/D_L10_00225C80.inc"
};

u32 D_L10_00228E38[2] = {0}; /* D_L10_00228E38 */

/* Jump table of a switch in ChangeObjectState. */
u32 switch_change_object_state[9] = {
#include "data_inc/D_L10_00228E40.inc"
};

u32 D_L10_00228E64[3] = {0}; /* D_L10_00228E64 */

/* Jump table of a switch in UpdateObjectState. */
u32 switch_update_object_state_2[9] = {
#include "data_inc/D_L10_00228E70.inc"
};

u32 D_L10_00228E94[3] = {0}; /* D_L10_00228E94 */

/* Jump table of a switch in UpdateSteeredObjectMode. */
u32 switch_update_steered_object_mode[9] = {
#include "data_inc/D_L10_00228EA0.inc"
};

u32 D_L10_00228EC4[1] = {0}; /* D_L10_00228EC4 */

/* Passed with turn and turn rate when updating heading. */
f32 quodrona_turn_settings[9] = {
#include "data_inc/D_L10_00228F34.inc"
};

/* First point transformed by the part matrix. */
Vec4 quodrona_probe_origin[1] = {
#include "data_inc/D_L10_00228F58.inc"
};

/* Points transformed in the loop over the part. */
Vec4 quodrona_probe_vectors[6] = {
#include "data_inc/D_L10_00228F68.inc"
};

/* Indexed local points transformed by the part matrix. */
RiderProbePoints quodrona_probe_points[1] = {
#include "data_inc/D_L10_00228FC8.inc"
};

/* Query parameter indexed by the same slot as the point. */
f32 quodrona_probe_parameters[3] = {
#include "data_inc/D_L10_00228FF0.inc"
};

u32 D_L10_00228FFC[1] = {0}; /* D_L10_00228FFC */

/* First impulse parameter indexed by participant. */
f32 quodrona_target_impulse_a[4] = {
#include "data_inc/D_L10_00229000.inc"
};

/* Second impulse parameter indexed by participant. */
f32 quodrona_target_impulse_b[4] = {
#include "data_inc/D_L10_00229010.inc"
};

/* Passed with the color after the hit check. */
u32 quodrona_target_hit_settings[34] = {
#include "data_inc/D_L10_00229020.inc"
};

char D_L10_00229128[128] = {
#include "data_inc/D_L10_00229128.inc"
};

/* Jump table of a switch in ChooseNextBossState. */
u32 switch_choose_next_boss_state[12] = {
#include "data_inc/D_L10_00229260.inc"
};

/* Threshold used to wrap the beam phase. */
u32 swept_beam_phase_limit[8] = {
#include "data_inc/D_L10_00229390.inc"
};

/* First three components copied into the motion sample. */
VectorSlot joint_motion_input[1] = {
#include "data_inc/D_L10_002293B0.inc"
};

/* Stored as the middle of three record pointers. */
u32 quodrona_joint_input_1[8] = {
#include "data_inc/D_L10_002293C0.inc"
};

/* Stored as the last of three record pointers. */
JointInputBlock quodrona_joint_input_2[1] = {
#include "data_inc/D_L10_002293E0.inc"
};

char D_L10_002294F8[120] = {
#include "data_inc/D_L10_002294F8.inc"
};

/* Lookup by key supplies the setup callback and alpha. */
QuodronaSpawnTemplate quodrona_spawn_templates[12] = {
#include "data_inc/D_L10_00229638.inc"
};

char D_L10_002297AC[124] = {
#include "data_inc/D_L10_002297AC.inc"
};

char D_L10_0022A0AE[138] = {
#include "data_inc/D_L10_0022A0AE.inc"
};

/* Combined with a bone transform to place the child. */
Matrix quodrona_child_transform[1] = {
#include "data_inc/D_L10_0022A1B8.inc"
};

/* Virtual table used to initialize the ninth component. */
QuodronaVirtualTable quodrona_ninth_component_vtable[1] = {
#include "data_inc/D_L10_0022A1F8.inc"
};

/* Virtual table used to initialize the eighth component. */
QuodronaVirtualTable quodrona_eighth_component_vtable[1] = {
#include "data_inc/D_L10_0022A238.inc"
};

/* Virtual table used to initialize the seventh component. */
QuodronaVirtualTable quodrona_seventh_component_vtable[1] = {
#include "data_inc/D_L10_0022A278.inc"
};

/* Virtual table used to initialize the sixth component. */
QuodronaVirtualTable quodrona_sixth_component_vtable[1] = {
#include "data_inc/D_L10_0022A2B8.inc"
};

/* Virtual table used to initialize the fifth component. */
QuodronaVirtualTable quodrona_fifth_component_vtable[1] = {
#include "data_inc/D_L10_0022A2F8.inc"
};

/* Virtual table used to initialize the fourth component. */
QuodronaVirtualTable quodrona_fourth_component_vtable[1] = {
#include "data_inc/D_L10_0022A338.inc"
};

/* Virtual table used to initialize the third component. */
QuodronaVirtualTable quodrona_third_component_vtable[1] = {
#include "data_inc/D_L10_0022A378.inc"
};

/* Virtual table used to initialize the second component. */
QuodronaVirtualTable quodrona_second_component_vtable[1] = {
#include "data_inc/D_L10_0022A3B8.inc"
};

/* Virtual table used to initialize the first component. */
QuodronaVirtualTable quodrona_first_component_vtable[1] = {
#include "data_inc/D_L10_0022A3F8.inc"
};

u16 D_L10_0022A446[1] = {0}; /* D_L10_0022A446 */

/* Transformed before updating the rider camera. */
VectorSlot rider_camera_point[1] = {
#include "data_inc/D_L10_0022A448.inc"
};

/* Local point for each bone. */
Vec3 quodrona_bone_offsets[2] = {0}; /* D_L10_0022A458 */

/* Motion profile selected by cursor or segment identifier. */
RiderProfiles quodrona_motion_rows[1] = {
#include "data_inc/D_L10_0022A470.inc"
};

/* First field selects the initial motion profile row. */
RiderCursor quodrona_motion_cursor[1] = {
#include "data_inc/D_L10_0022A4B0.inc"
};

/* Parameter words copied into timed sequence objects. */
s32 quodrona_sequence_params[7] = {0}; /* D_L10_0022A4C8 */

u32 D_L10_0022A4E4[1] = {0}; /* D_L10_0022A4E4 */

/* Pose and rate selected by animation index. */
PoseRateStep quodrona_pose_steps[18] = {
#include "data_inc/D_L10_0022A4E8.inc"
};

/* Keys passed individually to the sound lookup. */
u32 quodrona_sound_keys[12] = {
#include "data_inc/D_L10_0022A5C0.inc"
};

/* Stored in the object context during attachment. */
DataAddress quodrona_context_hooks[6] = {
#include "data_inc/D_L10_0022A5F0.inc"
};

/* Compared with the current value before advancing a stage. */
f32 quodrona_stage_thresholds[4] = {
#include "data_inc/D_L10_0022A608.inc"
};

/* Offset added to the child position. */
VectorSlot quodrona_child_offset[1] = {
#include "data_inc/D_L10_0022A618.inc"
};

/* Local point transformed during a stage change. */
Vec4 quodrona_stage_points[2] = {
#include "data_inc/D_L10_0022A628.inc"
};

/* Passed with the owner and position during a stage change. */
u32 quodrona_stage_query[10] = {
#include "data_inc/D_L10_0022A648.inc"
};

/* Local centers and radii used to test the rider against objects and the level. */
RiderCollisionData rider_collision_spheres[1] = {
#include "data_inc/D_L10_0022A670.inc"
};

char D_L10_0022A7B8[120] = {
#include "data_inc/D_L10_0022A7B8.inc"
};

/* Passed alongside the machine effect handle. */
u32 int_machine_effect_settings[1] = {0}; /* D_L10_0022B6E8 */

/* Supplies the color bits combined with the current alpha. */
u32 int_machine_glow_color[35] = {
#include "data_inc/D_L10_0022B6EC.inc"
};

/* Half extents copied for the platform update. */
Vec3 collapsing_platform_half_size[1] = {
#include "data_inc/D_L10_0022BEA0.inc"
};

u32 D_L10_0022BEAC[1] = {0}; /* D_L10_0022BEAC */

char D_L10_0022BF56[122] = {
#include "data_inc/D_L10_0022BF56.inc"
};

char D_L10_0022C050[120] = {
#include "data_inc/D_L10_0022C050.inc"
};

char D_L10_0022C181[135] = {
#include "data_inc/D_L10_0022C181.inc"
};

/* Jump table of a switch. */
u32 switch_update_level10_door[8] = {
#include "data_inc/D_L10_0022C280.inc"
};

char D_L10_0022C588[128] = {
#include "data_inc/D_L10_0022C588.inc"
};

u32 D_L10_0022C688[2] = {0}; /* D_L10_0022C688 */

/* Jump table of a switch in UpdateStreetLight. */
u32 switch_update_street_light[6] = {
#include "data_inc/D_L10_0022C690.inc"
};

/* Transformed before and after moving the street light. */
VectorSlot street_light_local_point[1] = {
#include "data_inc/D_L10_0022C6D8.inc"
};

/* Scaled by the growth factor during activation. */
Vec3 street_light_scale_basis[1] = {
#include "data_inc/D_L10_0022C6E8.inc"
};

u32 D_L10_0022C6F4[1] = {0}; /* D_L10_0022C6F4 */

/* Burst parameters shared by the emitter centers. */
QuodronaBurst quodrona_burst_settings[1] = {
#include "data_inc/D_L10_0022C6F8.inc"
};

/* Rotates a copy of the emitter transform. */
u32 quodrona_burst_rotation[36] = {
#include "data_inc/D_L10_0022C718.inc"
};

/* Jump table of a switch. */
u32 switch_update_lvl10_floor_tile[6] = {
#include "data_inc/D_L10_0022CC30.inc"
};

/* Offset added to the first output point. */
VectorSlot lvl10_floor_tile_point_offset_0[1] = {
#include "data_inc/D_L10_0022CC78.inc"
};

/* Offset added to the second output point. */
VectorSlot lvl10_floor_tile_point_offset_1[1] = {
#include "data_inc/D_L10_0022CC88.inc"
};

/* Multiplies the cosine of each phase. */
Vec2 floor_tile_angle_scale[1] = {
#include "data_inc/D_L10_0022CC98.inc"
};

/* Added to the tile phases on update. */
Vec2 floor_tile_phase_step[1] = {
#include "data_inc/D_L10_0022CCA0.inc"
};

/* Passed with the tile size to the receiver test. */
VectorSlot floor_tile_test_point[1] = {0}; /* D_L10_0022CCA8 */

/* Scaled to obtain the current tile size. */
VectorBlock floor_tile_base_size[1] = {
#include "data_inc/D_L10_0022CCB8.inc"
};

char D_L10_0022D67E[122] = {
#include "data_inc/D_L10_0022D67E.inc"
};

u32 D_L10_0022DBDC[1] = {0}; /* D_L10_0022DBDC */

/* Jump table of a switch in CheckStateEnd. */
u32 switch_check_state_end[22] = {
#include "data_inc/D_L10_0022DBE0.inc"
};

u32 D_L10_0022DC38[2] = {0}; /* D_L10_0022DC38 */

u32 D_L10_0022DCB4[1] = {0}; /* D_L10_0022DCB4 */

/* Default weighted choices ending at a negative weight. */
QuodronaChoice quodrona_default_choices[3] = {
#include "data_inc/D_L10_0022DCB8.inc"
};

/* Alternate weighted choices selected by the linked kind. */
QuodronaChoice quodrona_alternate_choices[4] = {
#include "data_inc/D_L10_0022DCD0.inc"
};

char D_L10_0022DF08[128] = {
#include "data_inc/D_L10_0022DF08.inc"
};

/* Jump table of a switch in SetBossState. */
u32 switch_set_boss_state_2[7] = {
#include "data_inc/D_L10_0022E000.inc"
};

u32 D_L10_0022E01C[1] = {0}; /* D_L10_0022E01C */

u32 D_L10_0022E0DC[1] = {0}; /* D_L10_0022E0DC */

/* Controls horizontal approach along the path. */
MotionSpring view_path_direction_spring[1] = {
#include "data_inc/D_L10_0022E0E0.inc"
};

u32 D_L10_0022E0EC[1] = {0}; /* D_L10_0022E0EC */

u32 D_L10_0022E258[2] = {0}; /* D_L10_0022E258 */

/* Jump table of a switch in CheckStateEndByDistance. */
u32 switch_check_state_end_by_distance[13] = {
#include "data_inc/D_L10_0022E260.inc"
};

u32 D_L10_0022E294[3] = {0}; /* D_L10_0022E294 */

/* Used to initialize the random trail slot. */
u32 quodrona_trail_slot_settings[8] = {
#include "data_inc/D_L10_0022E5A0.inc"
};

/* Passed with the effect handle at setup. */
QuodronaTrailInput quodrona_trail_setup_input[1] = {
#include "data_inc/D_L10_0022E5C0.inc"
};

char D_L10_0022E6D8[120] = {
#include "data_inc/D_L10_0022E6D8.inc"
};

u32 D_L10_0022F33C[1] = {0}; /* D_L10_0022F33C */

/* Jump table of a switch in EnterActorState. */
u32 switch_enter_actor_state[22] = {
#include "data_inc/D_L10_0022F340.inc"
};

u32 D_L10_0022F614[3] = {0}; /* D_L10_0022F614 */

/* Jump table of a switch in SetGroupEnemyState. */
u32 switch_set_group_enemy_state_5[24] = {
#include "data_inc/D_L10_0022F620.inc"
};

char D_L10_0022FAA8[120] = {
#include "data_inc/D_L10_0022FAA8.inc"
};

char D_L10_0022FBC3[141] = {
#include "data_inc/D_L10_0022FBC3.inc"
};

/* Effect settings include the duration. */
QuodronaEffectData quodrona_factory_effect_settings[1] = {
#include "data_inc/D_L10_00230FC0.inc"
};

char D_L10_002311CE[122] = {
#include "data_inc/D_L10_002311CE.inc"
};

u32 D_L10_0023293C[1] = {0}; /* D_L10_0023293C */

/* Jump table of a switch in SetObjectState. */
u32 switch_set_object_state_2[8] = {
#include "data_inc/D_L10_00232940.inc"
};

/* Attack settings passed to the hitbox test. */
QuodronaAttackData quodrona_sweep_attack_preset[1] = {
#include "data_inc/D_L10_00233530.inc"
};

/* Reward scaling uses limits and factors in order. */
QuodronaRewardData quodrona_reward_steps[1] = {
#include "data_inc/D_L10_00234040.inc"
};

/* Blend argument used for standing animations and state entry. */
f32 quodrona_state_animation_blend[1] = {
#include "data_inc/D_L10_00234298.inc"
};

/* Bone index used to place the linked actor. */
s32 quodrona_linked_bone[1] = {
#include "data_inc/D_L10_0023429C.inc"
};

/* Jump table of a switch in SetPathActorState. */
u32 switch_set_path_actor_state[17] = {
#include "data_inc/D_L10_002342A0.inc"
};

u32 D_L10_002342E4[1] = {0}; /* D_L10_002342E4 */

/* Local point transformed by the carrier. */
VectorSlot path_actor_carrier_offset[1] = {
#include "data_inc/D_L10_002342E8.inc"
};

/* Passed with fields of the object during its update. */
VectorSlot path_actor_refresh_point[1] = {
#include "data_inc/D_L10_002342F8.inc"
};

/* Used both for death animation settings and for packed color. */
MotionBytes path_actor_death[1] = {
#include "data_inc/D_L10_00234308.inc"
};

u32 D_L10_0023430C[1] = {0}; /* D_L10_0023430C */

/* Passed to the collision proxy update with the owner and object. */
u32 path_actor_motion_settings[12] = {
#include "data_inc/D_L10_00234310.inc"
};

/* Used by the path actor update until death. */
u32 path_actor_final_motion[72] = {
#include "data_inc/D_L10_00234340.inc"
};

char D_PAL_L10_001F9680[8] = {
#include "data_inc/D_PAL_L10_001F9680.inc"
};
