/* Particle group used to allocate flat beams. */
s32 dome_beam_group[1] = {
#include "data_inc/D_L01_001F60D8.inc"
};

/* Preview translation and scale by grid row and column and model variant. */
PartPreviewRow weapon_part_placements[3] = {
#include "data_inc/D_L01_00204710.inc"
};

/* The leading creation counter advances for beams and drifting sprites. */
u32 beam_counter[] = {
#include "data_inc/D_L01_002068BC.inc"
};

/* Passed to the emitter at the splash position. */
u32 acid_bomb_splash_emitter[1] = {
#include "data_inc/D_L01_002070DC.inc"
};

/* Used with the contact point and side on impact. */
u32 acid_drop_contact_effect[3] = {
#include "data_inc/D_L01_002070E0.inc"
};

/* Pointer populated during level setup. */
u32 agent_of_doom_definition[5] = {
#include "data_inc/D_L01_00207110.inc"
};

/* Setup result shared by a group of effect instances. */
s32 projectile_effect_handle[1] = {
#include "data_inc/D_L01_00207124.inc"
};

/* Used to emit a flash at the projectile position. */
s32 projectile_hit_emitter[1] = {
#include "data_inc/D_L01_00207128.inc"
};

/* Initialized before use in the hit flash call. */
u32 projectile_flash_settings[4] = {
#include "data_inc/D_L01_00207130.inc"
};

/* Scales player reach and shot speed. */
f32 blaster_reach_scale[1] = {
#include "data_inc/D_L01_0020720C.inc"
};

/* Subtracted from reach for candidate searches. */
f32 blaster_reach_margin[1] = {
#include "data_inc/D_L01_00207210.inc"
};

/* Submitted with the main strip of the shot. */
u32 blaster_shot_body_descriptor[1] = {
#include "data_inc/D_L01_00207224.inc"
};

/* Submitted with the narrow core of the shot. */
u32 blaster_shot_core_descriptor[1] = {
#include "data_inc/D_L01_00207228.inc"
};

/* Negative handles suppress trail emission. */
s32 blaster_trail_emitter[1] = {
#include "data_inc/D_L01_0020722C.inc"
};

/* Shared by the spark and smoke emission calls. */
s32 blaster_hit_emitter[1] = {
#include "data_inc/D_L01_00207230.inc"
};

/* Used to allocate the optional glow particle. */
s32 blaster_glow_emitter[1] = {
#include "data_inc/D_L01_00207234.inc"
};

/* The selected preset updates the final word before emission. */
TrailParticleStyle blaster_trail_style[1] = {
#include "data_inc/D_L01_00207238.inc"
};

u32 D_L01_00207264[1] = {0}; /* D_L01_00207264 */

/* The shot preset supplies the maximum spark size and color. */
ShotSparkStyle blaster_spark_style[1] = {
#include "data_inc/D_L01_00207268.inc"
};

/* The shot preset supplies the maximum smoke size and color. */
u32 blaster_smoke_style[] = {
#include "data_inc/D_L01_00207290.inc"
};

/* Transformed to locate the muzzle and its turning glow. */
Vec4 blitz_muzzle_offset[1] = {
#include "data_inc/D_L01_002072C0.inc"
};

/* Used for the larger turning glow. */
u32 blitz_glow_outer_descriptor[1] = {
#include "data_inc/D_L01_002072D0.inc"
};

/* Used for the smaller counterrotating glow. */
u32 blitz_glow_inner_descriptor[1] = {
#include "data_inc/D_L01_002072D4.inc"
};

/* Applied in opposite directions to the two glow layers. */
f32 blitz_glow_angle[1] = {0}; /* D_L01_002072D8 */

/* Enables the search whose radius depends on player distance. */
u8 blitz_near_query_enabled[1] = {
#include "data_inc/D_L01_002072E0.inc"
};

/* Enables the search centered behind the shot origin. */
u8 blitz_range_query_enabled[1] = {
#include "data_inc/D_L01_002072E1.inc"
};

u16 D_L01_002072E2[1] = {0}; /* D_L01_002072E2 */

/* Scales the forward displacement of the near search center. */
f32 blitz_near_center_scale[1] = {
#include "data_inc/D_L01_002072E4.inc"
};

/* The leading scale converts player distance into a search radius. */
BlitzNearSettings blitz_near_settings[1] = {
#include "data_inc/D_L01_002072E8.inc"
};

BeamSlotSource blitz_shot_source[1] = {
#include "data_inc/D_L01_002072F8.inc"
};

u32 D_L01_0020730C[13] = {
#include "data_inc/D_L01_0020730C.inc"
};

/* Emitter handles indexed by shot level. */
s32 blitz_puff_emitters[2] = {
#include "data_inc/D_L01_00207340.inc"
};

/* Style selected by shot level for trace and impact puffs. */
u8 blitz_puff_styles[88] = {
#include "data_inc/D_L01_00207348.inc"
};

/* Patched with a resource index before registration. */
u32 blitz_shot_descriptor[1] = {
#include "data_inc/D_L01_002073A0.inc"
};

/* The setup routine replaces the resource index in the leading word. */
u32 blitz_secondary_descriptor[] = {
#include "data_inc/D_L01_002073A4.inc"
};

u8 D_L01_002073B4[1] = {0}; /* D_L01_002073B4 */

/* Bolt settings by level with a gauge icon and a slot id. */
CrossbowStage crossbow_stages[4] = {
#include "data_inc/D_L01_002074F8.inc"
};

/* Draw list for the first shot trail. */
u32 crossbow_first_trail_handle[1] = {
#include "data_inc/D_L01_00207544.inc"
};

/* Draw list for the second shot trail. */
u32 crossbow_second_trail_handle[1] = {
#include "data_inc/D_L01_00207548.inc"
};

