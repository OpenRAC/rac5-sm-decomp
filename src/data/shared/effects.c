DebrisRanges debris_effect_settings[1] = {
#include "data_inc/D_L01_001F44F8.inc"
};

/* Guards the timed emitter start on the upgrade screen. */
u8 upgrade_emitter_started[1] = {0}; /* D_L01_001F455C */

/* Reset builds the handle used for bursts at an object position. */
u32 player_burst_handle[1] = {
#include "data_inc/D_L01_001F45F0.inc"
};

/* Reset builds the handle used for animation effects. */
s32 player_animation_effect_handle[1] = {
#include "data_inc/D_L01_001F45F4.inc"
};

/* Reset builds the handle used with the second effect buffer. */
s32 player_slot_effect_handle[1] = {
#include "data_inc/D_L01_001F45F8.inc"
};

/* Effect handle used for the narrower angular interval. */
DataAddress hover_effect_primary[1] = {
#include "data_inc/D_L01_001F47CC.inc"
};

/* Effect handle used for the wider angular interval. */
DataAddress hover_effect_secondary[1] = {
#include "data_inc/D_L01_001F47D0.inc"
};

/* Route setup clears the timer decremented during wind effects. */
s32 wind_particle_countdown[1] = {0}; /* D_L01_001F48D4 */

/* Ribbon processing saves a segment index in the leading word. */
u32 ribbon_segment_index[3] = {
#include "data_inc/D_L01_001F4A64.inc"
};

/* Reset clears the pool and allocation marks the first unused slot. */
EffectPoolSlot effect_pool_slots[64] = {0}; /* D_L01_001F4A70 */

/* Reset clears the count and allocation checks it against the slot capacity. */
u32 effect_pool_count[3] = {
#include "data_inc/D_L01_001F6070.inc"
};

/* Cached group used to request smoke particles. */
s32 particle_smoke_group[1] = {
#include "data_inc/D_L01_001F607C.inc"
};

/* Cached group used to request cloud particles. */
s32 particle_cloud_group[1] = {
#include "data_inc/D_L01_001F6080.inc"
};

/* Cached group used to request dust particles. */
s32 particle_dust_group[1] = {
#include "data_inc/D_L01_001F6084.inc"
};

/* Cached group used to request glare particles. */
s32 particle_glare_group[5] = {
#include "data_inc/D_L01_001F6088.inc"
};

/* First particle group requested along each bone. */
s32 bone_trail_primary_group[1] = {
#include "data_inc/D_L01_001F609C.inc"
};

/* Second group supplies smaller particles turning the other way. */
s32 bone_trail_secondary_group[1] = {
#include "data_inc/D_L01_001F60A0.inc"
};

/* Created only when the cached particle handle is invalid. */
s32 bone_trail_group_c[1] = {
#include "data_inc/D_L01_001F60A4.inc"
};

/* Optional spark requests use this group. */
s32 bone_trail_spark_group[3] = {
#include "data_inc/D_L01_001F60A8.inc"
};

/* Bounds and indexes the active timed effect records. */
u32 timed_effect_count[1] = {0}; /* D_L01_001F60B4 */

/* Created on demand and passed with the angle and tag. */
s32 cached_effect_handle[3] = {
#include "data_inc/D_L01_001F60C8.inc"
};

/* Particle group attached to the strip subobject. */
s32 dome_strip_group[1] = {
#include "data_inc/D_L01_001F60D4.inc"
};

/* Particle group attached to the dome object for rings. */
s32 dome_ring_group[2] = {
#include "data_inc/D_L01_001F60DC.inc"
};

/* The sparkle allocator checks capacity before incrementing the count. */
u32 sparkle_effect_count[1] = {0}; /* D_L01_001F60EC */

/* Setup sets the flag checked by the sparkle effect. */
u8 sparkle_effect_enabled[16] = {
#include "data_inc/D_L01_001F60F4.inc"
};

/* Guards the call to particle setup */
s8 particle_setup_done[1] = {0}; /* D_L01_001F6394 */

u8 D_L01_001F6395[3] = {0}; /* D_L01_001F6395 */

/* Leading pointer tracks the particle currently being processed */
AddressBlock52 active_particle_state[1] = {
#include "data_inc/D_L01_001F6398.inc"
};

/* Line particle emission tests whether the update flag is clear */
u8 particle_update_flag[1] = {0}; /* D_L01_001F6464 */

u8 D_L01_001F6465[3] = {0}; /* D_L01_001F6465 */

/* First word caches the last particle record index */
s32 particle_record_hint[3] = {
#include "data_inc/D_L01_001F6468.inc"
};

/* First word selects particle views by bit */
u32 particle_view_mask[11] = {
#include "data_inc/D_L01_001F6474.inc"
};

/* Decaying scale adjustment for the counter icon */
f32 counter_icon_pulse[2] = {0}; /* D_L01_001FC998 */

/* Start of the material table indexed by the effect renderer. */
EffectRecordHeader effect_record_table_start[1] = {
#include "data_inc/D_L01_00206918.inc"
};

/* Supplies rotation data for pickups and indexed turns for pieces. */
u32 armor_pickup_effect[] = {
#include "data_inc/D_L01_00206920.inc"
};

/* Passed to the effect setup call with a local buffer. */
s32 D_L01_00206A44[1] = {
#include "data_inc/D_L01_00206A44.inc"
};

/* Stores the setup result used when allocating a drifting effect. */
s32 drifting_effect_handle[1] = {
#include "data_inc/D_L01_00206A48.inc"
};

/* Emitter parameters selected by exhaust index. */
u8 ship_exhaust_settings[780] = {
#include "data_inc/D_L01_00206A70.inc"
};

/* The group adjusts and mirrors the depth for paired glows. */
Vec3 glow_group_offset[1] = {
#include "data_inc/D_L01_00206EC0.inc"
};

