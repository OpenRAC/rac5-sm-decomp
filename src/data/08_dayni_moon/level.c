char D_L08_00237D00[8] = {
#include "data_inc/D_L08_00237D00.inc"
};

/* Cached table pointer at the start provides entries and their count. */
AddressBlock40 dayni_flagged_entry_table[1] = {
#include "data_inc/D_L08_00250614.inc"
};

/* Activation creates this handle before applying the blade settings. */
s32 energy_blade_effect_handle[1] = {
#include "data_inc/D_L08_00250AFC.inc"
};

/* Blade update tests and clears the queued marker count. */
s32 energy_blade_queue_count[1] = {0}; /* D_L08_00250B00 */

u32 D_L08_00250B04[1] = {0}; /* D_L08_00250B04 */

/* Activation pairs these settings with the blade effect handle. */
BladeSettings energy_blade_effect_settings[1] = {
#include "data_inc/D_L08_00250B08.inc"
};

/* State handler starts playback using the leading pointer. */
AddressBlock8 dayni_state_effect_sound[1] = {
#include "data_inc/D_L08_00250BF4.inc"
};

/* Leading handle used to emit at the replacement position. */
u32 replacement_spawn_emitter[5] = {
#include "data_inc/D_L08_00250FEC.inc"
};

/* Queue submission clears the first flag byte. */
u8 dayni_lamp_pending[12] = {
#include "data_inc/D_L08_00251084.inc"
};

/* Sound selected for a door with the alternate flag. */
DataAddress dayni_door_alternate_sound[1] = {0}; /* D_L08_00251A7C */

/* Leading sound pointer used when the alternate flag is clear. */
u32 dayni_door_default_sound[7] = {
#include "data_inc/D_L08_00251A80.inc"
};

/* Leading handle used to emit on impact with an obstruction. */
u32 obstruction_hit_emitter[4] = {
#include "data_inc/D_L08_00251DBC.inc"
};

/* First effect handle installed in the trap record. */
u32 flame_trap_first_handle[1] = {
#include "data_inc/D_L08_0025203C.inc"
};

/* Second effect handle installed in the trap record. */
u32 flame_trap_second_handle[1] = {
#include "data_inc/D_L08_00252040.inc"
};

/* Third effect handle installed in the trap record. */
u32 flame_trap_third_handle[1] = {
#include "data_inc/D_L08_00252044.inc"
};

/* Leading pointer supplies the sound tracked by the trap. */
u32 flame_trap_sound[3] = {
#include "data_inc/D_L08_00252048.inc"
};

/* First handle used when enabling the linked record. */
s32 dayni_switch_first_handle[1] = {
#include "data_inc/D_L08_00252054.inc"
};

/* Second handle used when enabling the linked record. */
s32 dayni_switch_second_handle[1] = {
#include "data_inc/D_L08_00252058.inc"
};

/* Effect handle used when an object breaks at the hit point. */
DataAddress dayni_break_emitter[1] = {
#include "data_inc/D_L08_0025205C.inc"
};

/* Positional sound played at the contacted target. */
DataAddress dayni_contact_sound[1] = {0}; /* D_L08_00252060 */

/* Leading handle used for contact bursts with a pending count. */
s32 dayni_hazard_emitter[2] = {
#include "data_inc/D_L08_00252074.inc"
};

u8 D_L08_00252794[1] = {0}; /* D_L08_00252794 */

u8 D_L08_00252795[3] = {0}; /* D_L08_00252795 */

u32 D_L08_002529DC[8] = {
#include "data_inc/D_L08_002529DC.inc"
};

/* Lazily created handle for streaming exhaust spray. */
s32 exhaust_spray_handle[1] = {
#include "data_inc/D_L08_00253184.inc"
};

/* Lazily created handle for exhaust bursts. */
u32 exhaust_burst_handle[1] = {
#include "data_inc/D_L08_00253188.inc"
};

/* First pointer caches the sound played at the source. */
u32 dayni_melee_sound[11] = {
#include "data_inc/D_L08_0025318C.inc"
};