/* Cached group for the first two particle requests. */
s32 crossbow_primary_particles[1] = {
#include "data_inc/D_L01_0020754C.inc"
};

/* Cached group for the other shot particles. */
s32 crossbow_secondary_particles[1] = {
#include "data_inc/D_L01_00207550.inc"
};

/* Packed key used to resolve each beam layer. */
u32 crossbow_layer_key[1] = {
#include "data_inc/D_L01_0020755C.inc"
};

/* Three layers with a height and effect handle in each. */
u32 crossbow_beam_layers[55] = {
#include "data_inc/D_L01_00207560.inc"
};

/* Beam setup reads the kind and identifier. The bytes after the identifier are unclassified. */
BeamSourceBlock first_beam_source[1] = {
#include "data_inc/D_L01_00207690.inc"
};

/* Beam setup reads the kind and identifier. The bytes after the identifier are unclassified. */
BeamSourceStorage second_beam_source[1] = {
#include "data_inc/D_L01_002076D8.inc"
};

/* Guards initial setup of the priority slots. */
u8 priority_slots_initialized[1] = {0}; /* D_L01_0020771C */

u8 D_L01_0020771D[1] = {0}; /* D_L01_0020771D */

/* Fire emission stores its fractional remainder here. */
u32 fire_emission_fraction[3] = {
#include "data_inc/D_L01_002078A0.inc"
};

/* Activation updates the packed texture word. */
u32 flamethrower_texture_word[1] = {
#include "data_inc/D_L01_002078AC.inc"
};

/* Cached emitter for the flame cone. */
s32 flamethrower_cone_handle[1] = {
#include "data_inc/D_L01_002078B0.inc"
};

/* Number of beams attempted per emission. */
u32 flame_beam_count[1] = {
#include "data_inc/D_L01_002078B4.inc"
};

/* Random velocity bound on each axis. */
f32 flame_velocity_spread[1] = {
#include "data_inc/D_L01_002078B8.inc"
};

/* Velocity bound for the alternate beam. */
f32 flame_alt_velocity_spread[1] = {0}; /* D_L01_002078BC */

/* Random displacement bound on the horizontal axes. */
f32 flame_horizontal_spread[1] = {
#include "data_inc/D_L01_002078C0.inc"
};

/* Lower bound for random beam width. */
f32 flame_min_width[1] = {
#include "data_inc/D_L01_002078C4.inc"
};

/* Normal upper bound for beam width. */
f32 flame_max_width[1] = {
#include "data_inc/D_L01_002078C8.inc"
};

/* Upgraded upper bound for beam width. */
f32 flame_upgraded_max_width[1] = {
#include "data_inc/D_L01_002078CC.inc"
};

/* Default taper passed to beam creation. */
f32 flame_taper[1] = {
#include "data_inc/D_L01_002078D0.inc"
};

/* Taper for the alternate beam. */
f32 flame_alt_taper[1] = {
#include "data_inc/D_L01_002078D4.inc"
};

/* Lower bound of the scaled random beam argument. */
f32 flame_random_lower[1] = {
#include "data_inc/D_L01_002078D8.inc"
};

/* Upper bound of the scaled random beam argument. */
f32 flame_random_upper[1] = {
#include "data_inc/D_L01_002078DC.inc"
};

/* Local offset transformed by the weapon matrix. */
Vec4 flame_muzzle_offset[1] = {
#include "data_inc/D_L01_002078E0.inc"
};

/* Reload value for the emission countdown. */
f32 flame_emission_interval[1] = {
#include "data_inc/D_L01_002078F0.inc"
};

/* Decremented once per emission update. */
f32 flame_emission_countdown[1] = {
#include "data_inc/D_L01_002078F4.inc"
};

/* Default beam lifetime in frames. */
s32 flame_beam_frames[1] = {
#include "data_inc/D_L01_002078F8.inc"
};

/* Alternate beam lifetime in frames. */
s32 flame_alt_beam_frames[1] = {
#include "data_inc/D_L01_002078FC.inc"
};

/* Size of the blended muzzle glow. */
f32 flame_blended_glow_size[1] = {
#include "data_inc/D_L01_00207900.inc"
};

/* Normal outer glow size. */
f32 flame_outer_glow_size[1] = {
#include "data_inc/D_L01_00207904.inc"
};

/* Outer glow size for the stronger flame. */
f32 flame_strong_outer_glow_size[1] = {
#include "data_inc/D_L01_00207908.inc"
};

/* Normal inner glow size. */
f32 flame_inner_glow_size[1] = {
#include "data_inc/D_L01_0020790C.inc"
};

/* Inner glow size for the stronger flame. */
f32 flame_strong_inner_glow_size[1] = {
#include "data_inc/D_L01_00207910.inc"
};

/* Lifetime in frames shared by the three glows. */
f32 flame_glow_frames[5] = {
#include "data_inc/D_L01_00207920.inc"
};

/* Scales the negative weapon up vector. */
f32 flame_downward_scale[1] = {
#include "data_inc/D_L01_00207934.inc"
};

/* Gates emission at the transformed muzzle. */
u32 flame_muzzle_phase[1] = {0}; /* D_L01_00207938 */

/* Cycles through seven steps during firing. */
u32 flame_late_phase[3] = {
#include "data_inc/D_L01_0020793C.inc"
};

/* Default configuration passed to the cone emitter. */
u32 flame_cone_normal[4] = {
#include "data_inc/D_L01_00207948.inc"
};

/* Cone configuration selected by the upgrade test. */
u32 flame_cone_upgraded[11] = {
#include "data_inc/D_L01_00207978.inc"
};

/* Cycles through three steps when firing. */
s32 arc_fire_phase[] = {
#include "data_inc/D_L01_002079A4.inc"
};

