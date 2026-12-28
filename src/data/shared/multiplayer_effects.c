/* Stores the count used to bound iteration. */
u32 mp_screen_count[3] = {
#include "data_inc/D_L16_0019ACD0.inc"
};

MatchWeaponStats mp_weapon_2_stats_0[1] = {
#include "data_inc/D_L16_0019CAB8.inc"
};

MatchWeaponStats mp_weapon_2_stats_1[1] = {
#include "data_inc/D_L16_0019CB08.inc"
};

MatchWeaponStats mp_weapon_2_stats_2[1] = {
#include "data_inc/D_L16_0019CB58.inc"
};

MatchWeaponStats mp_weapon_2_stats_3[1] = {
#include "data_inc/D_L16_0019CBA8.inc"
};

MatchWeaponStats mp_weapon_3_stats_0[1] = {
#include "data_inc/D_L16_0019CD78.inc"
};

MatchWeaponStats mp_weapon_3_stats_1[1] = {
#include "data_inc/D_L16_0019CDC8.inc"
};

MatchWeaponStats mp_weapon_3_stats_2[1] = {
#include "data_inc/D_L16_0019CE18.inc"
};

MatchWeaponStats mp_weapon_3_stats_3[1] = {
#include "data_inc/D_L16_0019CE68.inc"
};

MatchWeaponStats mp_weapon_4_stats_0[1] = {
#include "data_inc/D_L16_0019D058.inc"
};

MatchWeaponStats mp_weapon_4_stats_1[1] = {
#include "data_inc/D_L16_0019D0A8.inc"
};

MatchWeaponStats mp_weapon_4_stats_2[1] = {
#include "data_inc/D_L16_0019D0F8.inc"
};

MatchWeaponStats mp_weapon_4_stats_3[1] = {
#include "data_inc/D_L16_0019D148.inc"
};

MatchWeaponStats mp_weapon_6_stats_0[1] = {
#include "data_inc/D_L16_0019D588.inc"
};

MatchWeaponStats mp_weapon_6_stats_1[1] = {
#include "data_inc/D_L16_0019D5D8.inc"
};

MatchWeaponStats mp_weapon_6_stats_2[1] = {
#include "data_inc/D_L16_0019D628.inc"
};

MatchWeaponStats mp_weapon_6_stats_3[1] = {
#include "data_inc/D_L16_0019D678.inc"
};

MatchWeaponStats mp_weapon_10_stats_0[1] = {
#include "data_inc/D_L16_0019D848.inc"
};

MatchWeaponStats mp_weapon_10_stats_1[1] = {
#include "data_inc/D_L16_0019D898.inc"
};

MatchWeaponStats mp_weapon_10_stats_2[1] = {
#include "data_inc/D_L16_0019D8E8.inc"
};

MatchWeaponStats mp_weapon_10_stats_3[1] = {
#include "data_inc/D_L16_0019D938.inc"
};

MatchWeaponStats mp_weapon_8_stats_0[1] = {
#include "data_inc/D_L16_0019DDC8.inc"
};

MatchWeaponStats mp_weapon_8_stats_1[1] = {
#include "data_inc/D_L16_0019DE18.inc"
};

MatchWeaponStats mp_weapon_8_stats_2[1] = {
#include "data_inc/D_L16_0019DE68.inc"
};

MatchWeaponStats mp_weapon_8_stats_3[1] = {
#include "data_inc/D_L16_0019DEB8.inc"
};

MatchWeaponStats mp_weapon_9_stats_0[1] = {
#include "data_inc/D_L16_0019E0A8.inc"
};

MatchWeaponStats mp_weapon_9_stats_1[1] = {
#include "data_inc/D_L16_0019E0F8.inc"
};

MatchWeaponStats mp_weapon_9_stats_2[1] = {
#include "data_inc/D_L16_0019E148.inc"
};

MatchWeaponStats mp_weapon_9_stats_3[1] = {
#include "data_inc/D_L16_0019E198.inc"
};

MatchWeaponStats mp_weapon_12_stats_0[1] = {
#include "data_inc/D_L16_0019E368.inc"
};

MatchWeaponStats mp_weapon_12_stats_1[1] = {
#include "data_inc/D_L16_0019E3B8.inc"
};

MatchWeaponStats mp_weapon_12_stats_2[1] = {
#include "data_inc/D_L16_0019E408.inc"
};

MatchWeaponStats mp_weapon_13_stats_0[1] = {
#include "data_inc/D_L16_0019E608.inc"
};

MatchWeaponStats mp_weapon_13_stats_1[1] = {
#include "data_inc/D_L16_0019E658.inc"
};

MatchWeaponStats mp_weapon_13_stats_2[1] = {
#include "data_inc/D_L16_0019E6A8.inc"
};

/* Rows of weapon entries indexed by row and column. */
MultiplayerWeaponRow multiplayer_weapon_rows[25] = {
#include "data_inc/D_L16_0019F078.inc"
};