u32 D_L08_00255020[1] = {
#include "data_inc/D_L08_00255020.inc"
};

u32 D_L08_00255024[53] = {
#include "data_inc/D_L08_00255024.inc"
};

/* Jump table of a switch in UpdateBouncySprout. */
u32 switch_update_bouncy_sprout[5] = {
#include "data_inc/D_L08_00267B10.inc"
};

u32 D_L08_00267B24[1] = {0}; /* D_L08_00267B24 */

/* Sprout kind selects a full size vector. */
SproutScales sprout_full_vectors[1] = {
#include "data_inc/D_L08_00267B28.inc"
};

u16 D_L08_00268E4A[3] = {0}; /* D_L08_00268E4A */

/* Timed effect passes the block address with the current cell. */
SpikeDurationBlock clank_spike_duration_block[1] = {
#include "data_inc/D_L08_00268E50.inc"
};

/* Vehicle update tests platform speed against this threshold. */
f32 platform_speed_threshold[1] = {
#include "data_inc/D_L08_00268ED0.inc"
};

u32 D_L08_00268ED4[1] = {0}; /* D_L08_00268ED4 */

char D_L08_00268F58[120] = {
#include "data_inc/D_L08_00268F58.inc"
};

u32 D_L08_0026A584[1] = {0}; /* D_L08_0026A584 */

/* The dusk transition steps through the colors and also uses the last as a tint. */
u32 dayni_dusk_colors[4] = {
#include "data_inc/D_L08_0026A588.inc"
};

/* Transition step selects a tint while the light rises. */
u32 dayni_dawn_colors_start[3] = {
#include "data_inc/D_L08_0026A598.inc"
};

/* First word ends the dawn sequence and initializes the tint. */
u32 dayni_dawn_last_color[31] = {
#include "data_inc/D_L08_0026A5A4.inc"
};

/* Blade damage selected by difficulty slot. */
u32 energy_blade_damage[34] = {
#include "data_inc/D_L08_0026C140.inc"
};

u32 D_L08_0026C444[3] = {0}; /* D_L08_0026C444 */

/* Jump table of a switch in SetActorState. */
u32 switch_set_actor_state[15] = {
#include "data_inc/D_L08_0026C450.inc"
};

u32 D_L08_0026C48C[1] = {0}; /* D_L08_0026C48C */

u32 D_L08_0026D71C[1] = {0}; /* D_L08_0026D71C */

/* Jump table of a switch in SetActorState. */
u32 switch_set_actor_state_2[13] = {
#include "data_inc/D_L08_0026D720.inc"
};

u32 D_L08_0026D754[1] = {0}; /* D_L08_0026D754 */

u8 D_L08_0026D7E5[3] = {0}; /* D_L08_0026D7E5 */

/* Local offset transformed into the replacement effect position. */
Vec3 replacement_spawn_offset[1] = {
#include "data_inc/D_L08_0026D7E8.inc"
};

u32 D_L08_0026D7F4[1] = {0}; /* D_L08_0026D7F4 */

/* Local position transformed to obtain the glow center. */
PositionBlock dayni_lamp_glow_offset[1] = {
#include "data_inc/D_L08_0026E250.inc"
};

u32 D_L08_0026EA48[2] = {0}; /* D_L08_0026EA48 */

/* Jump table of a switch in update. */
u32 switch_update_level08_cutscene01[5] = {
#include "data_inc/D_L08_0026EA50.inc"
};

u32 D_L08_0026EA64[1] = {0}; /* D_L08_0026EA64 */

char D_L08_0026EC5D[123] = {
#include "data_inc/D_L08_0026EC5D.inc"
};

/* Jump table of a switch. */
u32 switch_update_level08_door[5] = {
#include "data_inc/D_L08_0026ED50.inc"
};

u32 D_L08_0026ED64[1] = {0}; /* D_L08_0026ED64 */

u8 D_L08_0026EDC5[3] = {0}; /* D_L08_0026EDC5 */