/* Setup replaces the texture bits of this packed word. */
u32 beam_source_descriptor[1] = {
#include "data_inc/D_L01_002079EC.inc"
};

BeamSlotSource beam_source[1] = {
#include "data_inc/D_L01_002079F0.inc"
};

/* Four floats used as the disc range for beam emission. */
SquaredDiscRange laser_tracer_disc[1] = {
#include "data_inc/D_L01_002081A8.inc"
};

/* Shape passed with beam emission phase and rate. */
BeamEmissionRanges laser_tracer_shape[1] = {
#include "data_inc/D_L01_002081F8.inc"
};

/* Settings copied during trail setup. */
u32 laser_tracer_trail_settings[104] = {
#include "data_inc/D_L01_002083F0.inc"
};

/* Particle system used for both beam trails. */
u32 mootator_trail_system[1] = {0}; /* D_L01_00208784 */

/* Effect handle passed with particle position and velocity. */
DataAddress mootator_effect_group[1] = {0}; /* D_L01_00208788 */

/* Shared argument following the width of each beam trail. */
u32 mootator_trail_descriptor[1] = {
#include "data_inc/D_L01_0020878C.inc"
};

/* Handle passed with both trail records. */
s32 mootator_trail_handle[1] = {0}; /* D_L01_00208790 */

/* Packed word passed with the normalized direction. */
u32 mootator_effect_key[1] = {
#include "data_inc/D_L01_00208794.inc"
};

/* First registered particle group for the smaller burst. */
s32 napalm_bubble_first_group[1] = {
#include "data_inc/D_L01_002088FC.inc"
};

/* Second registered particle group for the smaller burst. */
s32 napalm_bubble_second_group[] = {
#include "data_inc/D_L01_00208900.inc"
};

/* Incremented during ammo pickup processing. */
u32 ammo_pickup_count[1] = {0}; /* D_L01_0020895C */

/* Shared source for the decoy slots. */
BeamSlotSource decoy_slot_source[1] = {
#include "data_inc/D_L01_00208A20.inc"
};

u32 D_L01_00208A34[13] = {
#include "data_inc/D_L01_00208A34.inc"
};

/* Both rings use this template and divide their fade by its third float. */
DecoyRingSettings decoy_ring_template[1] = {
#include "data_inc/D_L01_00208A68.inc"
};

/* Point index found in the downward direction. */
s32 shield_charger_down_point[1] = {0}; /* D_L01_00208C2C */

/* Point index found in the upward direction. */
s32 shield_charger_up_point[1] = {0}; /* D_L01_00208C30 */

/* Initial value copied to the blink timer. */
u32 shield_charger_blink_time[2] = {
#include "data_inc/D_L01_00208C34.inc"
};

/* Passed with the trail style at shield activation. */
s32 shield_charger_group_handle[1] = {0}; /* D_L01_00208C3C */

/* Charge update writes the start and end colors. */
ShieldTrailStyle shield_charger_trail[1] = {
#include "data_inc/D_L01_00208C40.inc"
};

/* Distance used for the contact test and the unobstructed endpoint. */
f32 shield_charger_ray_length[1] = {
#include "data_inc/D_L01_00208C64.inc"
};

/* Particle handle used at deactivation. */
s32 shield_shutdown_particles[1] = {0}; /* D_L01_00208C78 */

/* Counts down before the movement test can trigger again. */
s32 shield_movement_countdown[1] = {0}; /* D_L01_00208C80 */

/* Beam setup reads the kind and identifier. The bytes after the identifier are unclassified. */
BeamSourceStorage alternate_beam_source[1] = {
#include "data_inc/D_L01_00208CA8.inc"
};

/* Setup patches the packed word before resolving a handle. */
u32 alternate_beam_descriptor[] = {
#include "data_inc/D_L01_00208CEC.inc"
};

/* Beam length times the leading float determines the segment count. */
u32 paired_beam_settings[7] = {
#include "data_inc/D_L01_00208D18.inc"
};

/* Registered group used by the spiral beam. */
s32 spiral_beam_group[1] = {
#include "data_inc/D_L01_00208D34.inc"
};

/* Effect handle shared by the two beam components. */
s32 paired_beam_handle[1] = {
#include "data_inc/D_L01_00208D38.inc"
};

/* First word receives the registered group handle. */
s32 spiral_beam_secondary[] = {
#include "data_inc/D_L01_00208D3C.inc"
};

/* The shot passes this handle and its size to trail setup. */
s32 spitfire_trail_handle[1] = {0}; /* D_L01_00208D5C */

/* Angle and size ranges and colors for the shot particle fan. */
ParticleFanSettings spitfire_trail_settings[1] = {
#include "data_inc/D_L01_00208D60.inc"
};

/* Activation fills the band slot if unset. */
SproutBand sproutomatic_band[1] = {
#include "data_inc/D_L01_00208DC0.inc"
};

/* Sproutomatic stores a reference for later use. */
u32 sproutomatic_group_key[1] = {0}; /* D_L01_00208DD0 */

/* Group pointer used to read the count and element base. */
DataAddress sproutomatic_first_group[1] = {0}; /* D_L01_00208DD4 */

/* The first word is read as a group pointer. */
u32 sproutomatic_second_group[] = {
#include "data_inc/D_L01_00208DD8.inc"
};

u32 D_L01_00208DEC[1] = {0}; /* D_L01_00208DEC */

/* Vector used during cannon activation. */
Vec3 suck_cannon_offset[1] = {
#include "data_inc/D_L01_00208DF0.inc"
};

/* Wrench update clears this flag before the guarded action. */
u8 wrench_attack_latch[1] = {0}; /* D_L01_00208FAC */

/* Wrench update resets this flag and a later test sets it. */
u8 wrench_feedback_latch[1] = {0}; /* D_L01_00208FAD */