u32 D_L01_00206ECC[1] = {0}; /* D_L01_00206ECC */

/* Mirrored in depth for a pair of glows. */
Vec3 glow_group_pair_offset[1] = {
#include "data_inc/D_L01_00206ED0.inc"
};

u32 D_L01_00206EDC[1] = {0}; /* D_L01_00206EDC */

/* Shared pool passed to the glow creation calls. */
u32 glow_group_pool[1] = {
#include "data_inc/D_L01_00206EE0.inc"
};

/* Submitted with the outer quad. */
u32 layered_glow_outer_descriptor[1] = {
#include "data_inc/D_L01_00206EE4.inc"
};

/* Submitted with the core quad. */
u32 layered_glow_core_descriptor[1] = {
#include "data_inc/D_L01_00206EE8.inc"
};

/* Submitted with the final inset quad. */
u32 layered_glow_inner_descriptor[3] = {
#include "data_inc/D_L01_00206EEC.inc"
};

/* The selected multiplier scales the table value before conversion. */
IndexedMultipliers indexed_scale_factors[1] = {
#include "data_inc/D_L01_00206F18.inc"
};

/* Initialized during level setup and used at the agent position. */
u32 agent_of_doom_effect[1] = {0}; /* D_L01_0020710C */

/* Updated with a resource index and passed to the fading burst. */
u32 spike_burst_descriptor[] = {
#include "data_inc/D_L01_0020718C.inc"
};

/* Initialized before use in the bolt flash call. */
u32 bolt_flash_settings[4] = {
#include "data_inc/D_L01_002073B8.inc"
};

/* Initialized before use in the bolt trail call. */
u32 bolt_trail_settings[13] = {
#include "data_inc/D_L01_002073C8.inc"
};

/* Resolved on demand and passed to the bolt spawn helper. */
u32 bolt_crank_effect[] = {
#include "data_inc/D_L01_0020740C.inc"
};

/* Passed as a float array alongside the item and its state. */
f32 debris_effect_parameters[5] = {
#include "data_inc/D_L01_00207478.inc"
};

/* Bounds the loop that spawns debris. */
u32 debris_burst_count[] = {
#include "data_inc/D_L01_00207490.inc"
};

/* Created during setup and used at the piece position. */
s32 debris_piece_effect[1] = {
#include "data_inc/D_L01_002074AC.inc"
};

/* Tracks an object until a flag test clears it. */
DataAddress footstep_trail_owner[1] = {0}; /* D_L01_002074B0 */

/* Counts updates until the handler reaches its threshold. */
u32 footstep_trail_counter[1] = {0}; /* D_L01_002074B4 */

/* Detects a change that resets the update counter. */
s32 footstep_trail_epoch[3] = {
#include "data_inc/D_L01_002074B8.inc"
};

/* Passed with the size and parameters from the object definition. */
u32 cranked_object_effect[] = {
#include "data_inc/D_L01_002074C4.inc"
};

/* Object teardown converts the leading float to an effect handle. */
u32 end_effect_handle[] = {
#include "data_inc/D_L01_0020763C.inc"
};

/* First cached explosion particle group. */
s32 electric_explosion_first_particles[1] = {
#include "data_inc/D_L01_0020766C.inc"
};

/* First cached explosion glow group. */
s32 electric_explosion_first_glow[1] = {
#include "data_inc/D_L01_00207670.inc"
};

/* Second cached explosion particle group. */
s32 electric_explosion_second_particles[1] = {
#include "data_inc/D_L01_00207674.inc"
};

/* Second cached explosion glow group. */
s32 electric_explosion_second_glow[1] = {
#include "data_inc/D_L01_00207678.inc"
};

/* Third cached explosion particle group. */
s32 electric_explosion_third_particles[1] = {
#include "data_inc/D_L01_0020767C.inc"
};

/* Cached handle used with the explosion emitter. */
s32 electric_explosion_emitter[4] = {
#include "data_inc/D_L01_00207680.inc"
};

/* Electroshock passes the leading handle to ribbon setup. */
u32 electroshock_ribbon[] = {
#include "data_inc/D_L01_002077C4.inc"
};

/* Handle shared by both trail state blocks. */
s32 bee_trail_handle[1] = {
#include "data_inc/D_L01_002077E8.inc"
};

u32 D_L01_002077EC[1] = {0}; /* D_L01_002077EC */

/* Default trail style for the bee. */
u32 bee_trail_normal[10] = {
#include "data_inc/D_L01_002077F0.inc"
};

/* Trail style selected for the upgraded bee. */
u32 bee_trail_upgraded[10] = {
#include "data_inc/D_L01_00207818.inc"
};

/* Bee update passes this trail style in state six. */
u32 bee_trail_enabled_style[10] = {
#include "data_inc/D_L01_00207840.inc"
};

/* Bee update selects this trail style after the target check. */
u32 bee_trail_disabled_style[10] = {
#include "data_inc/D_L01_00207868.inc"
};

/* Particle pair creation uses the first word for the second particle. */
s32 bee_particle_mode[] = {
#include "data_inc/D_L01_00207890.inc"
};

/* The flying car selects particle effects through this table pointer. */
DataAddress flying_car_effect_table[1] = {0}; /* D_L01_002079AC */

/* Particle code reads a stream pointer. */
DataAddress random_particle_streams[1] = {0}; /* D_L01_002079BC */

/* Path emission indexes the allocated effect table through this pointer. */
DataAddress path_effect_table[1] = {0}; /* D_L01_002079CC */

/* Flying car code uses the first word as a count. */
u32 path_effect_count[] = {
#include "data_inc/D_L01_002079D0.inc"
};

/* Effect handle stored as a float and converted back for the key. */
f32 gravity_crystal_effect_key[1] = {
#include "data_inc/D_L01_00207A34.inc"
};

