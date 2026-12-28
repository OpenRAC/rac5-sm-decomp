/* Three arena prize records each contain a reward and a flag. */
ArenaPrizeTable metalis_arena_prizes[1] = {
#include "data_inc/D_L04_002205C0.inc"
};

/* The selected arena index chooses a row pointer. */
DataAddress metalis_arena_row_pointers[3] = {
#include "data_inc/D_L04_002208D0.inc"
};

/* First word holds the active arena object and is cleared on release. */
u32 metalis_arena_controller[] = {
#include "data_inc/D_L04_002208DC.inc"
};

AddressBlock16 metalis_derby_health_crate_pool[1] = {
#include "data_inc/D_L04_00220D8C.inc"
};

/* Incremented on activation and masked for a four way selection. */
u32 metalis_activation_count[1] = {0}; /* D_L04_00220D9C */

/* First word caches a global sound used by the movement handler. */
AddressBlock16 metalis_derby_pickup_sound[1] = {
#include "data_inc/D_L04_00220DA0.inc"
};

/* First colour registration receives this table immediately after the colour pointers. */
Vec4 metalis_derby_health_effect_origin[1] = {
#include "data_inc/D_L04_00220DB0.inc"
};

/* Second colour registration uses this table in its last field. */
Vec4 metalis_derby_health_effect_velocities[5] = {
#include "data_inc/D_L04_00220DC0.inc"
};

Vec3 metalis_derby_health_particle_positions[5] = {
#include "data_inc/D_L04_00220E10.inc"
};

/* First word holds the sound played by the timed effect. */
AddressBlock40 metalis_derby_health_pickup_sound[1] = {
#include "data_inc/D_L04_00220E4C.inc"
};

FlyingCarCountStorage metalis_flying_car_count[1] = {
#include "data_inc/D_L04_002211E0.inc"
};

/* Activation patches the packed index in this word. */
u32 metalis_activation_flags[1] = {
#include "data_inc/D_L04_00221E14.inc"
};

AddressBlock12 metalis_thrown_object_sound[1] = {
#include "data_inc/D_L04_00221E18.inc"
};

u32 metalis_survival_cursor_sound[] = {
#include "data_inc/D_L04_00221E24.inc"
};

AddressBlock8 metalis_flinger_group_context[1] = {
#include "data_inc/D_L04_00221E2C.inc"
};

/* Sound lookup result passed to positional playback. */
DataAddress metalis_toss_bomb_sound[1] = {0}; /* D_L04_00221E34 */

/* First word receives a packed index before drawing. */
u32 metalis_toss_bomb_texture[3] = {
#include "data_inc/D_L04_00221E38.inc"
};

/* Goal playback uses the first word with the voice slot. */
AddressBlock8 metalis_toss_goal_sound[1] = {
#include "data_inc/D_L04_00221E44.inc"
};

AddressBlock8 metalis_bouncer_sound[1] = {
#include "data_inc/D_L04_00221FF4.inc"
};

/* First word stores a handle passed to an effect helper. */
s32 metalis_vent_effect_handle[7] = {
#include "data_inc/D_L04_00222014.inc"
};

u32 metalis_shield_effect_handle[] = {
#include "data_inc/D_L04_0022231C.inc"
};

SmasherInitFlag metalis_smasher_initialized[1] = {
#include "data_inc/D_L04_00222454.inc"
};

u32 D_L04_002225C0[1] = {
#include "data_inc/D_L04_002225C0.inc"
};

SurvivalLinkedSettings metalis_survival_bot_preset_fields[1] = {
#include "data_inc/D_L04_002225C4.inc"
};

/* First word receives a texture index for the joint light. */
u32 metalis_survival_light_texture[3] = {
#include "data_inc/D_L04_002225D8.inc"
};

/* First word supplies packed drawing flags at both endpoints. */
u32 metalis_survival_port_texture[2] = {
#include "data_inc/D_L04_002225E4.inc"
};

/* First word is patched before drawing at the computed point. */
u32 metalis_survival_spawner_texture[2] = {
#include "data_inc/D_L04_002225EC.inc"
};

u32 D_L04_00222640[1] = {
#include "data_inc/D_L04_00222640.inc"
};