/* Group registered for the wrench effect. */
s32 wrench_effect_group[] = {
#include "data_inc/D_L01_00208FB4.inc"
};

/* Bone index used to build the tracer aim pose. */
u8 laser_tracer_aim_bone[1] = {
#include "data_inc/D_L01_0020DE88.inc"
};

u8 D_L01_0020DE89[7] = {0}; /* D_L01_0020DE89 */

/* First lookup for the wrench attachment. */
char wrench_first_key_name[7] = {
#include "data_inc/D_L01_0020DE90.inc"
};

u8 D_L01_0020DE97[1] = {0}; /* D_L01_0020DE97 */

/* Second lookup for the wrench attachment. */
char wrench_second_key_name[14] = {
#include "data_inc/D_L01_0020DE98.inc"
};

/* The player copies the leading vector into the beam scale. */
VectorBlock player_beam_scale[1] = {
#include "data_inc/D_L01_0020E3E0.inc"
};

/* Table argument supplied when weapons request tracks. */
u32 weapon_track_request_input[8] = {
#include "data_inc/D_L01_0020F588.inc"
};

/* Allocation site for an aligned array of records. */
char shield_table_alloc_source[25] = {
#include "data_inc/D_L01_0020F980.inc"
};

/* Converted to a record key during initialization. */
char acid_bomb_hash_input[23] = {
#include "data_inc/D_L01_0021AE68.inc"
};

/* Splash radius selected by upgrade state. */
f32 acid_upgrade_splash_radii[2] = {
#include "data_inc/D_L01_0021AE90.inc"
};

/* Splash radius indexed by weapon level. */
f32 acid_level_splash_radii[8] = {
#include "data_inc/D_L01_0021AE98.inc"
};

/* Hit flash color by upgrade state. */
u32 acid_hit_flash_colors[2] = {
#include "data_inc/D_L01_0021AEB8.inc"
};

/* Trail color by upgrade state. */
u32 acid_hit_trail_colors[2] = {
#include "data_inc/D_L01_0021AEC0.inc"
};

/* Bomb color by upgrade state. */
u32 acid_bomb_colors[2] = {
#include "data_inc/D_L01_0021AEC8.inc"
};

/* Splash and hit parameter by upgrade state. */
s32 acid_splash_parameters[2] = {
#include "data_inc/D_L01_0021AED0.inc"
};

/* First color pair checked against the drop color. */
u32 acid_drop_first_colors[2] = {
#include "data_inc/D_L01_0021AED8.inc"
};

/* Second color pair checked against the drop color. */
u32 acid_drop_second_colors[2] = {
#include "data_inc/D_L01_0021AEE0.inc"
};

/* Third color pair checked against the drop color. */
u32 acid_drop_third_colors[2] = {
#include "data_inc/D_L01_0021AEE8.inc"
};

/* Drop color by upgrade state and drop index. */
u32 acid_hit_drop_colors[20] = {
#include "data_inc/D_L01_0021AEF0.inc"
};

/* Resource names follow the settings. */
AcidLists acid_drop_particle_lists[1] = {
#include "data_inc/D_L01_0021AF90.inc"
};

/* Local displacement selected by type. */
Vec3 companion_basis_offsets[4] = {
#include "data_inc/D_L01_0021B588.inc"
};

/* A single local displacement is copied from the start. */
MuzzleDefault muzzle_fallback_offset[1] = {
#include "data_inc/D_L01_0021B5B8.inc"
};

/* Scales a basis vector when placing the shot. */
f32 actor_shot_axis_scale[1] = {
#include "data_inc/D_L01_0021B5D0.inc"
};

u32 D_L01_0021B5D4[1] = {0}; /* D_L01_0021B5D4 */

/* Scaled to obtain the local effect offset. */
VectorSlot actor_shot_offset[1] = {
#include "data_inc/D_L01_0021B5D8.inc"
};

/* Copied into the throw state during initialization. */
f32 agents_glove_throw_initial_value[1] = {
#include "data_inc/D_L01_0021B860.inc"
};

/* Shared input for each entry in the initialization loop. */
AttachedSlotSettings projectile_slot_settings[1] = {
#include "data_inc/D_L01_0021B8E0.inc"
};

/* First vector argument of the glove effect. */
VectorSlot agents_glove_first_sample[1] = {
#include "data_inc/D_L01_0021BA18.inc"
};

/* Second vector argument of the glove effect. */
VectorSlot agents_glove_second_sample[1] = {
#include "data_inc/D_L01_0021BA28.inc"
};

/* Resource names follow the settings. */
GloveSample agents_glove_sample[1] = {
#include "data_inc/D_L01_0021BA38.inc"
};

/* Resource names follow the settings. */
HitRows projectile_contact_hit_rows[1] = {
#include "data_inc/D_L01_0021BC28.inc"
};

/* Exhaust parameters supplied during rocket updates. */
EffectSlotConfig agents_rocket_exhaust[1] = {
#include "data_inc/D_L01_0021BD38.inc"
};

/* Copied into the bee mine throw state. */
f32 bee_mine_throw_initial_value[1] = {
#include "data_inc/D_L01_0021C578.inc"
};

/* Jump table of a switch in UpdateBeeMine. */
u32 switch_update_bee_mine[9] = {
#include "data_inc/D_L01_0021C5F0.inc"
};

/* Multiplies the sine of the phase by mine strength variant. */
f32 bee_mine_bob_amplitudes[2] = {
#include "data_inc/D_L01_0021C650.inc"
};

/* Lower random phase increment by strength variant. */
f32 bee_mine_phase_min[2] = {
#include "data_inc/D_L01_0021C658.inc"
};

/* Resource names follow the settings. */
PhaseLimits bee_mine_phase_upper_bounds[1] = {
#include "data_inc/D_L01_0021C660.inc"
};