/* Leading spring settings control the door step and velocity. */
DoorSpring dayni_door_spring[1] = {
#include "data_inc/D_L08_0026EDC8.inc"
};

char D_L08_0026EF1A[126] = {
#include "data_inc/D_L08_0026EF1A.inc"
};

/* Chase limit adds this offset to the reference depth. */
f32 combine_chase_z_offset[1] = {
#include "data_inc/D_L08_0026F568.inc"
};

u32 D_L08_0026F56C[1] = {0}; /* D_L08_0026F56C */

u32 D_L08_0026F63C[1] = {0}; /* D_L08_0026F63C */

u32 D_L08_0026F664[3] = {0}; /* D_L08_0026F664 */

/* Jump table of a switch in SetBossState. */
u32 switch_set_boss_state[10] = {
#include "data_inc/D_L08_0026F670.inc"
};

u32 D_L08_0026F7DC[1] = {0}; /* D_L08_0026F7DC */

/* Height and depth offsets used to follow a goal. */
Vec3 dayni_platform_goal_offset[1] = {
#include "data_inc/D_L08_0026F7F8.inc"
};

u32 D_L08_0026F804[1] = {0}; /* D_L08_0026F804 */

/* Subtracted and added to the center to form the probe box. */
Vec3 dayni_probe_half_extents[1] = {
#include "data_inc/D_L08_0026F808.inc"
};

u32 D_L08_0026F814[1] = {0}; /* D_L08_0026F814 */

/* The boss phase selects a slot list and count. */
BossSlotList boss_phase_slot_lists[3] = {
#include "data_inc/D_L08_0026F818.inc"
};

BossPhaseSlotsThree boss_phase_slots_0[1] = {
#include "data_inc/D_L08_0026F8F0.inc"
};

BossPhaseSlotsFive boss_phase_slots_1[1] = {
#include "data_inc/D_L08_0026F900.inc"
};

BossPhaseSlotsSeven boss_phase_slots_2[1] = {
#include "data_inc/D_L08_0026F918.inc"
};

char D_L08_0026FB30[120] = {
#include "data_inc/D_L08_0026FB30.inc"
};

char D_L08_0026FC20[120] = {
#include "data_inc/D_L08_0026FC20.inc"
};

char D_L08_0026FD10[120] = {
#include "data_inc/D_L08_0026FD10.inc"
};

char D_L08_0026FF38[120] = {
#include "data_inc/D_L08_0026FF38.inc"
};

char D_L08_00270028[120] = {
#include "data_inc/D_L08_00270028.inc"
};

char D_L08_00270120[120] = {
#include "data_inc/D_L08_00270120.inc"
};

/* Each of three records receives its own scale. */
f32 dayni_piece_scales[3] = {
#include "data_inc/D_L08_00270218.inc"
};

u32 D_L08_00270224[1] = {0}; /* D_L08_00270224 */

/* All three initialized records point here. */
DayniPieceBlock dayni_piece_shared_settings[1] = {
#include "data_inc/D_L08_00270228.inc"
};

/* First profile assigned to the landing ring. */
u32 landing_ring_profile_a[16] = {
#include "data_inc/D_L08_00270348.inc"
};

/* Second profile assigned to the landing ring. */
u32 landing_ring_profile_b[44] = {
#include "data_inc/D_L08_00270388.inc"
};

/* Randomly selected kind for a drifting particle. */
s32 drift_particle_kinds[4] = {
#include "data_inc/D_L08_002704B8.inc"
};

/* Height offset and settings for fading falling and bouncing. */
RockTuning dayni_rock_tuning[1] = {
#include "data_inc/D_L08_002704C8.inc"
};

/* Random speed spin and lifetime ranges for drifting particles. */
DriftRanges dayni_drift_ranges[1] = {
#include "data_inc/D_L08_002704E0.inc"
};

/* Jump table of a switch in ThrowSparkBurst. */
u32 switch_throw_spark_burst_2[1] = {
#include "data_inc/D_L08_00271390.inc"
};

char D_L08_00271394[132] = {
#include "data_inc/D_L08_00271394.inc"
};