/* Crystal shutdown converts the leading float for burst emission. */
u32 gravity_crystal_burst_handle[] = {
#include "data_inc/D_L01_00207A38.inc"
};

/* Referenced at the end of the first effect definition. */
EffectDefinitionRow effect_definition_rows_1[4] = {
#include "data_inc/D_L01_00207C00.inc"
};

/* Referenced at the end of the second effect definition. */
EffectDefinitionRow effect_definition_rows_2[4] = {
#include "data_inc/D_L01_00207CE0.inc"
};

/* Referenced at the end of the third effect definition. */
EffectDefinitionRow effect_definition_rows_3[4] = {
#include "data_inc/D_L01_00207DC0.inc"
};

/* Referenced at the end of the fourth effect definition. */
EffectDefinitionRow effect_definition_rows_4[4] = {
#include "data_inc/D_L01_00207EA0.inc"
};

/* Position copied before cloud emission. */
Vec3 secondary_cloud_position[1] = {0}; /* D_L01_00208040 */

u32 D_L01_0020804C[1] = {0}; /* D_L01_0020804C */

/* Effect passed with the cloud position. */
CloudEmissionSettings secondary_cloud_effect[1] = {
#include "data_inc/D_L01_00208050.inc"
};

/* Color settings passed to spark emission. */
SparkColorEnvelope secondary_spark_effect[1] = {
#include "data_inc/D_L01_002080A8.inc"
};

/* Auxiliary data referenced by the effect definition. */
DefinitionGradientKeys effect_definition_gradient_keys[1] = {
#include "data_inc/D_L01_002080F0.inc"
};

/* Setup computes vector differences before use by the emitter. */
EmitterVectors shared_emitter_vectors[1] = {
#include "data_inc/D_L01_002081B8.inc"
};

/* Packed word patched before the resource lookup. */
u32 shared_effect_descriptor[1] = {
#include "data_inc/D_L01_002081F4.inc"
};

/* First effect definition points here near its start. */
EffectDefinitionPart effect_definition_parts_1[2] = {
#include "data_inc/D_L01_00208210.inc"
};

/* Second effect definition points here near its start. */
EffectDefinitionPart effect_definition_parts_2[2] = {
#include "data_inc/D_L01_00208270.inc"
};

/* Third effect definition points here near its start. */
EffectDefinitionPart effect_definition_parts_3[2] = {
#include "data_inc/D_L01_002082D0.inc"
};

/* Fourth effect definition points here near its start. */
EffectDefinitionPart effect_definition_parts_4[3] = {
#include "data_inc/D_L01_00208330.inc"
};

/* Effect definition stores a pointer to this block. */
EffectDefinitionPart effect_definition_shared_part[1] = {
#include "data_inc/D_L01_002083C0.inc"
};

/* Random seed saved as a float for secondary particles. */
f32 secondary_particle_seed[1] = {
#include "data_inc/D_L01_00208590.inc"
};

/* Next emission threshold includes a random delay. */
u32 secondary_particle_deadline[] = {
#include "data_inc/D_L01_00208594.inc"
};

/* Waterfall emitter called with nonzero angles. */
s32 waterfall_wide_emitter[1] = {
#include "data_inc/D_L01_002085D8.inc"
};

/* Waterfall emitter called with zero angles. */
s32 waterfall_straight_emitter[1] = {
#include "data_inc/D_L01_002085DC.inc"
};

/* Waterfall emitter passed a position and object axis. */
s32 waterfall_axis_emitter[1] = {
#include "data_inc/D_L01_002085E0.inc"
};

/* Sound setup stores a resolved pointer at the start. */
u32 linked_effect_counter[] = {
#include "data_inc/D_L01_0020870C.inc"
};

/* Cone spark emission converts the leading float to a key. */
u32 cone_spark_key[] = {
#include "data_inc/D_L01_0020877C.inc"
};

ShortGradientKeys mutant_cow_decal_keys[1] = {
#include "data_inc/D_L01_002087C0.inc"
};

/* The decal curve holds limits and key data. The last word is unidentified. */
GradientCurveStorage mutant_cow_decal_curve[1] = {
#include "data_inc/D_L01_00208830.inc"
};

ShortGradientKeys mutant_cow_alt_decal_keys[1] = {
#include "data_inc/D_L01_00208868.inc"
};

/* Start and range limits for the alternate mutant cow curve. */
GradientLimits mutant_cow_alt_decal_limits[1] = {
#include "data_inc/D_L01_002088D8.inc"
};

u32 D_L01_002088E8[1] = {
#include "data_inc/D_L01_002088E8.inc"
};

GradientCurveTail mutant_cow_alt_curve_tail[1] = {
#include "data_inc/D_L01_002088EC.inc"
};

/* Settings shared by the first pair of actor components. */
f32 paired_effect_first_parameters[6] = {
#include "data_inc/D_L01_00208920.inc"
};

/* Settings shared by the second pair of actor components. */
f32 paired_effect_second_parameters[5] = {
#include "data_inc/D_L01_00208938.inc"
};

/* Handle shared by the first pair of actor components. */
DataAddress paired_effect_first_context[1] = {
#include "data_inc/D_L01_0020894C.inc"
};

/* Handle shared by the second pair of actor components. */
DataAddress paired_effect_second_context[1] = {
#include "data_inc/D_L01_00208950.inc"
};

/* Table insertion uses the leading word as a running index. */
AppendCountStorage keyed_append_count[1] = {
#include "data_inc/D_L01_00208954.inc"
};

/* Particle setup stores this address in the first descriptor. */
Vec4 pickup_effect_plane_position[1] = {
#include "data_inc/D_L01_00208970.inc"
};

/* Particle setup stores this address in the second descriptor. */
Vec4 pickup_particle_velocities[5] = {
#include "data_inc/D_L01_00208980.inc"
};