/* First sample supplied when activating the glove. */
u32 bee_mine_first_sample[4] = {
#include "data_inc/D_L01_0021C760.inc"
};

/* Second sample supplied when activating the glove. */
u32 bee_mine_second_sample[4] = {
#include "data_inc/D_L01_0021C770.inc"
};

/* Resource names follow the settings. */
GloveSample bee_mine_glove_sample[1] = {
#include "data_inc/D_L01_0021C780.inc"
};

/* Target search settings indexed by blaster level. */
BlasterAim blaster_aim_settings[2] = {
#include "data_inc/D_L01_0021CAC0.inc"
};

/* Firing interval selected by shot variant. */
f32 blaster_shot_intervals[2] = {
#include "data_inc/D_L01_0021CB08.inc"
};

/* Vector supplied by the blaster activation and update routines. */
Vec4 blaster_activation_vector[1] = {
#include "data_inc/D_L01_0021CB10.inc"
};

/* Resource names follow the settings. */
GloveSample weapon_sample_parameters[1] = {
#include "data_inc/D_L01_0021CB20.inc"
};

/* Target search settings passed with the muzzle position. */
u32 blitz_gun_probe[10] = {
#include "data_inc/D_L01_0021D040.inc"
};

/* Weapon level selects the multiplier for the target search range. */
f32 blitz_gun_range_scales[8] = {
#include "data_inc/D_L01_0021D068.inc"
};

/* Color bank for the three muzzle flares. */
BlitzFlashColors blitz_gun_flash_colors[2] = {
#include "data_inc/D_L01_0021D088.inc"
};

/* Resource names follow the settings. */
GloveSample blitz_sample_parameters[1] = {
#include "data_inc/D_L01_0021D0A0.inc"
};

/* Primary shot trace colors by level. */
u32 blitz_primary_trace_colors[2] = {
#include "data_inc/D_L01_0021D1A0.inc"
};

/* Secondary trace colors before alpha masking. */
u32 blitz_secondary_trace_colors[2] = {
#include "data_inc/D_L01_0021D1A8.inc"
};

/* Colors used for the wider shot trace. */
u32 blitz_wide_trace_colors[2] = {
#include "data_inc/D_L01_0021D1B0.inc"
};

/* Flash color at the shot endpoint by level. */
u32 blitz_end_flash_colors[2] = {
#include "data_inc/D_L01_0021D1B8.inc"
};

/* Resource names follow the settings. */
TraceTimes blitz_trace_lifetimes[1] = {
#include "data_inc/D_L01_0021D1E0.inc"
};

/* First sample for bomb glove activation. */
WeaponSample bomb_glove_first_sample[1] = {
#include "data_inc/D_L01_0021DA20.inc"
};

u32 D_L01_0021DA2C[1] = {0}; /* D_L01_0021DA2C */

/* Second sample for bomb glove activation. */
u32 bomb_glove_second_sample[4] = {
#include "data_inc/D_L01_0021DA30.inc"
};

/* Resource names follow the settings. */
u32 bomb_glove_target_settings[] = {
#include "data_inc/D_L01_0021DA40.inc"
};

/* Resource names follow the settings. */
HeightParticle slot_height_mode_data[1] = {
#include "data_inc/D_L01_0021EE58.inc"
};

/* Identifiers checked in order while scanning record items. */
s32 projectile_effect_slot_ids[20] = {
#include "data_inc/D_L01_0021F748.inc"
};

/* Preset index selects a count and effect identifiers. */
ProjectilePresets projectile_throw_presets[1] = {
#include "data_inc/D_L01_0021F798.inc"
};

/* Low bits of the throw count select horizontal components. */
HorizontalOffset throw_quadrants[4] = {
#include "data_inc/D_L01_0021F828.inc"
};

/* Resource names follow the settings. */
s32 projectile_slot_group_data[] = {
#include "data_inc/D_L01_0021F848.inc"
};

/* Supplied during crossbow setup and updates. */
Vec4 crossbow_activation_vector[1] = {
#include "data_inc/D_L01_0021FB98.inc"
};

/* Passed before the activation vector. */
u32 crossbow_first_sample[4] = {
#include "data_inc/D_L01_0021FBA8.inc"
};

/* Resource names follow the settings. */
LimitsWithResources crossbow_sweep_fractions[1] = {
#include "data_inc/D_L01_0021FBB8.inc"
};

/* Density sets the sample count for the first shot trail. */
TrailPathSettings crossbow_first_trail_settings[1] = {
#include "data_inc/D_L01_0021FCC8.inc"
};

/* Density sets the sample count for the second shot trail. */
TrailPathSettings crossbow_second_trail_settings[1] = {
#include "data_inc/D_L01_0021FCE0.inc"
};

/* Resource names follow the settings. */
u32 beam_record_defaults[] = {
#include "data_inc/D_L01_00220690.inc"
};

/* Position and parameters copied by the fire update. */
FireEffect fire_effect_defaults[1] = {
#include "data_inc/D_L01_00220FC0.inc"
};

/* Each count advances the slot pointer to the next group. */
EffectSlotConfig fire_slot_configs[3] = {
#include "data_inc/D_L01_00220FF0.inc"
};

/* Resource names follow the settings. */
FireCones fire_cone_emitters[1] = {
#include "data_inc/D_L01_00221120.inc"
};

/* First sample for flamethrower activation. */
u32 flamethrower_first_sample[4] = {
#include "data_inc/D_L01_002212B8.inc"
};

/* Second sample for flamethrower activation. */
u32 flamethrower_second_sample[4] = {
#include "data_inc/D_L01_002212C8.inc"
};

/* Includes the starting and ending colors of flame beams. */
u32 flame_beam_colors[5] = {
#include "data_inc/D_L01_002212D8.inc"
};