SurvivalLinkedStorage metalis_survival_teleport_preset_fields[1] = {
#include "data_inc/D_L04_00222644.inc"
};

/* Patched index used to obtain an effect handle. */
u32 metalis_survival_bridge_effect_key[1] = {
#include "data_inc/D_L04_0022265C.inc"
};

/* First word is initialised on demand and passed to the effect helper. */
s32 metalis_survival_bridge_effect_handle[12] = {
#include "data_inc/D_L04_00222660.inc"
};

/* Collision playback takes the sound in the first word. */
AddressBlock24 metalis_derby_contact_sound[1] = {
#include "data_inc/D_L04_0022270C.inc"
};

/* First word supplies the proximity charge sound. */
AddressBlock8 metalis_vehicle_mine_sound[1] = {
#include "data_inc/D_L04_00222724.inc"
};

/* First word supplies the smoke stream with its own phase. */
s32 metalis_vehicle_missile_smoke_handle[3] = {
#include "data_inc/D_L04_00222730.inc"
};

/* Created on demand before registering the object. */
s32 metalis_registration_handle[1] = {
#include "data_inc/D_L04_0022279C.inc"
};

/* Copied on reset and contains a handle written during registration. */
s32 metalis_state_defaults[17] = {
#include "data_inc/D_L04_002227A0.inc"
};

/* Created on first use for a particle burst. */
s32 metalis_burst_handle[1] = {
#include "data_inc/D_L04_002227FC.inc"
};

/* Created on first use for ring emission. */
s32 metalis_ring_handle[1] = {
#include "data_inc/D_L04_00222800.inc"
};

/* Created on first use for particle spray. */
s32 metalis_spray_handle[1] = {
#include "data_inc/D_L04_00222804.inc"
};

/* Initialised by address and passed with the ring centre. */
u32 metalis_ring_settings[19] = {
#include "data_inc/D_L04_00222808.inc"
};

/* Cached lookup result later read as a pointer. */
DataAddress metalis_effect_setup_sound[1] = {0}; /* D_L04_00222854 */

/* Initialised on demand and passed with a particle source. */
u32 metalis_contact_effect_handle[1] = {
#include "data_inc/D_L04_00222858.inc"
};

/* First word stores a handle read back as a pointer. */
AddressBlock16 metalis_effect_setup_resource[1] = {
#include "data_inc/D_L04_0022285C.inc"
};

/* Counts entries in the zero arrival mode. */
u32 metalis_arrival_count[1] = {0}; /* D_L04_0022286C */

/* Guards the one time status setup call. */
u8 metalis_status_setup_done[1] = {0}; /* D_L04_00222870 */

u8 D_L04_00222871[7] = {0}; /* D_L04_00222871 */

/* Passed to the guarded status setup call. */
u32 metalis_shield_mesh_settings[] = {
#include "data_inc/D_L04_00222878.inc"
};

/* First word caches the sound played through the damage slot. */
AddressBlock12 metalis_vehicle_damage_sound[1] = {
#include "data_inc/D_L04_00222D24.inc"
};

/* Helper result selects the returned word. */
s32 metalis_arena_lookup_values[4] = {
#include "data_inc/D_L04_00235968.inc"
};

ArenaLookupRow metalis_arena_row_0[1] = {
#include "data_inc/D_L04_00235978.inc"
};

ArenaLookupRow metalis_arena_row_1[1] = {
#include "data_inc/D_L04_002359A8.inc"
};

ArenaLookupEnd metalis_arena_row_2[1] = {
#include "data_inc/D_L04_002359D8.inc"
};

char metalis_left_hand_armor_resource_strings[122] = {
#include "data_inc/D_L04_00235CEE.inc"
};

/* Passed after the animation identifiers when setting up the track. */
MetalisTrackSetup metalis_flinger_track_settings[1] = {
#include "data_inc/D_L04_00237940.inc"
};

/* Passed with the object and output buffer. */
FlingerQuerySettings metalis_flinger_targeting[1] = {
#include "data_inc/D_L04_00237968.inc"
};

char metalis_challenge_menu_resource_strings[120] = {
#include "data_inc/D_L04_00237C08.inc"
};