Vec3 pickup_particle_positions[5] = {
#include "data_inc/D_L01_002089D0.inc"
};

/* Health pickup update tests and clears the leading flag. */
u8 pickup_effect_latch[] = {
#include "data_inc/D_L01_00208A0C.inc"
};

/* Selects the entry used to create the ship effect. */
s32 ship_effect_index[1] = {
#include "data_inc/D_L01_00208AAC.inc"
};

/* Effect passed with a joint and its storage. */
u32 ship_joint_effect[1] = {0}; /* D_L01_00208AB0 */

/* Projectile emission uses the handle at the start. */
s32 impact_trail_emitter[] = {
#include "data_inc/D_L01_00208C04.inc"
};

/* Band setup creates a handle when the previous one is not positive. */
u32 effect_band[] = {
#include "data_inc/D_L01_00208DA8.inc"
};

/* Guards setup on the first call. */
u8 effect_setup_latch[] = {
#include "data_inc/D_L01_00208FFC.inc"
};

/* Sprite drawing uses the patched texture at the start. */
SpriteDescriptorStorage object_effect_descriptor[1] = {
#include "data_inc/D_L01_00209024.inc"
};

/* Setup stores a handle at the same offset in three records. */
s32 effect_source_records[] = {
#include "data_inc/D_L01_00209030.inc"
};

/* Packed key used to populate the three records. */
s32 effect_source_descriptor[] = {
#include "data_inc/D_L01_002090FC.inc"
};

/* Contact effect registration saves its group handle here. */
u32 contact_mark_group[1] = {
#include "data_inc/D_L01_0020910C.inc"
};

/* Registration result copied into the effect tail. */
u32 contact_mark_particle_handle[1] = {
#include "data_inc/D_L01_00209110.inc"
};

/* Pool handle created during particle setup. */
u32 contact_mark_secondary_handle[1] = {
#include "data_inc/D_L01_00209114.inc"
};

ShortGradientKeys contact_mark_keys[1] = {
#include "data_inc/D_L01_00209118.inc"
};

/* The effect uses limits and keys to compute the start and range steps. */
GradientCurve contact_mark_curve[1] = {
#include "data_inc/D_L01_00209188.inc"
};

/* The range helper squares the first two floats and stores the scaled difference. */
u32 contact_mark_range[] = {
#include "data_inc/D_L01_002091A8.inc"
};

/* Effect group used with the object and its contact. */
u32 alternate_contact_mark_group[1] = {
#include "data_inc/D_L01_002091C4.inc"
};

ShortGradientKeys alternate_contact_mark_keys[1] = {
#include "data_inc/D_L01_002091C8.inc"
};

/* The effect uses limits and keys to compute the start and range steps. */
GradientCurve alternate_contact_mark_curve[1] = {
#include "data_inc/D_L01_00209238.inc"
};

/* The range helper squares the first two floats and stores the scaled difference. */
u32 alternate_contact_mark_range[] = {
#include "data_inc/D_L01_00209258.inc"
};

/* The range helper squares the first two floats and stores the scaled difference. */
u32 mutant_cow_decal_range[5] = {
#include "data_inc/D_L01_00209280.inc"
};

/* Second handle written during paired effect registration. */
s32 sludge_secondary_group[1] = {
#include "data_inc/D_L01_00209294.inc"
};

/* First handle also guards shared effect registration. */
s32 sludge_primary_group[1] = {
#include "data_inc/D_L01_00209298.inc"
};

/* Registered handle passed with both effect settings. */
s32 shared_decal_group[1] = {
#include "data_inc/D_L01_0020929C.inc"
};

/* Group handle returned during contact mark registration. */
u32 shared_contact_group[1] = {
#include "data_inc/D_L01_002092A0.inc"
};

/* Registered handle copied into the effect tail. */
s32 shared_contact_particle_handle[1] = {
#include "data_inc/D_L01_002092A4.inc"
};

ShortGradientKeys shared_contact_keys[1] = {
#include "data_inc/D_L01_002092A8.inc"
};

/* The effect uses limits and keys to compute the start and range steps. */
GradientCurve shared_contact_curve[1] = {
#include "data_inc/D_L01_00209318.inc"
};

/* Squared range shared by contact marks and ray decals. */
SquaredDiscRange shared_contact_range[1] = {
#include "data_inc/D_L01_00209338.inc"
};

EffectGradientKey shared_decal_keys[4] = {
#include "data_inc/D_L01_00209348.inc"
};

/* The effect uses limits and keys to compute the start and range steps. */
GradientCurve shared_decal_curve[1] = {
#include "data_inc/D_L01_002093D8.inc"
};

/* Start and range limits for the alternate emission curve. */
GradientLimits alternate_decal_limits[1] = {
#include "data_inc/D_L01_002093F8.inc"
};

u32 D_L01_00209408[1] = {
#include "data_inc/D_L01_00209408.inc"
};

GradientCurveTail alternate_decal_curve_tail[1] = {
#include "data_inc/D_L01_0020940C.inc"
};

MarkGradientKeys mark_effect_keys[1] = {
#include "data_inc/D_L01_00209438.inc"
};

/* The effect uses limits and keys to compute the start and range steps. */
GradientCurve mark_effect_curve[1] = {
#include "data_inc/D_L01_00209610.inc"
};

/* The range helper squares the first two floats and stores the scaled difference. */
SquaredDiscRange mark_effect_range[1] = {
#include "data_inc/D_L01_00209630.inc"
};

/* Cached particle group for the mark effect. */
u32 mark_effect_particle_handle[1] = {
#include "data_inc/D_L01_00209640.inc"
};

/* Mark group created if its handle is unset. */
u32 mark_effect_group[] = {
#include "data_inc/D_L01_00209644.inc"
};

