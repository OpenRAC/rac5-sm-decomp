char D_L03_00207800[8] = {
#include "data_inc/D_L03_00207800.inc"
};

/* First sound in the conveyor set, played through the group voice. */
u32 conveyor_moving_sound[1] = {0}; /* D_L03_0021FB04 */

/* Resolved sound used on conveyor restart. */
u32 conveyor_restart_sound[1] = {0}; /* D_L03_0021FB08 */

/* Sound used for positional playback at the machines. */
u32 conveyor_machine_sound[2] = {
#include "data_inc/D_L03_0021FB0C.inc"
};

/* Handle used when allocating immediate vertices. */
u32 timed_shape_draw_handle[2] = {
#include "data_inc/D_L03_0021FCDC.inc"
};

/* Texture passed with position, size and color for each sprite. */
u32 sprite_trail_texture[6] = {
#include "data_inc/D_L03_0021FCE4.inc"
};

/* Parameter block passed with the indexed entry and output buffers. */
ProbeLaunchSettings factory_probe_launch_settings[1] = {
#include "data_inc/D_L03_0021FF38.inc"
};

/* Sound played when the bomb explodes. */
u32 kalidon_bomb_explosion_sound[5] = {
#include "data_inc/D_L03_0022118C.inc"
};

/* Door lookup entries associate a key with a sound handle. */
KalidonDoorData kalidon_door_sounds[1] = {
#include "data_inc/D_L03_002211A0.inc"
};

u32 D_L03_00221214[1] = {0}; /* D_L03_00221214 */

/* Timer assigned by the hook update. */
f32 kalidon_hook_time[1] = {
#include "data_inc/D_L03_002212CC.inc"
};

/* Step used for the moving parts and their final advance. */
f32 kalidon_part_step[1] = {
#include "data_inc/D_L03_002212D0.inc"
};

/* Step used when the object variant is clear. */
f32 kalidon_part_alternate_step[1] = {
#include "data_inc/D_L03_002212D4.inc"
};

/* Height adjustment selected by the low variant bit. */
f32 kalidon_part_height_offsets[2] = {
#include "data_inc/D_L03_002212D8.inc"
};

/* Argument passed to each linked object at the state transition. */
f32 kalidon_part_callback_value[1] = {
#include "data_inc/D_L03_002212E0.inc"
};

/* Threshold below which the active part advances. */
f32 kalidon_part_advance_limit[1] = {
#include "data_inc/D_L03_002212E4.inc"
};

/* Threshold above which the active part descends. */
f32 kalidon_part_lower_limit[1] = {
#include "data_inc/D_L03_002212E8.inc"
};

/* Last part threshold for the state transition. */
f32 kalidon_part_transition_limit[1] = {
#include "data_inc/D_L03_002212EC.inc"
};

/* Threshold for clearing the active flag on a part. */
f32 kalidon_part_disable_limit[1] = {
#include "data_inc/D_L03_002212F0.inc"
};

u32 D_L03_002212F4[1] = {0}; /* D_L03_002212F4 */

/* Target of the hook camera view. */
Vec4 kalidon_hooks_view_target[1] = {
#include "data_inc/D_L03_002212F8.inc"
};

/* Origin of the hook camera view. */
Vec4 kalidon_hooks_view_origin[1] = {
#include "data_inc/D_L03_00221308.inc"
};

/* Beam settings used between the player and the object. */
MagneticBeamConfig magnetic_room_beam_config[1] = {
#include "data_inc/D_L03_00221328.inc"
};

/* Handle used when emitting the burst. */
u32 magnetic_room_burst_handle[1] = {
#include "data_inc/D_L03_0022136C.inc"
};

/* Packed texture argument for the sprite at the burst position. */
u32 magnetic_room_sprite_texture[1] = {
#include "data_inc/D_L03_00221370.inc"
};

/* Starts with elapsed time in seconds, reset by the room update. */
u32 magnetic_room_elapsed[6] = {
#include "data_inc/D_L03_00221374.inc"
};

/* Alternates the initial height adjustment on each successful setup. */
u8 kalidon_part_toggle[1] = {0}; /* D_L03_00221444 */

u8 D_L03_00221445[3] = {0}; /* D_L03_00221445 */