/* The late flamethrower update reads a color at the start. */
u32 flamethrower_strong_colors[3] = {
#include "data_inc/D_L01_002212F0.inc"
};

/* Flame emission reads the first color. */
u32 flame_upgrade_colors[3] = {
#include "data_inc/D_L01_002212FC.inc"
};

/* Passed with muzzle and smoke vectors during flame emission. */
u32 flame_arc_colors[2] = {
#include "data_inc/D_L01_00221308.inc"
};

ConeTuning flame_cone[1] = {
#include "data_inc/D_L01_00221310.inc"
};

/* Allocation site for the tracer buffer. */
char laser_tracer_alloc_file[34] = {
#include "data_inc/D_L01_00222840.inc"
};

u16 D_L01_00222862[7] = {0}; /* D_L01_00222862 */

u32 D_L01_00222870[53] = {
#include "data_inc/D_L01_00222870.inc"
};

u32 D_L01_00222944[1] = {0}; /* D_L01_00222944 */

/* Second activation sample also used as a vector. */
Vec3 laser_tracer_second_sample[1] = {
#include "data_inc/D_L01_00222948.inc"
};

u32 D_L01_00222954[1] = {0}; /* D_L01_00222954 */

/* Components passed separately when building the view frame. */
VectorSlot laser_tracer_frame_components[1] = {
#include "data_inc/D_L01_00222958.inc"
};

/* First sample for tracer activation. */
WeaponSample laser_tracer_first_sample[1] = {
#include "data_inc/D_L01_00222968.inc"
};

u32 D_L01_00222974[1] = {0}; /* D_L01_00222974 */

/* Transformed to locate the beam endpoint. */
VectorSlot laser_tracer_end_offset[1] = {
#include "data_inc/D_L01_00222978.inc"
};

/* Added before correction and subtracted afterwards. */
Vec4 turret_aim_translation[1] = {
#include "data_inc/D_L01_00222988.inc"
};

/* Target search at the configured range. */
TracerCone tracer_range_cone[1] = {
#include "data_inc/D_L01_002229E0.inc"
};

/* Target search limited by beam length and aim angles. */
TracerCone tracer_beam_cone[1] = {
#include "data_inc/D_L01_002229F0.inc"
};

/* Transformed relative to the back frame for the beam origin. */
VectorSlot laser_tracer_origin_offset[1] = {
#include "data_inc/D_L01_00222A00.inc"
};

/* Basis used to adjust the tracer aim pose. */
BasisRows laser_tracer_aim_basis[1] = {
#include "data_inc/D_L01_00222AB0.inc"
};

u32 D_L01_00222AD4[3] = {0}; /* D_L01_00222AD4 */

/* Resource names follow the settings. */
u32 laser_tracer_link_data[] = {
#include "data_inc/D_L01_00222AE0.inc"
};

/* Indexed value sent to the first trail and its sprite. */
u32 mootator_first_trail_values[2] = {
#include "data_inc/D_L01_00224870.inc"
};

/* Indexed value sent to the second trail and its sprite. */
u32 mootator_second_trail_values[2] = {
#include "data_inc/D_L01_00224878.inc"
};

/* Selected by upgrade when the Mootator activates. */
u32 mootator_activation_values[2] = {
#include "data_inc/D_L01_00224880.inc"
};

/* Charge added per update by weapon level. */
f32 mootator_charge_steps[8] = {
#include "data_inc/D_L01_00224888.inc"
};

/* Beam length by lock state and weapon level. */
f32 mootator_beam_ranges[16] = {
#include "data_inc/D_L01_002248A8.inc"
};

/* Local muzzle position transformed by the weapon matrix. */
Vec4 mootator_muzzle[1] = {
#include "data_inc/D_L01_002248E8.inc"
};

/* Target selection settings indexed by lock state. */
u8 mootator_aim_settings[72] = {
#include "data_inc/D_L01_002248F8.inc"
};

/* First sample passed to the activation sound call. */
u32 mootator_activation_sample[] = {
#include "data_inc/D_L01_00224940.inc"
};

/* Jump table of a switch in UpdateAmmoPickup. */
u32 switch_update_ammo_pickup[5] = {
#include "data_inc/D_L01_00225180.inc"
};

u32 D_L01_00225194[1] = {0}; /* D_L01_00225194 */

/* Gravity vector copied when throwing an ammo pickup. */
Vec3 ammo_pickup_gravity[1] = {
#include "data_inc/D_L01_00225198.inc"
};

/* Spread applied along the sideways direction at launch. */
f32 projectile_side_jitter[1] = {
#include "data_inc/D_L01_002251A4.inc"
};

/* Local launch positions indexed by pattern and shot. */
RynoShotPattern ryno_shot_patterns[2] = {
#include "data_inc/D_L01_00225FD8.inc"
};

/* Color arguments for the firing flashes. */
u32 ryno_flash_colors[4] = {
#include "data_inc/D_L01_00226080.inc"
};

/* Local point transformed to position the muzzle. */
VectorSlot ryno_muzzle[1] = {
#include "data_inc/D_L01_00226090.inc"
};

/* Shot count and target limit by level. */
u32 ryno_shot_counts[2] = {
#include "data_inc/D_L01_002260A0.inc"
};

/* Passed with the muzzle position to the sound routine. */
u32 ryno_activation_sample[4] = {
#include "data_inc/D_L01_002260A8.inc"
};

/* Scales the firing direction before launch. */
f32 ryno_direction_scales[2] = {
#include "data_inc/D_L01_002260B8.inc"
};

/* Settings passed to the target search with the muzzle position. */
u32 ryno_target_settings[40] = {
#include "data_inc/D_L01_002260C0.inc"
};