/* Set after copying the first entry across each weapon row. */
u8 multiplayer_weapon_rows_ready[1] = {0}; /* D_L16_001A197C */

/* Blend passed to the jump animation call. */
f32 multiplayer_jump_blend[1] = {
#include "data_inc/D_L16_001A2278.inc"
};

/* Bone index and local endpoints used to emit particles. */
ParticleBoneLine multiplayer_particle_lines[54] = {
#include "data_inc/D_L16_001A3B90.inc"
};

/* The display mode selects this projection matrix. */
Matrix multiplayer_projection_a[1] = {
#include "data_inc/D_L16_001AA0B0.inc"
};

/* The display mode selects this projection matrix. */
Matrix multiplayer_projection_b[1] = {
#include "data_inc/D_L16_001AA0F0.inc"
};

/* Player reset clears scalar and color interpolation here. */
u32 multiplayer_shared_effect[21] = {
#include "data_inc/D_L16_001B4BD0.inc"
};

/* The next weapon threshold is compared with the player score. */
u32 mp_weapon_score_thresholds[20] = {
#include "data_inc/D_L16_001B8270.inc"
};

/* Selecting a weapon copies its unsigned value to two player fields as a float. */
u32 mp_weapon_initial_values[20] = {
#include "data_inc/D_L16_001B82C0.inc"
};

/* Selects the draw message in place of the winner name. */
u8 mp_result_draw[1] = {0}; /* D_L16_001B8371 */

/* Counts down during result screen updates. */
u32 mp_result_screen_delay[1] = {0}; /* D_L16_001B8398 */

/* Counts down in the panel animation update. */
u32 mp_status_pulse_delay[1] = {0}; /* D_L16_001B9228 */

/* Icon identifiers drawn on the weapon page. */
s32 mp_weapon_page_icons[4] = {
#include "data_inc/D_L16_001B92A8.inc"
};

/* Save and profile screens set and clear this byte. */
u8 mp_confirm_screen_flag[1] = {0}; /* D_L16_001B92E8 */

u8 D_L16_001B92E9[23] = {0}; /* D_L16_001B92E9 */

/* Cleared before being passed as a buffer with its full size. */
u8 mp_screen_effect_buffer[4880] = {0}; /* D_L16_001B9300 */

/* Selects the next step of the menu update. */
u32 mp_confirm_screen_state[1] = {0}; /* D_L16_001BA610 */

MenuScreens mp_screen_callbacks[1] = {
#include "data_inc/D_L16_001BACF8.inc"
};

/* Rows bound to weapon kill and death counters. */
MatchStatRow mp_weapon_stat_rows[12] = {
#include "data_inc/D_L16_001BB420.inc"
};

/* Dispatches the match setup screen update. */
u32 mp_setup_screen_state[1] = {0}; /* D_L16_001BC584 */

/* Weapon page entries ending at an empty frame. */
MatchWeaponSlot mp_weapon_slots[9] = {
#include "data_inc/D_L16_001BCA60.inc"
};

/* Crate activation sets and clears the first byte. */
u8 mp_weapon_crate_busy[12] = {
#include "data_inc/D_L16_001BD79C.inc"
};

/* Handle used to update an indexed entry. */
s32 mp_emitter_frame_handle[1] = {
#include "data_inc/D_L16_001BD8EC.inc"
};

/* First word holds the handle passed with the object and its timer. */
s32 mp_cone_particle_handle[] = {
#include "data_inc/D_L16_001BD8F0.inc"
};

/* Supplies a time value and is passed to the effect initializer. */
MatchTimerBlock mp_beam_slot_timer[1] = {
#include "data_inc/D_L16_001BD9C0.inc"
};

/* Passed with the linked object and its position. */
u8 mp_beam_link_effect[21] = {
#include "data_inc/D_L16_001BD9E0.inc"
};

/* Trail settings passed by the explosive bee update. */
u32 mp_bee_trail_style[9] = {
#include "data_inc/D_L16_001BDA90.inc"
};

/* Mode passed to the first particle spawn. */
s32 mp_first_particle_mode[1] = {
#include "data_inc/D_L16_001BDAB4.inc"
};

/* Activation replaces the packed index bits. */
u32 mp_flamethrower_packed_word[1] = {
#include "data_inc/D_L16_001BDADC.inc"
};

/* Respawn marker settings passed with the position and object. */
u32 mp_respawn_marker_effect[6] = {
#include "data_inc/D_L16_001BDDC8.inc"
};

/* The renderer updates the texture bits in this word. */
u32 mp_packed_texture[1] = {
#include "data_inc/D_L16_001BDFC4.inc"
};

/* Shared effect record refreshed by turret shot activation. */
u32 mp_projection_parameters[] = {
#include "data_inc/D_L16_001BDFC8.inc"
};

/* Third argument in the second colour setup list. */
Vec4 mp_particle_velocities_a[5] = {
#include "data_inc/D_L16_001BE160.inc"
};