/* Sound started through the primary voice slot. */
u32 oscillating_parts_primary_sound[1] = {0}; /* D_L03_00221448 */

/* Sound started through the secondary voice slot. */
u32 oscillating_parts_secondary_sound[3] = {
#include "data_inc/D_L03_0022144C.inc"
};

/* Halved into the first output field during setup. */
f32 kalidon_reset_first_sample[1] = {
#include "data_inc/D_L03_002214B0.inc"
};

/* Halved into the second output field during setup. */
f32 kalidon_reset_second_sample[1] = {
#include "data_inc/D_L03_002214B4.inc"
};

u32 D_L03_00221CEC[1] = {0}; /* D_L03_00221CEC */

/* Passed to the skill point lookup that fills the result pair. */
s32 kalidon_skill_lookup[4] = {
#include "data_inc/D_L03_00221CF0.inc"
};

/* Repeated resource names. */
char D_L03_00234E52[134] = {
#include "data_inc/D_L03_00234E52.inc"
};

/* Position supplied for machine sound playback. */
Vec3 conveyor_machine_sound_position[1] = {
#include "data_inc/D_L03_00237890.inc"
};

u32 D_L03_0023789C[1] = {0}; /* D_L03_0023789C */

/* Starts with a machine sound position. */
KalidonOffsetWithResources conveyor_junk_machine_sound_position[1] = {
#include "data_inc/D_L03_002378A0.inc"
};

u32 D_L03_00238D68[2] = {0}; /* D_L03_00238D68 */

/* Jump table of a switch in update. */
u32 switch_update_drone01[22] = {
#include "data_inc/D_L03_00238D70.inc"
};

u32 D_L03_00238DC8[2] = {0}; /* D_L03_00238DC8 */

u16 D_L03_00238ECA[3] = {0}; /* D_L03_00238ECA */

/* Successive points used to draw the timed shape. */
Vec3 kalidon_timed_shape_points[10] = {
#include "data_inc/D_L03_00238ED0.inc"
};

/* Flags select the speed used to scale the horizontal hit direction. */
f32 kalidon_hit_horizontal_speeds[4] = {
#include "data_inc/D_L03_00238F48.inc"
};

char D_L03_00239070[120] = {
#include "data_inc/D_L03_00239070.inc"
};

/* First three ranges control throw direction scale and piece size and lifetime. */
PieceLaunchWithResources kalidon_thrown_piece_ranges[1] = {
#include "data_inc/D_L03_00239178.inc"
};

/* Level selects the horizontal speed for the damage response. */
f32 kalidon_damage_horizontal_speeds[4] = {
#include "data_inc/D_L03_00239FA0.inc"
};

/* Level selects the vertical speed for the damage response. */
f32 kalidon_damage_vertical_speeds[4] = {
#include "data_inc/D_L03_00239FB0.inc"
};

char D_L03_00239FF0[120] = {
#include "data_inc/D_L03_00239FF0.inc"
};

/* Piece index selects the identifier passed to the object spawner. */
s32 kalidon_probe_piece_ids[6] = {
#include "data_inc/D_L03_0023A218.inc"
};

/* Piece index selects the matrix key used to place the spawned object. */
s32 kalidon_probe_matrix_keys[6] = {
#include "data_inc/D_L03_0023A230.inc"
};

/* Level selects the horizontal speed for the knockback response. */
f32 kalidon_knockback_horizontal_speeds[4] = {
#include "data_inc/D_L03_0023A248.inc"
};

/* Level selects the vertical speed for the knockback response. */
f32 kalidon_knockback_vertical_speeds[4] = {
#include "data_inc/D_L03_0023A258.inc"
};

/* Stored on the spawned piece for its motion update. */
PieceMotion kalidon_probe_piece_motion[1] = {
#include "data_inc/D_L03_0023A268.inc"
};

char D_L03_0023A2B0[120] = {
#include "data_inc/D_L03_0023A2B0.inc"
};

/* Repeated resource names. */
char D_L03_0023C835[123] = {
#include "data_inc/D_L03_0023C835.inc"
};

/* Repeated resource names. */
char D_L03_0023CAE7[129] = {
#include "data_inc/D_L03_0023CAE7.inc"
};