/* Registered handle passed with the supplied value. */
s32 particle_record_handle[1] = {
#include "data_inc/D_L01_00209664.inc"
};

/* Particle creation reads the leading handle. */
s32 particle_plane_handle[] = {
#include "data_inc/D_L01_00209668.inc"
};

u32 D_L01_0020967C[1] = {0}; /* D_L01_0020967C */

EffectGradientKey decal_cells_first_keys[4] = {
#include "data_inc/D_L01_00209680.inc"
};

EffectGradientKey decal_cells_second_keys[4] = {
#include "data_inc/D_L01_00209710.inc"
};

/* The effect uses limits and keys to compute the start and range steps. */
GradientCurve decal_cells[6] = {
#include "data_inc/D_L01_002097A0.inc"
};

/* Decal request uses the squared range at the start. */
u32 decal_request_data[] = {
#include "data_inc/D_L01_00209860.inc"
};

EffectGradientKey surface_mark_keys[4] = {
#include "data_inc/D_L01_00209880.inc"
};

/* The effect uses limits and keys to compute the start and range steps. */
GradientCurve surface_mark_parameters[1] = {
#include "data_inc/D_L01_00209910.inc"
};

/* Surface mark request uses the squared range at the start. */
u32 surface_mark_range[] = {
#include "data_inc/D_L01_00209930.inc"
};

/* One transform index for each exhaust. */
s32 exhaust_joint_indices[2] = {
#include "data_inc/D_L01_0020DAB0.inc"
};

/* Effect count sets the stride between the two exhausts. */
u32 exhaust_effect_config[14] = {
#include "data_inc/D_L01_0020DAD0.inc"
};

/* Starts with count and angle limits for a particle burst. */
u32 direction_effect[46] = {
#include "data_inc/D_L01_0020DBE8.inc"
};

/* Jump table of a switch in ConsumeEffectState. */
u32 switch_consume_effect_state[6] = {
#include "data_inc/D_L01_0020ED10.inc"
};

/* Spring parameters for the ribbon position and speed. */
MotionSpring ribbon_position_spring[1] = {
#include "data_inc/D_L01_0020F080.inc"
};

u32 D_L01_0020F08C[1] = {0}; /* D_L01_0020F08C */

/* Passed with the clipped trail segment. */
TrailParticleStorage trail_surface_particle[1] = {
#include "data_inc/D_L01_0020F090.inc"
};

/* Passed to the effect routine with an object or matrix. */
ExplosionColorStorage explosion_particle_colors[1] = {
#include "data_inc/D_L01_0020F230.inc"
};

/* Controls the density and appearance of particles along bones. */
BoneTrailSettings actor_bone_trail_settings[1] = {
#include "data_inc/D_L01_0020F330.inc"
};

/* Controls the chance and appearance of sparks along bones. */
BoneSparkSettings actor_bone_spark_settings[1] = {
#include "data_inc/D_L01_0020F360.inc"
};

/* Passed with the body when starting a sparkle effect. */
char player_sparkle_argument[2] = {
#include "data_inc/D_L01_0020F6C8.inc"
};

u16 D_L01_0020F6CA[15] = {
#include "data_inc/D_L01_0020F6CA.inc"
};

/* Allocation site for slots and pages. */
char particle_pages_alloc_source[15] = {
#include "data_inc/D_L01_002108B0.inc"
};

u8 D_L01_002108BF[17] = {
#include "data_inc/D_L01_002108BF.inc"
};

/* Allocation site for the result buffer. */
char particle_result_alloc_source[15] = {
#include "data_inc/D_L01_002108D0.inc"
};

u8 D_L01_002108DF[1] = {0}; /* D_L01_002108DF */

/* Particle packing selects a limit by kind. */
s32 particle_mode_limits[4] = {
#include "data_inc/D_L01_002108E0.inc"
};

/* The low two bits select an entry near the start. */
ParticleDefaultWithResources particle_record_defaults[1] = {
#include "data_inc/D_L01_002108F0.inc"
};

/* The surface particle builder reads an axis vector at the start. */
ParticleAxisStorage surface_particle_axis[1] = {
#include "data_inc/D_L01_00215B68.inc"
};

/* Controls launch speed spread gravity and lift. */
ArcSettings arc_particle_defaults[1] = {
#include "data_inc/D_L01_00216CF0.inc"
};

/* Used to clear vectors and reset camera state. */
Vec4 shared_zero_vector[1] = {0}; /* D_L01_00217E78 */

/* First vector passed with the glow owner. */
Vec3 glow_group_first_offset[1] = {
#include "data_inc/D_L01_00218148.inc"
};

u32 D_L01_00218154[1] = {0}; /* D_L01_00218154 */

/* Second vector passed with the glow owner. */
Vec3 glow_group_second_offset[1] = {
#include "data_inc/D_L01_00218158.inc"
};

u32 D_L01_00218164[1] = {0}; /* D_L01_00218164 */

/* Glow groups read opacity words and glow drawing reads the final pair as lengths. */
u32 glow_group_target_alpha[8] = {
#include "data_inc/D_L01_00218168.inc"
};

/* Style index selects trail and shadow appearance. */
AnimationTrailStyle animation_trail_styles[8] = {
#include "data_inc/D_L01_00218290.inc"
};

/* The trail index selects points and segments with their frame and fade controls. */
TrailFrames animation_trails[4] = {
#include "data_inc/D_L01_00218310.inc"
};

VectorSlot animation_trail_points_0[36] = {
#include "data_inc/D_L01_002183A0.inc"
};

VectorSlot animation_trail_points_1[38] = {
#include "data_inc/D_L01_002185E0.inc"
};

VectorSlot animation_trail_points_2[36] = {
#include "data_inc/D_L01_00218840.inc"
};

VectorSlot animation_trail_points_3[36] = {
#include "data_inc/D_L01_00218A80.inc"
};