Vec3 mp_particle_positions_a[5] = {
#include "data_inc/D_L16_001BE1B0.inc"
};

/* Third entry in the second setup list. */
Vec4 mp_particle_velocities_b[5] = {
#include "data_inc/D_L16_001BE208.inc"
};

Vec3 mp_particle_positions_b[5] = {
#include "data_inc/D_L16_001BE258.inc"
};

/* Guards repeated ground strikes and is cleared by the wrench update. */
u8 mp_wrench_ground_hit[1] = {0}; /* D_L16_001BE3F4 */

/* Secondary ground strike flag cleared by the wrench update. */
u8 mp_wrench_swing_flag[1] = {0}; /* D_L16_001BE3F5 */

/* First word passed with several pairs of tables. */
s32 mp_decal_particle_group[5] = {
#include "data_inc/D_L16_001BE59C.inc"
};

u32 mp_decal_settings_tail[12] = {
#include "data_inc/D_L16_001BE684.inc"
};

/* The first three components are scaled to set the player effect size. */
VectorSlot mp_player_effect_size[1] = {
#include "data_inc/D_L16_001C33C0.inc"
};

MatchPaletteTail mp_alternate_palette_tail[1] = {
#include "data_inc/D_L16_001CB730.inc"
};

/* Passed with the object position. */
MatchSpawnEffect mp_countdown_cloud[1] = {
#include "data_inc/D_L16_001CF4C0.inc"
};

/* Blaster targeting settings selected by level. */
u8 mp_blaster_settings[72] = {
#include "data_inc/D_L16_001D1230.inc"
};

/* Beam colours and widths share each preset with muzzle flash and impact settings. */
u32 mp_beam_presets[174] = {
#include "data_inc/D_L16_001D1480.inc"
};

/* Indexed weights multiply random scores during selection. */
MatchCrateWeights mp_weapon_crate_weight[1] = {
#include "data_inc/D_L16_001D32A8.inc"
};

/* Notice used when the event player matches the display player. */
char mp_display_lead_notice[16] = {
#include "data_inc/D_L16_001D3660.inc"
};

/* Substitute text when the event player has no name. */
char mp_missing_display_name[8] = {0}; /* D_L16_001D3670 */

/* Three spring parameters shared by the position updates. */
MotionSpring mp_emitter_spring[1] = {
#include "data_inc/D_L16_001D3678.inc"
};

/* Stored in the local record passed to the effect routine. */
MatchConeSettings mp_cone_particle_settings[1] = {
#include "data_inc/D_L16_001D36A0.inc"
};

/* The first vector is transformed into the anchor for scattered puffs. */
u32 mp_puff_offset[] = {
#include "data_inc/D_L16_001D4BA8.inc"
};

/* Used when the affected player is not local. */
char mp_mootator_remote_notice[20] = {
#include "data_inc/D_L16_001D5468.inc"
};

u32 D_L16_001D547C[1] = {0}; /* D_L16_001D547C */

/* Used for the local player. */
char mp_mootator_local_notice[19] = {
#include "data_inc/D_L16_001D5480.inc"
};

/* Charge added per time step at each weapon level. */
f32 mp_mootator_charge_rates[8] = {
#include "data_inc/D_L16_001D5628.inc"
};

/* Passed with the object and a packed colour. */
u32 mp_probe_effect_settings[38] = {
#include "data_inc/D_L16_001D6018.inc"
};

/* Effect records selected by mode and object configuration. */
u8 mp_break_effects[80] = {
#include "data_inc/D_L16_001D6478.inc"
};

/* Point settings selected using the same index as the break effect. */
u32 mp_break_effect[] = {
#include "data_inc/D_L16_001D64C8.inc"
};

/* Last argument of the first colour setup list. */
MatchPulseBox mp_pickup_pulse_box_a[1] = {
#include "data_inc/D_L16_001D70F8.inc"
};

/* First argument of the second colour setup list. */
MatchPulseParticleBlock mp_pickup_pulse_particles_a[1] = {
#include "data_inc/D_L16_001D7120.inc"
};

/* Last argument of the first setup list. */
MatchPulseBox mp_pickup_pulse_box_b[1] = {
#include "data_inc/D_L16_001D7248.inc"
};

/* First argument of the second setup list. */
MatchPulseParticleBlock mp_pickup_pulse_particles_b[1] = {
#include "data_inc/D_L16_001D7270.inc"
};

/* Nine words copied into a local configuration. */
MatchCellMatrix mp_prop_rotation_matrix[1] = {
#include "data_inc/D_L16_001D7380.inc"
};

/* Shown to the player linked to the weapon pack. */
char mp_weapon_pack_hint[16] = {
#include "data_inc/D_L16_001D9008.inc"
};

/* Level selects a row with separate projectile and blossom damage. */
MpClassTuning mp_projectile_damage_rows[4] = {
#include "data_inc/D_L17_001C2160.inc"
};