/* Jump table of a switch in UpdateKalidonDoor. */
u32 switch_update_kalidon_door[6] = {
#include "data_inc/D_L03_0023CBE0.inc"
};

/* Jump table of a switch. */
u32 switch_update_lvl3_hooks[7] = {
#include "data_inc/D_L03_0023D2C0.inc"
};

u32 D_L03_0023D2DC[1] = {0}; /* D_L03_0023D2DC */

/* Repeated resource names. */
char D_L03_0023D40A[126] = {
#include "data_inc/D_L03_0023D40A.inc"
};

/* Message sent to the magnetic room display slot. */
char magnetic_room_message[21] = {
#include "data_inc/D_L03_0023D500.inc"
};

u8 D_L03_0023D515[3] = {0}; /* D_L03_0023D515 */

u8 D_L03_0023D599[7] = {0}; /* D_L03_0023D599 */

/* Magnetic room burst points to these settings. */
MagneticRoomBurstBlock magnetic_room_burst_settings[1] = {
#include "data_inc/D_L03_0023D5A0.inc"
};

/* Repeated resource names. */
char D_L03_0023D6E5[123] = {
#include "data_inc/D_L03_0023D6E5.inc"
};

u8 D_L03_0023D81B[5] = {0}; /* D_L03_0023D81B */

/* Plant adds one of the first two offsets at random. */
PlantParticleOffsets kalidon_plant_particle_offsets[1] = {
#include "data_inc/D_L03_0023D820.inc"
};

/* Fade controls the final opacity and gravity reduces vertical velocity. */
PieceMotion kalidon_shrapnel_motion[1] = {
#include "data_inc/D_L03_0023DE48.inc"
};

/* First three ranges set launch speed and piece size and lifetime. */
PieceLaunchWithResources kalidon_debris_throw_settings[1] = {
#include "data_inc/D_L03_0023DE60.inc"
};

char D_L03_0023E1A0[120] = {
#include "data_inc/D_L03_0023E1A0.inc"
};

char D_L03_0023E518[120] = {
#include "data_inc/D_L03_0023E518.inc"
};

char D_L03_0023E610[120] = {
#include "data_inc/D_L03_0023E610.inc"
};

char kalidon_player_reposition_resource_strings[135] = {
#include "data_inc/D_L03_0023F201.inc"
};

u32 D_L03_0023F3EC[1] = {0}; /* D_L03_0023F3EC */

/* Jump table of a switch in StartBossAction. */
u32 switch_start_boss_action[37] = {
#include "data_inc/D_L03_0023F3F0.inc"
};

u32 D_L03_0023F484[1] = {0}; /* D_L03_0023F484 */

char D_L03_0023F930[120] = {
#include "data_inc/D_L03_0023F930.inc"
};

char D_L03_00240088[128] = {
#include "data_inc/D_L03_00240088.inc"
};

/* Track request passes this address after the animation identifiers. */
BombTrackSettings kalidon_pod_bomb_track_settings[1] = {
#include "data_inc/D_L03_00240610.inc"
};

SpatialSoundStrings kalidon_spatial_sound_resource_strings[1] = {
#include "data_inc/D_L03_002408E2.inc"
};

char D_L03_00243298[128] = {
#include "data_inc/D_L03_00243298.inc"
};

/* Jump table of a switch in SetEnemyState. */
u32 switch_set_enemy_state_3[22] = {
#include "data_inc/D_L03_00243C60.inc"
};

/* Transformed by the projectile basis without adding its position. */
VectorSlot kalidon_projectile_local_vector[1] = {
#include "data_inc/D_L03_00243DE0.inc"
};

char D_L03_00244288[128] = {
#include "data_inc/D_L03_00244288.inc"
};

u32 D_L03_00245AF4[1] = {0}; /* D_L03_00245AF4 */

/* Stage selects the threshold for testing candidate offsets. */
f32 kalidon_probe_stage_times[2] = {
#include "data_inc/D_L03_00245AF8.inc"
};

char D_L03_00245C08[128] = {
#include "data_inc/D_L03_00245C08.inc"
};

char D_PAL_L03_00208D80[8] = {
#include "data_inc/D_PAL_L03_00208D80.inc"
};