/* Track setup receives this table after the animation identifiers. */
MetalisTrackSetup metalis_electro_track_settings[1] = {
#include "data_inc/D_L04_00237D30.inc"
};

/* Path test reads settings that include the full charge threshold. */
ElectroChargeWithResources metalis_player_electro_charge[1] = {
#include "data_inc/D_L04_00237D50.inc"
};

char metalis_player_ram_resource_strings[126] = {
#include "data_inc/D_L04_0023828A.inc"
};

char metalis_conveyor_resource_strings[123] = {
#include "data_inc/D_L04_002385FD.inc"
};

char metalis_death_trigger_resource_strings[136] = {
#include "data_inc/D_L04_00239360.inc"
};

/* Copied to each pane vertex. */
Vec4 metalis_health_crate_pane_color[1] = {
#include "data_inc/D_L04_00239468.inc"
};

/* Starts with the word record copied into the output. */
DerbyCrateDefaults metalis_derby_crate_defaults[1] = {
#include "data_inc/D_L04_00239478.inc"
};

/* Starting value for the random heading calculation. */
f32 metalis_heading_base[1] = {
#include "data_inc/D_L04_002396F0.inc"
};

u32 D_L04_002396F4[1] = {0}; /* D_L04_002396F4 */

/* Kind selects a lookup key from the opening words. */
s32 metalis_derby_powerup_keys[] = {
#include "data_inc/D_L04_002396F8.inc"
};

/* First colour registration stores this table alongside its other pointers. */
DerbyEmissionBox metalis_derby_health_effect_emission_box[1] = {
#include "data_inc/D_L04_00239828.inc"
};

/* Second colour registration stores this table in its first field. */
DerbySecondaryEffect metalis_derby_health_particle_settings[1] = {
#include "data_inc/D_L04_00239850.inc"
};

/* Local box extents tested against the contact point and radius. */
HorizontalDistances metalis_carrier_hit_test[1] = {
#include "data_inc/D_L04_00239968.inc"
};

/* Third float gives the delay converted to ticks at the release rate. */
PairedParticleSettings metalis_carrier_effect_settings[1] = {
#include "data_inc/D_L04_00239970.inc"
};

/* Link initialisation tests an enable byte after normalising the direction. */
DerbyTeleportEffect metalis_derby_health_teleport_effect[1] = {
#include "data_inc/D_L04_00239990.inc"
};

/* Local box extents tested against the contact point and radius. */
HorizontalDistances metalis_pickup_hit_test[1] = {
#include "data_inc/D_L04_00239AA0.inc"
};

/* Delay converted to ticks for the pickup timer. */
PairedParticleSettings metalis_pickup_effect_settings[1] = {
#include "data_inc/D_L04_00239AA8.inc"
};

/* Link initialisation tests an enable byte after normalising the direction. */
DerbyTeleportEffectExtended metalis_derby_powerup_teleport_effect[1] = {
#include "data_inc/D_L04_00239AC8.inc"
};

/* Setup resolves six sound signatures into cached storage. */
DerbySoundKeys metalis_derby_sound_keys[1] = {
#include "data_inc/D_L04_00239C70.inc"
};

/* Movement helper receives this table with the speed and hit result. */
FlingerApproach metalis_enemy_flinger_approach[1] = {
#include "data_inc/D_L04_0023A278.inc"
};

/* Supplied to the electro torso controller with its object and state. */
ElectroChargeWithResources metalis_enemy_electro_charge[1] = {
#include "data_inc/D_L04_0023A5A8.inc"
};

/* Kind selects the identifier used with the reference object. */
u32 metalis_spawn_ids[4] = {
#include "data_inc/D_L04_0023A6B8.inc"
};

/* Fade controls the final opacity and gravity reduces vertical velocity. */
PieceMotion metalis_piece_motion[1] = {
#include "data_inc/D_L04_0023A6C8.inc"
};

/* Passed with the object and a vector. */
PieceLaunchWithResources metalis_enemy_head_piece_launch[1] = {
#include "data_inc/D_L04_0023A6E0.inc"
};

char metalis_enemy_ram_resource_strings[120] = {
#include "data_inc/D_L04_0023A820.inc"
};