u8 animation_trail_segment_counts_0[8] = {
#include "data_inc/D_L01_00218CC0.inc"
};

u8 animation_trail_segment_counts_1[8] = {
#include "data_inc/D_L01_00218CC8.inc"
};

u8 animation_trail_segment_counts_2[8] = {
#include "data_inc/D_L01_00218CD0.inc"
};

TrailSegmentStorage animation_trail_segment_counts_3[1] = {
#include "data_inc/D_L01_00218CD8.inc"
};

/* Address stored in the effect parameter record. */
EffectSetupData effect_setup_parameters[1] = {
#include "data_inc/D_L01_0021B5F8.inc"
};

/* Follower particles spawned for the ring effect. */
EffectSlotConfig agent_ring_particles[1] = {
#include "data_inc/D_L01_0021B630.inc"
};

/* Resource names follow the settings. */
SplashRows splash_damage_row_indices[1] = {
#include "data_inc/D_L01_0021B668.inc"
};

/* Transformed by the object to place the burst. */
Vec3 agent_burst_offset[1] = {
#include "data_inc/D_L01_0021B788.inc"
};

u32 D_L01_0021B794[1] = {0}; /* D_L01_0021B794 */

/* One key is read per spawned part. */
s32 agent_burst_keys[3] = {
#include "data_inc/D_L01_0021B798.inc"
};

/* Four inputs for the first spin channel. */
f32 hit_effect_first_spin[4] = {
#include "data_inc/D_L01_0021B908.inc"
};

/* Resource names follow the settings. */
SpinSteps hit_spark_spin_steps[1] = {
#include "data_inc/D_L01_0021B918.inc"
};

/* The follower effect uses the count and color limits after the particle ranges. */
EffectSlotConfig follower_effect_settings[1] = {
#include "data_inc/D_L01_0021C618.inc"
};

/* Model key for each piece of the debris burst. */
s32 bee_debris_models[3] = {
#include "data_inc/D_L01_0021C970.inc"
};

u32 D_L01_0021C97C[1] = {0}; /* D_L01_0021C97C */

/* Passed with the item state during debris updates. */
DebrisMotion bee_debris_update_settings[1] = {
#include "data_inc/D_L01_0021C980.inc"
};

/* Passed with each debris velocity at launch. */
DebrisLaunch bee_debris_launch_settings[1] = {
#include "data_inc/D_L01_0021C998.inc"
};

/* Resource names follow the settings. */
DebrisOffsets debris_velocity_offsets[1] = {
#include "data_inc/D_L01_0021C9B0.inc"
};

/* Resource names follow the settings. */
DebrisThrowNames thrown_debris_ranges[1] = {
#include "data_inc/D_L01_0021E688.inc"
};

/* One spawn key for each of the four pieces. */
u32 break_piece_keys[4] = {
#include "data_inc/D_L01_0021ED40.inc"
};

/* Local spawn position for each broken piece. */
Vec3 break_piece_offsets[4] = {
#include "data_inc/D_L01_0021ED50.inc"
};

/* Side components indexed by broken piece. */
Vec2 break_piece_sides[4] = {
#include "data_inc/D_L01_0021ED80.inc"
};

/* Surface particle emitted at the center of the break. */
BreakSurfaceParticle break_center_effect[1] = {
#include "data_inc/D_L01_0021EE00.inc"
};

/* The slot effect chooses a height between the configured limits. */
HeightEffect slot_height_effect[1] = {
#include "data_inc/D_L01_0021EE38.inc"
};

/* Particle type for the bursts emitted by the object. */
BurstParticleType object_end_burst_particles[1] = {
#include "data_inc/D_L01_0021FE00.inc"
};

/* Resource names follow the settings. */
StreakData electric_explosion_streak_config[1] = {
#include "data_inc/D_L01_00220558.inc"
};

/* Particle type for the bursts emitted by the gravity crystal. */
BurstParticleType gravity_crystal_burst_particles[1] = {
#include "data_inc/D_L01_00221F70.inc"
};

/* Transformed into the position row of the spawn matrix. */
Vec4 debris_local_spawn_point[1] = {
#include "data_inc/D_L01_002220D8.inc"
};

/* Resource names follow the settings. */
u32 shrapnel_particle_emitter[] = {
#include "data_inc/D_L01_00222138.inc"
};

/* Jump table of a switch in ThrowSparkBurst. */
u32 switch_throw_spark_burst[1] = {
#include "data_inc/D_L01_00224600.inc"
};

/* Burst parameters used by the area attack. */
u32 stomp_burst_parameters[42] = {
#include "data_inc/D_L01_00224A60.inc"
};

/* Supplies the parameter pointer in a burst request. */
AnchorBurstData anchor_particle_burst_data[1] = {
#include "data_inc/D_L01_00224B98.inc"
};

/* Parameters for the first burst at the end of the effect. */
u32 fading_effect_first_burst[10] = {
#include "data_inc/D_L01_00224CB0.inc"
};

/* Parameters for the second burst at the end of the effect. */
u32 fading_effect_second_burst[40] = {
#include "data_inc/D_L01_00224CD8.inc"
};

/* First parameter pointer used by the health pickup pulse. */
u32 health_pickup_first_burst[10] = {
#include "data_inc/D_L01_00225398.inc"
};

/* Second parameter pointer used by the health pickup pulse. */
u32 health_pickup_second_burst[38] = {
#include "data_inc/D_L01_002253C0.inc"
};

/* Jump table of a switch in UpdateArmorEffects. */
u32 switch_update_armor_effects[12] = {
#include "data_inc/D_L01_002254D0.inc"
};

/* Body joint indices used to position armor effects. */
s32 armor_effect_joints[14] = {
#include "data_inc/D_L01_00225568.inc"
};