u32 D_L08_002714E4[3] = {0}; /* D_L08_002714E4 */

/* Jump table of a switch in SetCreatureState. */
u32 switch_set_creature_state_4[22] = {
#include "data_inc/D_L08_002714F0.inc"
};

u16 D_L08_00271656[1] = {0}; /* D_L08_00271656 */

/* Local offset transformed into the effect position. */
Vec3 dayni_replacement_spawn_offset[1] = {
#include "data_inc/D_L08_00271658.inc"
};

u32 D_L08_00271664[1] = {0}; /* D_L08_00271664 */

/* Pair passed with the trap matrix and contact normal. */
Vec2 flame_trap_plane_offset[1] = {
#include "data_inc/D_L08_00272230.inc"
};

/* Trap transforms each local point into world space. */
TrapPoints flame_trap_points[1] = {
#include "data_inc/D_L08_00272250.inc"
};

/* Contact test passes these settings with reach and time. */
u32 hazard_contact_settings[2] = {
#include "data_inc/D_L08_002725B8.inc"
};

/* Contact handler sets this profile on the burst. */
u32 hazard_burst_profile[40] = {
#include "data_inc/D_L08_002725D8.inc"
};

char D_L08_00274AE7[129] = {
#include "data_inc/D_L08_00274AE7.inc"
};

char D_L08_00275AA9[127] = {
#include "data_inc/D_L08_00275AA9.inc"
};

/* First shared filter passed to nearby object queries. */
s32 dayni_query_filter_a[1] = {
#include "data_inc/D_L08_00278508.inc"
};

/* Second shared filter passed to nearby object queries. */
s32 dayni_query_filter_b[1] = {
#include "data_inc/D_L08_0027850C.inc"
};

char D_L08_00278810[120] = {
#include "data_inc/D_L08_00278810.inc"
};

/* Passed as the second argument when setting up a pool. */
DayniPoolSetup dayni_piece_setup[1] = {
#include "data_inc/D_L08_00278888.inc"
};

char D_L08_0027938D[123] = {
#include "data_inc/D_L08_0027938D.inc"
};

/* Five time thresholds and scale factors for computing an amount. */
TimeScale dayni_amount_curve[5] = {
#include "data_inc/D_L08_00279E70.inc"
};

/* Three time thresholds and scale factors for computing an amount. */
ShortTimeCurve dayni_short_amount_curve[1] = {
#include "data_inc/D_L08_00279E98.inc"
};

/* Motion callback passes this value with the current transform. */
s32 dayni_aura_motion_parameter[1] = {
#include "data_inc/D_L08_00279F28.inc"
};

/* Scaled before assignment to a shared record. */
f32 dayni_aura_handler_scale[1] = {
#include "data_inc/D_L08_00279F2C.inc"
};

SpikeAnimation clank_spike_animation[1] = {
#include "data_inc/D_L08_00279F30.inc"
};

u32 D_L08_00279F44[1] = {0}; /* D_L08_00279F44 */

/* Shared settings for driving and selecting animations. */
DriveSettings clank_spike_drive_settings[1] = {
#include "data_inc/D_L08_00279F48.inc"
};

/* Both tests pass this address with the same subrecord. */
Vec4 clank_spike_attachment_scale_and_lift[1] = {
#include "data_inc/D_L08_00279F78.inc"
};

/* Emitter setup receives a preset containing a vector. */
EmitterVector dayni_aura_emitter_preset[1] = {
#include "data_inc/D_L08_00279F88.inc"
};

/* Joint indices used to locate exhaust nozzles. */
s32 exhaust_nozzle_joints[3] = {
#include "data_inc/D_L08_00279FA0.inc"
};

u32 D_L08_00279FAC[1] = {0}; /* D_L08_00279FAC */

/* Shape assigned to the burst for a frontal strike. */
u32 front_arc_burst_shape[160] = {
#include "data_inc/D_L08_00279FB0.inc"
};

char D_PAL_L08_00239280[8] = {
#include "data_inc/D_PAL_L08_00239280.inc"
};