/* Starts with the saw extension and retraction limits. */
SawAnimationWithResources metalis_enemy_saw_animations[1] = {
#include "data_inc/D_L04_0023A940.inc"
};

char metalis_growth_pad_resource_strings[121] = {
#include "data_inc/D_L04_0023B977.inc"
};

char metalis_start_object_resource_strings[138] = {
#include "data_inc/D_L04_0023CD6E.inc"
};

/* Subtracted from vertical velocity and used to solve the flight time. */
f32 metalis_vertical_acceleration[1] = {
#include "data_inc/D_L04_0023D160.inc"
};

/* Stored in the activated record as its dispatch table. */
MicrobotContactTable metalis_microbot_callbacks[1] = {
#include "data_inc/D_L04_0023D1E0.inc"
};

/* Microbot update tests the actor against this table. */
u32 metalis_microbot_lookup_keys[] = {
#include "data_inc/D_L04_0023D200.inc"
};

/* Colour selects a word whose low byte is applied to the target. */
SurvivalColorIndices metalis_survival_color_indices[1] = {
#include "data_inc/D_L04_0023D378.inc"
};

/* Toss code passes this string with a source line number. */
char metalis_microbot_toss_award_key[21] = {
#include "data_inc/D_L04_0023D480.inc"
};

/* Object kind selects a colour with a separate default entry. */
TossColors metalis_microbot_toss_colors[1] = {
#include "data_inc/D_L04_0023D590.inc"
};

/* Address written to the first word of the new record. */
MicrobotContactTableWithResources metalis_toss_bomb_callbacks[1] = {
#include "data_inc/D_L04_0023D6A0.inc"
};

/* Stored as the table pointer in the destination record. */
MetalisContactTableWithResources metalis_toss_goal_callbacks[1] = {
#include "data_inc/D_L04_0023D7D0.inc"
};

/* Effect helper receives this record and the caller sums two floats. */
PairedParticleSettings metalis_timed_effect_context[1] = {
#include "data_inc/D_L04_0023D8E0.inc"
};

/* Stored in the record table field. */
MetalisContactTableWithResources metalis_toss_teleporter_callbacks[1] = {
#include "data_inc/D_L04_0023D900.inc"
};

/* Stored in the record table field. */
MetalisContactTableWithResources metalis_bouncer_callbacks[1] = {
#include "data_inc/D_L04_0023E300.inc"
};

/* Stored in the record table field. */
MetalisContactTableWithResources metalis_rotating_floor_callbacks[1] = {
#include "data_inc/D_L04_0023E540.inc"
};

/* Record setup stores this address in the opening field. */
MetalisContactTableWithResources metalis_vent_callbacks[1] = {
#include "data_inc/D_L04_0023E670.inc"
};

/* Either key in a pair selects the corresponding trigger. */
SignedPair metalis_trigger_keys[3] = {
#include "data_inc/D_L04_0023E778.inc"
};

/* First three trigger records correspond to the three key pairs. */
WallContactWithResources metalis_wall_callbacks[1] = {
#include "data_inc/D_L04_0023E790.inc"
};

/* Neighbour count selects the multiplier for the updated mesh sample. */
ShieldFilterWithName metalis_shield_neighbor_weights[1] = {
#include "data_inc/D_L04_0023FC70.inc"
};

/* Shield step selects a float for the spark effect. */
u32 metalis_shield_step_scales[] = {
#include "data_inc/D_L04_0023FCD0.inc"
};

char metalis_sound_emitter_resource_strings[124] = {
#include "data_inc/D_L04_0024067C.inc"
};

SmasherDamageTail metalis_smasher_damage_tail[1] = {
#include "data_inc/D_L04_00240918.inc"
};

char metalis_survival_background_resource_strings[135] = {
#include "data_inc/D_L04_002413E1.inc"
};

u32 metalis_survival_bot_preset_data[2] = {
#include "data_inc/D_L04_00241698.inc"
};

/* Lookup converts successive keys into a parallel table. */
SurvivalBotSoundKeys metalis_survival_bot_sound_keys[1] = {
#include "data_inc/D_L04_002416A0.inc"
};

char metalis_survival_port_resource_strings[121] = {
#include "data_inc/D_L04_002417F7.inc"
};