/* Jump table of a switch in PlayHitEffect. */
u32 switch_play_hit_effect[6] = {
#include "data_inc/D_L01_00226A30.inc"
};

/* Effect value selected by hit kind. */
s32 hit_effect_values[36] = {
#include "data_inc/D_L01_00226A68.inc"
};

/* Settings used with the teleporter effect point. */
u32 teleporter_effect_settings[6] = {
#include "data_inc/D_L01_00228060.inc"
};

/* Name passed to the lookup that caches the returned handle. */
char linked_action_effect_path[14] = {
#include "data_inc/D_L01_002288B8.inc"
};

/* Local point transformed to locate the debris center. */
f32 debris_local_center[4] = {
#include "data_inc/D_L01_00229268.inc"
};

/* Spawn key selected for each piece. */
s32 debris_spawn_keys[4] = {
#include "data_inc/D_L01_00229278.inc"
};

/* Flight settings include a lifetime threshold for the trail. */
f32 shrapnel_trail_flight[6] = {
#include "data_inc/D_L01_00229288.inc"
};

/* Launch settings passed with each debris direction. */
u32 debris_launch_settings[6] = {
#include "data_inc/D_L01_002292A0.inc"
};

/* Attachment index used to place each piece. */
s32 debris_attachment_indices[4] = {
#include "data_inc/D_L01_002292B8.inc"
};

/* Particle parameters applied at sampled trail points. */
u32 fragment_trail_particles[46] = {
#include "data_inc/D_L01_002297B0.inc"
};

/* Copied into the first vector of the emitter record. */
Vec4 static_emitter_first_vector[1] = {
#include "data_inc/D_L01_0022A440.inc"
};

/* Copied into the second vector of the emitter record. */
Vec4 static_emitter_second_vector[1] = {
#include "data_inc/D_L01_0022A468.inc"
};

/* First parameter block used for the flung armor effect. */
u32 sludge_armor_first_burst[10] = {
#include "data_inc/D_L01_0022AC50.inc"
};

/* Second parameter block used for the flung armor effect. */
u32 sludge_armor_second_burst[] = {
#include "data_inc/D_L01_0022AC78.inc"
};

/* Initial value copied to each exhaust segment. */
f32 exhaust_segment_first_values[7] = {
#include "data_inc/D_L01_0022AD48.inc"
};

u32 D_L01_0022AD64[1] = {0}; /* D_L01_0022AD64 */

/* Segment factors used to offset positions along the chain. */
u32 exhaust_segment_distances[] = {
#include "data_inc/D_L01_0022AD68.inc"
};

/* Distances along the surface normal for burn marks. */
u32 burn_mark_normal_offsets[] = {
#include "data_inc/D_L01_0022AE00.inc"
};

/* Color selected for each ribbon spark. */
u32 ribbon_spark_colors[4] = {
#include "data_inc/D_L01_0022B0A8.inc"
};

/* The bot flinger copies the first row of effects and sets each request. */
FlingerEffectRow bot_flinger_effect_rows[4] = {
#include "data_inc/D_L02_00209250.inc"
};

/* First byte guards initialization of the sounds and effect rows. */
u8 bot_flinger_effects_initialized[22] = {
#include "data_inc/D_L02_00209580.inc"
};

/* First cached handle passed with the linked object effect. */
s32 linked_break_effect_a[1] = {
#include "data_inc/D_L02_0021DC4C.inc"
};

/* Second cached handle passed with the linked object effect. */
s32 linked_break_effect_b[5] = {
#include "data_inc/D_L02_0021DC50.inc"
};

/* Handle used with the sprout position and up vector. */
s32 sprout_effect_handle[4] = {
#include "data_inc/D_L02_0021DE10.inc"
};

/* Parameter passed with the record array and its count. */
u32 effect_set_link_argument[2] = {0}; /* D_L02_00222CE8 */

/* Parameters used with the hit point and normal. */
u32 bury_blossom_impact_settings[44] = {
#include "data_inc/D_L02_00233B38.inc"
};

/* Scale assigned during object initialization. */
f32 ryllus_corner_effect_scale[1] = {
#include "data_inc/D_L02_0023FB48.inc"
};

GateParticleBand grind_rail_gate_particle_bands[2] = {
#include "data_inc/D_L03_002201C8.inc"
};

/* The particle controller also reads the second duration as its delay. */
PairedParticleSettings particle_delay_settings[1] = {
#include "data_inc/D_L03_00221700.inc"
};

/* Setup inserts the texture index before registering the first effect. */
u32 mushroom_cloud_first_flags[1] = {
#include "data_inc/D_L03_0022174C.inc"
};

/* Setup inserts the texture index before registering the second effect. */
u32 mushroom_cloud_second_flags[1] = {
#include "data_inc/D_L03_00221750.inc"
};

/* Setup inserts a texture number into the first key of the effect pair. */
u32 mutant_cow_first_particle_key[1] = {
#include "data_inc/D_L03_0022175C.inc"
};

/* Setup inserts a texture number into the second key of the effect pair. */
u32 mutant_cow_second_particle_key[1] = {
#include "data_inc/D_L03_00221760.inc"
};

/* Four leading vectors are added to positions in different orders. */
BoardEffectAnchors kalidon_board_racer_effect_anchors[1] = {
#include "data_inc/D_L03_00242800.inc"
};

/* Lookup result used when emitting from the growth pad. */
s32 growth_pad_emission_handle[1] = {
#include "data_inc/D_L04_002211FC.inc"
};

/* Position follows the pad with an upward offset before emission. */
GrowthPadEmitter growth_pad_emitter[1] = {
#include "data_inc/D_L04_00221200.inc"
};

/* Initialised during setup and attached to the emission source. */
u32 growth_pad_emission_style[14] = {
#include "data_inc/D_L04_00221218.inc"
};