/* Local axis rotated when steering the projectile. */
Vec3 projectile_steering_axis[1] = {
#include "data_inc/D_L01_002261D8.inc"
};

u32 D_L01_002261E4[1] = {0}; /* D_L01_002261E4 */

/* Steering limit indexed by aim rate. */
u32 projectile_steering_limits[] = {
#include "data_inc/D_L01_002261E8.inc"
};

/* Help text shown on shield charger activation. */
char shield_charger_help[14] = {
#include "data_inc/D_L01_002269A0.inc"
};

u16 D_L01_002269AE[1] = {0}; /* D_L01_002269AE */

/* Initial point copied during the charger update. */
ShieldChargerData shield_charger_point[1] = {
#include "data_inc/D_L01_002269B0.inc"
};

/* Charge by level used at activation and during damage. */
f32 shield_charger_charge[8] = {
#include "data_inc/D_L01_00226A48.inc"
};

/* Local muzzle point also passed to the sound routine. */
VectorSlot shock_rocket_muzzle[1] = {
#include "data_inc/D_L01_00226C68.inc"
};

/* Local directions rotated for each shot. */
Vec3 shock_rocket_directions[4] = {
#include "data_inc/D_L01_00226C78.inc"
};

/* Direction indices by volley size and shot. */
u8 shock_rocket_patterns[16] = {
#include "data_inc/D_L01_00226CA8.inc"
};

/* Settings for the rocket target search. */
u32 shock_rocket_aim_settings[10] = {
#include "data_inc/D_L01_00226CB8.inc"
};

/* Search range for nearby chain targets by level. */
f32 shock_rocket_chain_ranges[8] = {
#include "data_inc/D_L01_00226DF0.inc"
};

/* Effect argument selected by projectile level. */
f32 aimed_projectile_effect_values[3] = {
#include "data_inc/D_L01_00226E10.inc"
};

/* First value passed to the chained hit effect. */
f32 chain_beam_effect_value[5] = {
#include "data_inc/D_L01_00226E1C.inc"
};

/* Sound data used when activating the Sproutomatic. */
u32 sproutomatic_activation_sample[4] = {
#include "data_inc/D_L01_00227770.inc"
};

/* Beam bands specify radii, height, speed and texture offset. */
u32 sproutomatic_bands[] = {
#include "data_inc/D_L01_00227780.inc"
};

/* Indexed probe records used for target collection. */
u8 suck_cannon_aim_records[72] = {
#include "data_inc/D_L01_002279A8.inc"
};

/* Default target search settings for a loaded cannon. */
u32 suck_cannon_default_aim[10] = {
#include "data_inc/D_L01_002279F0.inc"
};

/* Alternate target search settings for a loaded cannon. */
u32 suck_cannon_alternate_aim[10] = {
#include "data_inc/D_L01_00227A18.inc"
};

/* Target search range by cannon level. */
f32 suck_cannon_ranges[8] = {
#include "data_inc/D_L01_00227A40.inc"
};

/* Sound data used on cannon activation. */
u32 suck_cannon_activation_sample[4] = {
#include "data_inc/D_L01_00227A70.inc"
};

/* Local offsets scaled to position the burner flames. */
u32 burner_flame_offsets[46] = {
#include "data_inc/D_L01_00227C78.inc"
};

/* Beam settings include the hold time used for the next state. */
TeleporterBeamData teleporter_beam_settings[1] = {
#include "data_inc/D_L01_00228078.inc"
};

u32 D_L01_00229EC8[2] = {0}; /* D_L01_00229EC8 */

/* Jump table of a switch in UpdateWrench. */
u32 switch_update_wrench[63] = {
#include "data_inc/D_L01_00229ED0.inc"
};

/* Sample passed to the wrench activation sound call. */
WeaponSample wrench_activation_sample[1] = {
#include "data_inc/D_L01_0022A1F8.inc"
};

u32 D_L01_0022A204[1] = {0}; /* D_L01_0022A204 */

/* Template used by melee and thrown wrench effects. */
u32 wrench_effect_template[] = {
#include "data_inc/D_L01_0022A208.inc"
};

/* Indexed combat parameters read by group, row and column. */
ProjectileDamageData projectile_damage_rows[1] = {
#include "data_inc/D_L02_0022EDA0.inc"
};

/* Lookup table passed with an entry count of two. */
s32 projectile_transform_inputs[] = {
#include "data_inc/D_L02_00237038.inc"
};

WeaponConeStyleBlock weapon_trail_particle_style[1] = {
#include "data_inc/D_L03_002200E8.inc"
};

/* Segment endpoints are written before trail emission. */
WeaponTrailStyle weapon_trail_style[1] = {
#include "data_inc/D_L03_00220118.inc"
};

u32 D_L03_0022014C[1] = {
#include "data_inc/D_L03_0022014C.inc"
};

/* Style passed with the trail segment for sparks. */
u32 weapon_trail_spark_style[18] = {
#include "data_inc/D_L03_00220150.inc"
};

/* Start and end points written for spark emission. */
WeaponSparkData weapon_spark_segment[1] = {
#include "data_inc/D_L03_00220198.inc"
};

/* The gate uses a shared scale and separate part lists for its beam groups. */
GateBeamParts grind_rail_gate_beam_table[1] = {
#include "data_inc/D_L03_00220330.inc"
};

/* Sprite settings selected when the beam kind is clear. */
GuardPacket guard_beam_default_config[1] = {
#include "data_inc/D_L03_00221218.inc"
};

/* Sprite kind paired with the default beam settings. */
s32 guard_beam_default_kind[1] = {
#include "data_inc/D_L03_00221268.inc"
};

u32 D_L03_0022126C[1] = {0}; /* D_L03_0022126C */

/* Sprite settings selected when the beam kind is set. */
GuardPacket guard_beam_alternate_config[1] = {
#include "data_inc/D_L03_00221270.inc"
};