/* Opening fields supply streak colour width length and width factor. */
SurvivalSpawnerEffect metalis_survival_spawner_effect[1] = {
#include "data_inc/D_L04_00241938.inc"
};

/* Streak width and length precede the count and size of the extra particles. */
StreakSettings metalis_streak_settings[1] = {
#include "data_inc/D_L04_00241A98.inc"
};

SurvivalPresetWithResources metalis_survival_teleport_preset_data[1] = {
#include "data_inc/D_L04_00241AB8.inc"
};

/* The effect copies the opening vector into a local variable. */
EffectVector metalis_survival_bridge_effect_vector[1] = {
#include "data_inc/D_L04_00241BB0.inc"
};

char metalis_survival_ground_resource_strings[120] = {
#include "data_inc/D_L04_00241CF0.inc"
};

/* Used when filling two vector blocks during reset. */
f32 metalis_vector_reset_scale[1] = {
#include "data_inc/D_L04_00241E90.inc"
};

char metalis_survival_trapeze_resource_strings[127] = {
#include "data_inc/D_L04_00241F39.inc"
};

char metalis_survival_wall_resource_strings[123] = {
#include "data_inc/D_L04_0024206D.inc"
};

/* Passed with the candidate list and object position. */
f32 metalis_targeting_settings[4] = {
#include "data_inc/D_L04_00243710.inc"
};

/* Selected between the lower and upper thresholds. */
QueryThresholds metalis_upper_threshold_table[1] = {
#include "data_inc/D_L04_00243828.inc"
};

/* Selected at or below the lower threshold. */
QueryThresholds metalis_lower_threshold_table[1] = {
#include "data_inc/D_L04_00243838.inc"
};

/* Four leading sides each supply a normal and a corner for collision testing. */
DerbyBoundarySides metalis_vehicle_boundary_sides[1] = {
#include "data_inc/D_L04_00243848.inc"
};

/* Husk movement passes this table with the object. */
MetalisContactTableWithResources metalis_husk_callbacks[1] = {
#include "data_inc/D_L04_00243978.inc"
};

/* Husk movement passes this alternate table with the object. */
MetalisContactTableWithResources metalis_smasher_husk_callbacks[1] = {
#include "data_inc/D_L04_00243A88.inc"
};

/* Update stores this address in the record table field. */
MetalisContactTableWithResources metalis_mine_callbacks[1] = {
#include "data_inc/D_L04_00243B90.inc"
};

/* Setup resolves one sound signature into cached storage. */
MissileSoundKey metalis_vehicle_missile_sound_key[1] = {
#include "data_inc/D_L04_00243CA8.inc"
};

/* Shared float supplied to animation state calls. */
f32 metalis_state_animation_blend[1] = {
#include "data_inc/D_L04_00244298.inc"
};

u32 D_L04_0024429C[1] = {0}; /* D_L04_0024429C */

/* Motion setup takes this record with the object. */
MetalisDriveTuning metalis_flinger_drive_tuning[1] = {
#include "data_inc/D_L04_002442A0.inc"
};

/* Used with forward and back points during movement. */
FlingerLaunchAndDrive metalis_flinger_launch_and_drive[1] = {
#include "data_inc/D_L04_002442D0.inc"
};

/* Spring parameters steer two horizontal axes before normalisation. */
HeadingSpringSettings metalis_heading_settings[1] = {
#include "data_inc/D_L04_002442E0.inc"
};

/* Activation passes this table with a selector. */
ActivationSettingsWithResources metalis_actor_spawn_pair_settings[1] = {
#include "data_inc/D_L04_002442F0.inc"
};

/* First word is passed with the part and its swing state. */
s32 metalis_electro_swing_joint[2] = {
#include "data_inc/D_L04_00244488.inc"
};

/* Static setup copies or scales the float before storing it. */
f32 metalis_electro_handler_scale[1] = {
#include "data_inc/D_L04_00244490.inc"
};

u32 D_L04_00244494[1] = {0}; /* D_L04_00244494 */

/* Input sign and threshold select the animation played with the stored blend. */
GadgetAnimation metalis_gadget_animation[1] = {
#include "data_inc/D_L04_00244498.inc"
};

u32 D_L04_002444AC[1] = {0}; /* D_L04_002444AC */