/* Used to emit sparks during the attack. */
s32 smasher_bot_spark_handle[1] = {
#include "data_inc/D_L04_0022244C.inc"
};

/* Used for the debris burst. */
s32 smasher_bot_debris_handle[1] = {
#include "data_inc/D_L04_00222450.inc"
};

/* Effect duration is checked against the object timer. */
u32 survival_bot_effect_settings[8] = {
#include "data_inc/D_L04_00222540.inc"
};

/* Emitter setup checks the enable byte after normalising its direction. */
LinkedEmitterSettings survival_bot_emitter_setup[1] = {
#include "data_inc/D_L04_00222560.inc"
};

/* Used to stream smoke at the requested rate. */
s32 vehicle_damage_smoke_handle[1] = {
#include "data_inc/D_L04_00222D1C.inc"
};

/* Used for a damage burst of the requested size. */
s32 vehicle_damage_burst_handle[1] = {
#include "data_inc/D_L04_00222D20.inc"
};

/* Damage effect setup uses the count and both record pointers. */
DamageEffectSet smasher_damage_effects[1] = {
#include "data_inc/D_L04_002407D8.inc"
};

/* Debris descriptor points to this preset. */
u32 smasher_debris_preset[14] = {
#include "data_inc/D_L04_002407F8.inc"
};

/* Debris descriptor points to this basis matrix. */
Matrix smasher_debris_basis[1] = {
#include "data_inc/D_L04_00240860.inc"
};

/* Damage stage selects a smoke rate starting at the first stage. */
f32 vehicle_damage_smoke_rates[4] = {
#include "data_inc/D_L04_00245378.inc"
};

/* Burst descriptor takes its colours from this address. */
BurstSettingsBlock vehicle_damage_burst_settings[1] = {
#include "data_inc/D_L04_00245388.inc"
};

/* First break effect parameter indexed by damage kind. */
f32 break_effect_first_by_kind[4] = {
#include "data_inc/D_L06_0020CA50.inc"
};

/* Second break effect parameter indexed by damage kind. */
f32 break_effect_second_by_kind[4] = {
#include "data_inc/D_L06_0020CA60.inc"
};

/* Object creation key for each debris piece. */
s32 torso_debris_keys[5] = {
#include "data_inc/D_L06_00210098.inc"
};

/* Launch ranges for thrown debris pieces. */
DebrisLaunch torso_debris_launch[1] = {
#include "data_inc/D_L06_002100C8.inc"
};

/* Joint used to place each new debris piece. */
s32 torso_debris_joints[5] = {
#include "data_inc/D_L06_002100E0.inc"
};

u32 D_L06_002100F4[1] = {0}; /* D_L06_002100F4 */

/* Shrapnel update passes this preset to particle spawning. */
u32 torso_shrapnel_burst[46] = {
#include "data_inc/D_L06_002100F8.inc"
};

/* Particle preset used for either side of the turret. */
ParticleSettings sentry_muzzle_particles[1] = {
#include "data_inc/D_L06_00214250.inc"
};

/* Third float sets the timer in thirtieths of a second. */
PairedParticleSettings crate_teleporter_effect[1] = {
#include "data_inc/D_L07_00234168.inc"
};

/* Effect settings passed with the teleporter point. */
u32 crate_teleporter_point_effect[6] = {
#include "data_inc/D_L07_00234188.inc"
};

/* Effect settings passed with the shared reference vector. */
u32 electro_soldier_effect[12] = {
#include "data_inc/D_L07_002359B0.inc"
};

/* Replacement creation passes this handle with the effect parameters. */
DataAddress dayni_replacement_emitter[1] = {
#include "data_inc/D_L08_00251E5C.inc"
};

/* Particle direction in one level and manager pointers in another. */
StreakDirectionBlock falling_streak_direction_block[1] = {
#include "data_inc/D_L15_0015E328.inc"
};

u32 D_L16_001BE680[1] = {
#include "data_inc/D_L16_001BE680.inc"
};

u32 D_L17_001B1540[1] = {
#include "data_inc/D_L17_001B1540.inc"
};

/* Transformed into the particle position. */
VectorSlot thruster_particle_origin[1] = {
#include "data_inc/D_L17_001C8350.inc"
};

/* Local offsets indexed by thruster side. */
Vec3 thruster_side_offsets[2] = {
#include "data_inc/D_L17_001C8360.inc"
};

/* Particle size selected by side. */
MpThrusterSizes thruster_side_sizes[1] = {
#include "data_inc/D_L17_001C8378.inc"
};

/* Copied to the glow mesh texture scale. */
TextureCoordinates boost_glow_uv_scale[1] = {
#include "data_inc/D_L22_00166448.inc"
};

/* Copied to the glow mesh texture offset. */
TextureCoordinates boost_glow_uv_offset[1] = {0}; /* D_L22_00166450 */

/* Enables a short burst during each cycle below the level limit. */
u8 boost_burst_enabled[1] = {0}; /* D_L22_0016645A */

/* Enables the effect at the start of each cycle. */
u8 boost_periodic_effect_enabled[1] = {0}; /* D_L22_0016645B */

/* First word passed to the periodic boost effect. */
s32 boost_periodic_effect_arg[11] = {
#include "data_inc/D_L22_00166460.inc"
};

/* Moves the leading point toward its target when set. */
u8 race_trail_steering_enabled[1] = {
#include "data_inc/D_L22_0016700D.inc"
};

/* First byte enables pulling the remaining trail points. */
u8 race_trail_pull_enabled[2] = {
#include "data_inc/D_L22_0016700E.inc"
};

/* Attached to the burst effect descriptor. */
u32 race_marker_burst_data[48] = {
#include "data_inc/D_L22_00178858.inc"
};

/* Scales the spark width along the side axis. */
RaceSparkWidths speed_surface_spark_widths[1] = {
#include "data_inc/D_L22_00178E88.inc"
};