/* Sprite kind paired with the alternate beam settings. */
s32 guard_beam_alternate_kind[3] = {
#include "data_inc/D_L03_002212C0.inc"
};

/* Allocation source string for a table sized by count. */
char grindrail_bomb_allocation_file[38] = {
#include "data_inc/D_L03_0023AE40.inc"
};

/* List node setup passes this address to the initialiser. */
u8 grindrail_bomb_global_list_settings[40] = {
#include "data_inc/D_L03_0023AEE0.inc"
};

/* Object setup passes this address to the initialiser. */
GrindrailListSettingsWithResources grindrail_bomb_object_list_settings[1] = {
#include "data_inc/D_L03_0023AF08.inc"
};

/* Offset applied to both ends of the trail segment. */
VectorSlot kalidon_weapon_trail_offset[1] = {
#include "data_inc/D_L03_0023B180.inc"
};

/* Offset applied to both ends of the spark segment. */
VectorSlot kalidon_weapon_spark_offset[1] = {
#include "data_inc/D_L03_0023B190.inc"
};

/* Starts with the spark direction transformed by the weapon basis. */
KalidonOffsetWithResources weapon_trail_basis_direction[1] = {
#include "data_inc/D_L03_0023B1A0.inc"
};

/* Starts with the local position transformed by the rail gate. */
KalidonOffsetWithResources grindrail_gate_beam_local_point[1] = {
#include "data_inc/D_L03_0023B2D8.inc"
};

/* Streams flame using the missile flame phase. */
s32 vehicle_missile_flame_handle[1] = {
#include "data_inc/D_L04_0022272C.inc"
};

/* Kind selects a signed short for the shield hit response. */
s16 shield_bubble_hit_values[12] = {
#include "data_inc/D_L04_0023FC58.inc"
};

/* Spring parameters steer two horizontal axes before normalisation. */
HeadingSpringSettings vehicle_missile_swing_settings[1] = {
#include "data_inc/D_L04_00243C98.inc"
};

/* Jump table of a switch in UpdateSentryTurret. */
u32 switch_update_sentry_turret[7] = {
#include "data_inc/D_L06_002140D0.inc"
};

u32 D_L06_002140EC[1] = {0}; /* D_L06_002140EC */

/* Jump table of a switch in SetSentryTurretState. */
u32 switch_set_sentry_turret_state[6] = {
#include "data_inc/D_L06_002140F0.inc"
};

/* Shot times indexed by shot in the shorter sequence. */
f32 sentry_short_shot_times[2] = {
#include "data_inc/D_L06_00214180.inc"
};

/* Shot times indexed by shot in the longer sequence. */
f32 sentry_long_shot_times[5] = {
#include "data_inc/D_L06_00214188.inc"
};

/* Beam setup reads the kind and identifier. The bytes after the identifier are unclassified. */
BeamSourceStorage dreamtime_beam_preset[1] = {
#include "data_inc/D_L07_0021BD20.inc"
};

/* Beam setup reads the kind and identifier. The bytes after the identifier are unclassified. */
BeamSourceBlock raised_beam_preset[1] = {
#include "data_inc/D_L07_0021DC60.inc"
};

/* Beam setup reads the kind and identifier. The bytes after the identifier are unclassified. */
BeamSourceStorage level_beam_preset[1] = {
#include "data_inc/D_L07_0021DCA8.inc"
};

/* Pair of offsets applied before firing past the target. */
f32 dreamtime_beam_offset[2] = {
#include "data_inc/D_L07_002359E0.inc"
};

/* Path settings used to advance toward the goal. */
PathMotion shock_soldier_path[1] = {
#include "data_inc/D_L07_0023D5D8.inc"
};

/* Second damage parameter indexed by level. */
f32 shock_soldier_damage_second[4] = {
#include "data_inc/D_L07_0023D668.inc"
};

/* Effect shape passed with the reference vector. */
u32 shock_soldier_effect_shape[72] = {
#include "data_inc/D_L07_0023FE30.inc"
};

/* Used for movement checks during the soldier update. */
f32 shock_soldier_motion_settings[3] = {
#include "data_inc/D_L09_0020F660.inc"
};

/* Passed with both heading components to the turn routine. */
f32 shock_soldier_heading_settings[9] = {
#include "data_inc/D_L09_0020F66C.inc"
};

/* First impulse argument indexed by variant. */
f32 shock_soldier_impulse_scale[4] = {
#include "data_inc/D_L09_0020F6A0.inc"
};

/* Jump table of a switch in UpdateWeaponChange. */
u32 switch_update_weapon_change[13] = {
#include "data_inc/D_L16_001C1730.inc"
};

/* Jump table of a switch in UpdateBeeMine. */
u32 switch_update_bee_mine_2[9] = {
#include "data_inc/D_L16_001D0E50.inc"
};

/* Jump table of a switch in UpdateWrench. */
u32 switch_update_wrench_2[63] = {
#include "data_inc/D_L16_001D9110.inc"
};

/* Cached configuration used to locate turret instances. */
DataAddress player_turret_manager[1] = {0}; /* D_L17_001B1564 */

/* Transformed to place the shot when the barrel flag is set. */
Vec4 mounted_alternate_muzzle[1] = {
#include "data_inc/D_L17_001C8710.inc"
};

/* Transformed to place the shot when the barrel flag is clear. */
Vec4 mounted_default_muzzle[1] = {
#include "data_inc/D_L17_001C8720.inc"
};

/* First byte blocks the mine update when set. */
u8 race_mine_update_disabled[12] = {
#include "data_inc/D_L22_001660CC.inc"
};

/* Source path passed to the mine effect allocator. */
char race_mine_allocation_path[34] = {
#include "data_inc/D_L22_00178788.inc"
};