/* Passed to movement helpers with the state and object. */
MetalisDriveTuning metalis_electro_drive_tuning[1] = {
#include "data_inc/D_L04_002444B0.inc"
};

/* Aiming tests take this table with the target and timer. */
TorsoAttachmentTransform metalis_electro_attachment_transform[1] = {
#include "data_inc/D_L04_002444E0.inc"
};

/* Effect mode selects the stored vector or a scaled copy. */
EmitterVector metalis_electro_motion_effect[1] = {
#include "data_inc/D_L04_002444F0.inc"
};

/* Part setup takes this record and its count bounds the flare loop. */
ExhaustFlareSettings metalis_flare_settings[1] = {
#include "data_inc/D_L04_00244508.inc"
};

/* The weapon kind selects a trail and both glow colors. */
BeamVariant metalis_beam_variants[2] = {
#include "data_inc/D_L04_00244540.inc"
};

/* Setup resolves eight sound signatures into cached storage. */
s32 metalis_registration_sound_signatures[8] = {
#include "data_inc/D_L04_00244570.inc"
};

MuzzleTrailSettings metalis_beam_trail_a[1] = {
#include "data_inc/D_L04_00244590.inc"
};

MuzzleTrailWithResources metalis_beam_trail_b[1] = {
#include "data_inc/D_L04_002445D8.inc"
};

/* Passed with transform and velocity to the damage update. */
s32 metalis_damage_transform_param[1] = {
#include "data_inc/D_L04_00244798.inc"
};

/* Enemy setup stores the float directly or after scaling. */
f32 metalis_ram_handler_scale[1] = {
#include "data_inc/D_L04_0024479C.inc"
};

AnimationSettings metalis_ram_animation_parameters[1] = {
#include "data_inc/D_L04_002447A0.inc"
};

/* Attachment test takes this table with the torso timer. */
TorsoAttachmentTransform metalis_ram_attachment_transform[1] = {
#include "data_inc/D_L04_00244820.inc"
};

/* Joint indices for the lower pair of flames. */
s32 metalis_flame_lower_joints[2] = {
#include "data_inc/D_L04_00244848.inc"
};

/* Joint indices for the optional upper pair of flames. */
s32 metalis_flame_upper_joints[2] = {
#include "data_inc/D_L04_00244850.inc"
};

/* Setup resolves three sound signatures into cached storage. */
ThreeSoundSignatures metalis_setup_sound_signatures[1] = {
#include "data_inc/D_L04_00244858.inc"
};

/* Burst descriptor points to this preset. */
u32 metalis_particle_burst_preset[14] = {
#include "data_inc/D_L04_00244868.inc"
};

/* Heat level selects the spark pair and vertical offset. */
FlameShot metalis_flame_shots[4] = {
#include "data_inc/D_L04_002448A0.inc"
};

/* Each of the first four flame rows supplies a part count. */
FollowerFlameBlock metalis_flame_rows[1] = {
#include "data_inc/D_L04_002448E0.inc"
};

/* Used with the animated matrix and rotation velocity. */
s32 metalis_matrix_effect_param[1] = {
#include "data_inc/D_L04_00244A38.inc"
};

/* Setup copies or scales this float into a global record. */
f32 metalis_registration_scale[1] = {
#include "data_inc/D_L04_00244A3C.inc"
};

/* The movement helper uses the input scales and animation selection together. The last word is unidentified. */
AnimationSettings metalis_animation_settings[1] = {
#include "data_inc/D_L04_00244A48.inc"
};

/* Effect mode selects the stored vector or a scaled copy. */
EmitterVector metalis_matrix_effect_preset[1] = {
#include "data_inc/D_L04_00244AA0.inc"
};

/* Contact response attaches this style to the particle source. */
u32 metalis_contact_particle_style[10] = {
#include "data_inc/D_L04_00244AB8.inc"
};

/* Setup resolves two sound signatures into cached storage. */
EffectSoundSignatureBlock metalis_effect_sound_signatures[1] = {
#include "data_inc/D_L04_00244AE0.inc"
};

/* Message string used by the arrival handler. */
char metalis_arrival_message[22] = {
#include "data_inc/D_L04_00244BD8.inc"
};
