/* Blocks repeated entry into multiplayer setup. */
u8 multiplayer_setup_started[1] = {0}; /* D_L01_001EF41D */

/* Step of the notification toggle sequence. */
u16 notification_step[1] = {0}; /* D_L01_001EF41E */

/* Vertical offset added before drawing formatted text */
u16 multiplayer_message_y_offset[2] = {
#include "data_inc/D_L01_001FCA88.inc"
};

/* The startup option scanner compares this token with the option text. */
char startup_ctf_option[4] = {
#include "data_inc/D_L01_0020BB40.inc"
};

/* Slots searched for an existing gadget key or an empty entry. */
s32 multiplayer_gadget_keys[8] = {0}; /* D_L16_001A1AC0 */

/* Flags set and cleared by player slot. */
u8 multiplayer_reset_slots[7] = {
#include "data_inc/D_L16_001A2118.inc"
};

/* Records whether the key lookup found an entry. */
u8 mp_asset_entry_present[1] = {0}; /* D_L16_001A211F */

/* Set at deployment and used as a speed target. */
f32 multiplayer_deploy_speed[1] = {
#include "data_inc/D_L16_001A2120.inc"
};

/* Stored during setup and used with the respawning player. */
DataAddress multiplayer_respawn_handle[1] = {
#include "data_inc/D_L16_001A2130.inc"
};

/* Set before player frame processing. */
u8 multiplayer_frame_flag[1] = {
#include "data_inc/D_L16_001A2168.inc"
};

u8 D_L16_001A2169[7] = {0}; /* D_L16_001A2169 */

/* The movement routine selects a speed range from this table. */
PlayerMoveSettings multiplayer_variable_range_moves[1] = {
#include "data_inc/D_L16_001A2170.inc"
};

u32 D_L16_001A21B0[6] = {
#include "data_inc/D_L16_001A21B0.inc"
};

/* Movement settings used with a fixed animation range. */
PlayerMoveSettings multiplayer_fixed_range_moves[1] = {
#include "data_inc/D_L16_001A21C8.inc"
};

u32 mp_move_settings_tail[13] = {
#include "data_inc/D_L16_001A2208.inc"
};

/* Primary attachment bone lookup for selected modes. */
u32 multiplayer_primary_bone_key[1] = {
#include "data_inc/D_L16_001A223C.inc"
};

/* Bone used to build the secondary attachment transform. */
u32 multiplayer_secondary_bone_key[1] = {
#include "data_inc/D_L16_001A2240.inc"
};

/* Fallback bone for the primary attachment. */
u32 multiplayer_default_bone_key[1] = {
#include "data_inc/D_L16_001A2244.inc"
};

/* Alternate primary attachment bone selected by mode. */
u32 multiplayer_alternate_bone_key[1] = {
#include "data_inc/D_L16_001A2248.inc"
};

/* Scaled by frame rate to set immunity after a hit. */
f32 multiplayer_immunity_time[1] = {0}; /* D_L16_001A225C */

/* Duration assigned on entry to the jump state. */
f32 multiplayer_jump_duration[1] = {
#include "data_inc/D_L16_001A2264.inc"
};

/* Numerator used to compute the downward pull. */
f32 multiplayer_jump_pull_scale[1] = {
#include "data_inc/D_L16_001A2268.inc"
};

/* Multiplies the computed pull to set gravity. */
f32 multiplayer_jump_gravity_scale[1] = {
#include "data_inc/D_L16_001A226C.inc"
};

/* Used to compute the half interval for the pull. */
f32 multiplayer_jump_time_scale[1] = {
#include "data_inc/D_L16_001A2270.inc"
};

/* Rate passed to the jump animation call. */
f32 multiplayer_jump_playback_rate[1] = {
#include "data_inc/D_L16_001A2274.inc"
};

/* First endpoint of the varying target height. */
f32 multiplayer_sink_height_a[1] = {0}; /* D_L16_001A227C */

/* Second endpoint of the varying target height. */
f32 multiplayer_sink_height_b[1] = {
#include "data_inc/D_L16_001A2280.inc"
};

/* Caps the angle in radians before its sign is chosen. */
f32 multiplayer_sink_angle_limit[1] = {
#include "data_inc/D_L16_001A2284.inc"
};

/* Lower bound applied to the speed limit. */
f32 multiplayer_min_speed_limit[1] = {
#include "data_inc/D_L16_001A2288.inc"
};

u32 D_L16_001A228C[1] = {0}; /* D_L16_001A228C */

/* Scales vertical velocity during a flip. */
f32 multiplayer_flip_velocity[1] = {
#include "data_inc/D_L16_001A2290.inc"
};

/* Scales the angle used to compute the flip slope. */
f32 multiplayer_flip_angle[1] = {
#include "data_inc/D_L16_001A2294.inc"
};

/* Rate of the flip timer in the initial phase. */
f32 multiplayer_flip_initial_rate[1] = {
#include "data_inc/D_L16_001A2298.inc"
};

/* Vertical motion multiplier in the initial phase. */
f32 multiplayer_flip_initial_scale[1] = {
#include "data_inc/D_L16_001A229C.inc"
};

/* Progress threshold for the middle phase. */
f32 multiplayer_flip_middle_start[1] = {
#include "data_inc/D_L16_001A22A0.inc"
};

/* Rate of the flip timer in the middle phase. */
f32 multiplayer_flip_middle_rate[1] = {
#include "data_inc/D_L16_001A22A4.inc"
};

/* Vertical motion multiplier in the middle phase. */
f32 multiplayer_flip_middle_scale[1] = {
#include "data_inc/D_L16_001A22A8.inc"
};

/* Progress threshold for the final phase. */
f32 multiplayer_flip_final_start[1] = {
#include "data_inc/D_L16_001A22AC.inc"
};

/* Rate of the flip timer in the final phase. */
f32 multiplayer_flip_final_rate[1] = {
#include "data_inc/D_L16_001A22B0.inc"
};

/* Vertical motion multiplier in the final phase. */
f32 multiplayer_flip_final_scale[1] = {
#include "data_inc/D_L16_001A22B4.inc"
};

/* Rotation in degrees converted to radians. */
f32 multiplayer_crank_angle[1] = {
#include "data_inc/D_L16_001A22CC.inc"
};

/* Length of the offset toward or beside the crank. */
f32 multiplayer_crank_distance[1] = {
#include "data_inc/D_L16_001A22D0.inc"
};

/* Divisor for progress and time limit for the state. */
f32 multiplayer_crank_duration[1] = {
#include "data_inc/D_L16_001A22D4.inc"
};

/* Time threshold for the crank camera update. */
u32 multiplayer_crank_camera_time[5] = {
#include "data_inc/D_L16_001A22D8.inc"
};

/* Movement ranges and animation frames used on the ground. */
GroundMoveRange multiplayer_ground_ranges[2] = {
#include "data_inc/D_L16_001A2308.inc"
};

/* Added to the player position for the travel effect. */
u32 multiplayer_travel_offset[6] = {
#include "data_inc/D_L16_001A23C8.inc"
};

/* Layout mode stored by message slot. */
s32 multiplayer_message_modes[4] = {
#include "data_inc/D_L16_001AA360.inc"
};

/* The progressive mode dialog counts down in frames. */
u32 multiplayer_progressive_timer[1] = {0}; /* D_L16_001ABBE4 */

/* First word stores the current state of the save dialog. */
s32 multiplayer_save_state[2] = {
#include "data_inc/D_L16_001AED44.inc"
};

/* Stores the first lookup result during menu setup. */
s32 mp_first_asset_slot[1] = {
#include "data_inc/D_L16_001AF498.inc"
};

/* Stores the second lookup result during menu setup. */
s32 mp_second_asset_slot[1] = {
#include "data_inc/D_L16_001AF49C.inc"
};

/* Guard tested by the frame routines. */
u32 multiplayer_frame_guard[1] = {0}; /* D_L16_001B4C24 */

/* Selects a column of the current level table. */
u32 multiplayer_match_column[1] = {0}; /* D_L16_001B4C28 */

/* Selects the round mask within the current level and mode. */
s32 mp_round_mode[1] = {0}; /* D_L16_001B4C2C */

/* Prevents changes to the mode after player setup. */
u8 mp_mode_locked[1] = {0}; /* D_L16_001B4C30 */

/* Stops a second run of player setup. */
u8 mp_players_set_up[1] = {0}; /* D_L16_001B4C31 */

u16 D_L16_001B4C32[1] = {0}; /* D_L16_001B4C32 */

/* Player setup sets this state and the reset routine clears it. */
s32 mp_setup_state[1] = {0}; /* D_L16_001B4C34 */

/* The low bit selects alternating player sides. */
s32 mp_side_counter[1] = {0}; /* D_L16_001B4C38 */

/* Selects which keys in the current level row can match. */
s32 mp_key_mask[1] = {
#include "data_inc/D_L16_001B4C3C.inc"
};

/* Set when the scan finds a key enabled by the mask. */
u8 mp_has_masked_key[1] = {
#include "data_inc/D_L16_001B4C40.inc"
};

u8 D_L16_001B4C41[7] = {0}; /* D_L16_001B4C41 */

/* Model keys indexed by skin choice. */
u32 mp_skin_keys[15] = {
#include "data_inc/D_L16_001B4C48.inc"
};

/* Bounds the skin search and wraps preview selection. */
u32 mp_skin_count[1] = {
#include "data_inc/D_L16_001B4C84.inc"
};

/* Model variants indexed by skin and side. */
u8 mp_skin_variants[32] = {
#include "data_inc/D_L16_001B4C88.inc"
};

/* The model key selects a row and the linked object selects a column. */
char mp_skin_rows[13264] = {
#include "data_inc/D_L16_001B4CA8.inc"
};

/* Keys indexed by level and mode. */
u32 mp_slot_keys[96] = {
#include "data_inc/D_L16_001B8078.inc"
};

/* The search rejects a value found among the first five entries. */
s32 mp_excluded_keys[6] = {
#include "data_inc/D_L16_001B81F8.inc"
};

/* Object group bits indexed by level then mode and round. */
MatchLevelMasks mp_group_masks[4] = {
#include "data_inc/D_L16_001B8210.inc"
};

/* Score added at the player index minus one. */
s32 mp_player_scores[3] = {
#include "data_inc/D_L16_001B8310.inc"
};

/* Sound resolved once and read during respawn updates. */
DataAddress mp_respawn_sound[1] = {0}; /* D_L16_001B831C */

/* The caption compares the first word with the current countdown. */
s32 mp_last_countdown_value[4] = {
#include "data_inc/D_L16_001B8320.inc"
};

/* The status panel selects a colour by side. */
u32 mp_side_colours[2] = {
#include "data_inc/D_L16_001B8330.inc"
};

/* Two cranked object variants select different icons. */
u32 mp_cranked_object_icons[2] = {
#include "data_inc/D_L16_001B8338.inc"
};

/* Text identifiers used to format the leading side name. */
s32 mp_side_name_ids[2] = {
#include "data_inc/D_L16_001B8340.inc"
};

/* Text identifiers resolved when formatting a node label. */
s32 mp_node_label_ids[2] = {
#include "data_inc/D_L16_001B8348.inc"
};

/* Stops further leader changes after the result message starts. */
u8 mp_result_started[1] = {0}; /* D_L16_001B8350 */

/* Cleared when the message starts and set by the match rules. */
u8 mp_result_ready[1] = {0}; /* D_L16_001B8351 */

u16 D_L16_001B8352[1] = {0}; /* D_L16_001B8352 */

/* Updated when a player or team exceeds the previous lead. */
s32 mp_leading_score[1] = {0}; /* D_L16_001B8354 */

/* Player or team used for the result and lead announcements. */
s32 mp_leader_id[1] = {
#include "data_inc/D_L16_001B8358.inc"
};

/* Match updates count down the delay set with the result message. */
s32 mp_result_message_ticks[1] = {0}; /* D_L16_001B835C */

/* Stops all sounds once as the result countdown expires. */
u8 mp_result_sounds_stopped[1] = {0}; /* D_L16_001B8360 */

u8 D_L16_001B8361[3] = {0}; /* D_L16_001B8361 */

/* Compared with elapsed time to end the round and announce time left. */
s32 mp_time_limit[1] = {0}; /* D_L16_001B8364 */

/* A nonzero target is checked against the player score. */
u32 mp_player_score_limit[1] = {0}; /* D_L16_001B8368 */

/* A nonzero target is checked against the team score. */
u32 mp_team_score_limit[1] = {0}; /* D_L16_001B836C */

/* Allows the actor check to continue when the target and actor tags match. */
u8 mp_allow_same_tag[1] = {0}; /* D_L16_001B8370 */

/* Selects a side name instead of a player name in result text. */
u8 mp_secondary_slot_claimed[1] = {0}; /* D_L16_001B8372 */

/* Overrides the winner and draw messages. */
u8 mp_alternate_result_message[1] = {0}; /* D_L16_001B8373 */

/* Prevents a repeat below ten seconds. */
u8 mp_ten_second_warning_sent[1] = {0}; /* D_L16_001B8374 */

/* Prevents a repeat below thirty seconds. */
u8 mp_thirty_second_warning_sent[1] = {0}; /* D_L16_001B8375 */

/* Suppresses repeated lead announcements. */
u8 mp_lead_announced[1] = {0}; /* D_L16_001B8376 */

u8 D_L16_001B8377[1] = {0}; /* D_L16_001B8377 */

/* The first word identifies the side in the last domination announcement. */
s32 mp_last_announced_side[8] = {
#include "data_inc/D_L16_001B8378.inc"
};

/* Lookup keys for kill messages. */
s32 mp_kill_keys[24] = {
#include "data_inc/D_L16_001B83A0.inc"
};

/* Default text identifiers indexed by the matched kill key. */
s32 mp_kill_text_ids[24] = {
#include "data_inc/D_L16_001B8400.inc"
};

/* Optional lookup pointers used with the scoring player index. */
IntegerAddress mp_kill_lookups[24] = {
#include "data_inc/D_L16_001B8460.inc"
};

/* Selects a player lookup instead of the default kill text. */
u8 mp_kill_use_lookup[24] = {
#include "data_inc/D_L16_001B84C0.inc"
};

/* Controls the fade of the kill message. */
s32 mp_kill_message_ticks[1] = {0}; /* D_L16_001B84D8 */

/* Packed into the high byte of the message colour. */
s32 mp_kill_message_alpha[1] = {0}; /* D_L16_001B84DC */

/* The result screen sets the first byte before match statistics are updated. */
u8 mp_result_stats_enabled[12] = {
#include "data_inc/D_L16_001B84E0.inc"
};

/* The first byte gates writing a circular buffer entry. */
u8 mp_log_enabled[8] = {
#include "data_inc/D_L16_001B84F8.inc"
};

/* Wrap the write position at this address. */
TextAddress mp_log_end[1] = {
#include "data_inc/D_L16_001B8500.inc"
};

/* Advances after writing each circular buffer entry. */
TextAddress mp_log_write[1] = {
#include "data_inc/D_L16_001B8504.inc"
};

/* Copied into the entry and then cleared. */
u8 mp_log_pending_byte[1] = {0}; /* D_L16_001B8508 */

u8 D_L16_001B8509[3] = {0}; /* D_L16_001B8509 */

/* The first word points to the object supplying the leading field of a log entry. */
AddressBlock8 mp_log_target[1] = {
#include "data_inc/D_L16_001B850C.inc"
};

/* Selects the results layout and its row limit. */
u32 mp_results_page_mode[1] = {0}; /* D_L16_001B8514 */

/* The first counter advances until input or a timeout. */
s32 mp_setup_frame_counter[4] = {
#include "data_inc/D_L16_001B8518.inc"
};

/* Shared opacity packed into status icon colours. */
s32 mp_status_icon_alpha[1] = {0}; /* D_L16_001B859C */

/* Panel entries grouped in rows of eight for the individual display. */
MatchPanelSlot mp_status_slots[40] = {
#include "data_inc/D_L16_001B85A0.inc"
};

/* Panel entries grouped in rows of eight for the team display. */
MatchPanelSlot mp_team_status_slots[40] = {
#include "data_inc/D_L16_001B8BE0.inc"
};

/* Visibility flags indexed by slot and player. */
u8 mp_status_shown[8] = {0}; /* D_L16_001B9220 */

/* The first word offsets the panel in single mode. */
s32 mp_single_panel_offset[3] = {
#include "data_inc/D_L16_001B922C.inc"
};

/* First badge caption when unselected. */
s32 mp_badge_icons[4] = {
#include "data_inc/D_L16_001B9258.inc"
};

/* First badge caption when selected. */
s32 mp_badge_selected_icons[4] = {
#include "data_inc/D_L16_001B9268.inc"
};

/* Second badge caption when unselected. */
s32 mp_badge_alt_icons[4] = {
#include "data_inc/D_L16_001B9278.inc"
};

/* Second badge caption when selected. */
s32 mp_badge_alt_selected_icons[4] = {
#include "data_inc/D_L16_001B9288.inc"
};

/* Icon identifiers drawn with skin menu text. */
s32 mp_skin_page_icons[4] = {
#include "data_inc/D_L16_001B9298.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress mp_save_menu_pointers[4] = {
#include "data_inc/D_L16_001BA8D0.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. */
PauseMenu mp_save_menu[1] = {
#include "data_inc/D_L16_001BA8E0.inc"
};

/* Summary rows bound to player counters. */
MatchStatRow mp_summary_stat_rows[8] = {
#include "data_inc/D_L16_001BAE18.inc"
};

/* Rows bound to statistics for the first mode. */
u32 mp_first_mode_stat_rows[100] = {
#include "data_inc/D_L16_001BAF78.inc"
};

/* Rows bound to statistics for the second mode. */
MatchStatRow mp_second_mode_stat_rows[8] = {
#include "data_inc/D_L16_001BB108.inc"
};

/* Rows bound to statistics for the third mode. */
MatchStatRow mp_third_mode_stat_rows[10] = {
#include "data_inc/D_L16_001BB268.inc"
};

/* Sets the duration of the badge scroll in either direction. */
f32 mp_skin_slide_duration[1] = {
#include "data_inc/D_L16_001BBB7C.inc"
};

/* Signed scroll timer that approaches zero. */
f32 mp_skin_slide_timer[1] = {0}; /* D_L16_001BBB84 */

/* The polling routine can clear this flag before returning it. */
u32 mp_setup_pending[1] = {0}; /* D_L16_001BBB98 */

/* Text for the first match variant. */
s32 mp_first_variant_text_id[1] = {
#include "data_inc/D_L16_001BC050.inc"
};

/* Text for the second match variant. */
s32 mp_second_variant_text_id[1] = {
#include "data_inc/D_L16_001BC054.inc"
};

/* Text for the third match variant. */
s32 mp_third_variant_text_id[1] = {
#include "data_inc/D_L16_001BC058.inc"
};

u32 D_L16_001BC05C[1] = {0}; /* D_L16_001BC05C */

/* Options caption for the first multiplayer level. */
s32 mp_first_level_text_id[1] = {
#include "data_inc/D_L16_001BC060.inc"
};

/* Options caption for the second multiplayer level. */
s32 mp_second_level_text_id[1] = {
#include "data_inc/D_L16_001BC064.inc"
};

/* Options caption for the third multiplayer level. */
s32 mp_third_level_text_id[1] = {
#include "data_inc/D_L16_001BC068.inc"
};

/* Options caption for the fourth multiplayer level. */
s32 mp_fourth_level_text_id[1] = {
#include "data_inc/D_L16_001BC06C.inc"
};

s32 mp_match_option_text_ids[8] = {
#include "data_inc/D_L16_001BC070.inc"
};

/* The menu branches on this flag and clears it on reset. */
s32 mp_setup_input_paused[1] = {0}; /* D_L16_001BC580 */

/* Restores the previous setup screen state. */
u32 mp_saved_setup_state[1] = {0}; /* D_L16_001BC588 */

u32 D_L16_001BC58C[1] = {0}; /* D_L16_001BC58C */

/* Points to the first setup item. */
MatchSetupLink mp_first_setup_link[1] = {
#include "data_inc/D_L16_001BC590.inc"
};

/* Points to the second setup item. */
MatchSetupLink mp_second_setup_link[1] = {
#include "data_inc/D_L16_001BC678.inc"
};

/* Points to the third setup item. */
MatchSetupLink mp_third_setup_link[1] = {
#include "data_inc/D_L16_001BC760.inc"
};

/* Updated before drawing and queried for the setup screen colour. */
u32 mp_setup_colours[10] = {
#include "data_inc/D_L16_001BC918.inc"
};

/* First word saves the setup state for a later return. */
u32 mp_setup_saved_state[5] = {
#include "data_inc/D_L16_001BC944.inc"
};

/* Shared up vector for menu models. */
Vec3 mp_slot_camera_up[1] = {
#include "data_inc/D_L16_001BC958.inc"
};

u32 D_L16_001BC964[1] = {0}; /* D_L16_001BC964 */

/* Eye position for each menu model. */
Vec3 mp_slot_camera_eyes[2] = {
#include "data_inc/D_L16_001BC968.inc"
};

/* Three coordinates per menu model target at the start of the block. */
MatchCameraTargets mp_slot_camera_targets[1] = {
#include "data_inc/D_L16_001BC980.inc"
};

/* Duration of a skin change in either direction. */
f32 mp_column_slide_duration[1] = {
#include "data_inc/D_L16_001BC9A0.inc"
};

/* Text bounds selected by column. */
s32 mp_column_regions[2] = {
#include "data_inc/D_L16_001BC9B8.inc"
};

/* Set by option input and checked before updating the page. */
u8 mp_round_counter_paused[1] = {0}; /* D_L16_001BC9CA */

/* The match mode can put this item in the menu entry list. */
LinkedMenuItem mp_first_alternate_item[1] = {
#include "data_inc/D_L16_001BCBD8.inc"
};

/* The match mode can put this item in the menu entry list. */
LinkedMenuItem mp_second_alternate_item[1] = {
#include "data_inc/D_L16_001BCCC0.inc"
};

/* Opacity of the fading counter. */
s32 mp_counter_alpha[1] = {0}; /* D_L16_001BD4AC */

/* First word controls how long the counter remains visible. */
u32 mp_counter_ticks[4] = {
#include "data_inc/D_L16_001BD4B0.inc"
};

/* Display countdown for each score box. */
u32 mp_score_box_ticks[2] = {0}; /* D_L16_001BD4C0 */

/* Opacity for each score box. */
s32 mp_score_box_alpha[2] = {0}; /* D_L16_001BD4C8 */

/* Value formatted in the first score box. */
u32 mp_first_box_score[1] = {0}; /* D_L16_001BD4D0 */

/* First word supplies the second score box. */
u32 mp_second_box_score[] = {
#include "data_inc/D_L16_001BD4D4.inc"
};

/* Prevents repeated initialization in the alternate match mode. */
u8 mp_trigger_primed[1] = {0}; /* D_L16_001BD6FC */

u8 D_L16_001BD6FD[3] = {0}; /* D_L16_001BD6FD */

/* Number of distinct pointers in the registration list. */
u32 mp_registered_pointer_count[1] = {0}; /* D_L16_001BD700 */

/* Initial time copied into a removal slot. */
f32 mp_slot_removal_time[1] = {
#include "data_inc/D_L16_001BD9F8.inc"
};

/* First owner visited by the iteration. */
DataAddress mp_owner_begin[1] = {0}; /* D_L16_001BD9FC */

/* Marker parameters passed with a player mask. */
MpMarkerSize mp_opponent_marker_size[1] = {
#include "data_inc/D_L16_001BDAC8.inc"
};

/* The first word holds a positional sound for the capture node. */
AddressBlock8 mp_positional_sound_slot[1] = {
#include "data_inc/D_L16_001BDC4C.inc"
};

/* First word points to the object containing the crate table. */
u32 mp_crate_manager[3] = {
#include "data_inc/D_L16_001BDDE0.inc"
};

/* Third argument in the first colour setup list. */
VectorSlot mp_edge_position_a[1] = {
#include "data_inc/D_L16_001BE150.inc"
};

/* Resolved sound read during the object update. */
DataAddress mp_slot_upgrade_sound[1] = {0}; /* D_L16_001BE1F4 */

/* Third entry in the first setup list. */
VectorSlot mp_edge_position_b[1] = {
#include "data_inc/D_L16_001BE1F8.inc"
};

/* Cached global sound resolved on first use. */
DataAddress mp_prop_sound[1] = {0}; /* D_L16_001BE29C */

/* Sound resolved before the effect update. */
DataAddress mp_slot_registration_sound[1] = {0}; /* D_L16_001BE2A0 */

/* The low two bits select the mode. */
u8 mp_part_randomization_mode[1] = {0}; /* D_L16_001BE3E4 */

/* Text passed when allocating the skin buffer. */
char mp_skin_arena_alloc_file[18] = {
#include "data_inc/D_L16_001C2780.inc"
};

/* Added to the radius when the target flag is set. */
f32 mp_conditional_radius_increment[1] = {
#include "data_inc/D_L16_001C2E30.inc"
};

/* Assigned to the requested ground speed. */
f32 mp_ground_target_speed[1] = {
#include "data_inc/D_L16_001C2E34.inc"
};

/* Compared with the difference between top and bottom. */
f32 mp_hover_gap_threshold[1] = {
#include "data_inc/D_L16_001C2E38.inc"
};

/* Compared with the hero timer during state changes. */
f32 mp_hero_idle_threshold[1] = {
#include "data_inc/D_L16_001C2E3C.inc"
};

/* Initial direction of the ground probe. */
Vec3 mp_ground_probe_direction[1] = {
#include "data_inc/D_L16_001C3380.inc"
};

/* Scales the probe direction into a displacement. */
f32 mp_ground_push_scale[1] = {
#include "data_inc/D_L16_001C338C.inc"
};

/* One of two buffers selected during the object update. */
VectorSlot mp_first_part_offset[1] = {
#include "data_inc/D_L16_001C33D0.inc"
};

/* Alternate buffer passed with the object matrix. */
VectorBlock mp_second_part_offset[1] = {
#include "data_inc/D_L16_001C33E0.inc"
};

/* Formats a menu item or its selected child. */
char mp_item_value_format[3] = {
#include "data_inc/D_L16_001C8C90.inc"
};

/* Leading tuning values are read in rows of eight floats indexed by multiplayer level. */
u32 mp_level_tuning_start[] = {
#include "data_inc/D_L16_001CECD0.inc"
};

/* First float initializes the best distance. */
u32 mp_nearest_distance[36] = {
#include "data_inc/D_L16_001CF5D8.inc"
};

/* Text identifiers indexed by player during match setup. */
u32 mp_player_name_keys[2] = {
#include "data_inc/D_L16_001CF668.inc"
};

/* Formats the resolved player name. */
char mp_player_name_format[3] = {
#include "data_inc/D_L16_001CF670.inc"
};

char mp_voice_cue_formats[53] = {
#include "data_inc/D_L16_001CF673.inc"
};

char mp_voice_cue_name_0[13] = {
#include "data_inc/D_L16_001CF6A8.inc"
};

u8 D_L16_001CF6B5[3] = {0}; /* D_L16_001CF6B5 */

char mp_voice_cue_name_1[16] = {
#include "data_inc/D_L16_001CF6B8.inc"
};

char mp_voice_cue_name_2[14] = {
#include "data_inc/D_L16_001CF6C8.inc"
};

u16 D_L16_001CF6D6[1] = {0}; /* D_L16_001CF6D6 */

char mp_voice_cue_name_3[9] = {
#include "data_inc/D_L16_001CF6D8.inc"
};

u8 D_L16_001CF6E1[7] = {0}; /* D_L16_001CF6E1 */

char mp_voice_cue_name_4[14] = {
#include "data_inc/D_L16_001CF6E8.inc"
};

u16 D_L16_001CF6F6[1] = {0}; /* D_L16_001CF6F6 */

char mp_voice_cue_name_5[12] = {
#include "data_inc/D_L16_001CF6F8.inc"
};

u32 D_L16_001CF704[1] = {0}; /* D_L16_001CF704 */

char mp_voice_cue_name_6[16] = {
#include "data_inc/D_L16_001CF708.inc"
};

char mp_voice_cue_name_7[13] = {
#include "data_inc/D_L16_001CF718.inc"
};

u8 D_L16_001CF725[3] = {0}; /* D_L16_001CF725 */

char mp_voice_cue_name_8[10] = {
#include "data_inc/D_L16_001CF728.inc"
};

u16 D_L16_001CF732[3] = {0}; /* D_L16_001CF732 */

char mp_voice_cue_name_9[13] = {
#include "data_inc/D_L16_001CF738.inc"
};

u8 D_L16_001CF745[3] = {0}; /* D_L16_001CF745 */

char mp_voice_cue_name_10[12] = {
#include "data_inc/D_L16_001CF748.inc"
};

u32 D_L16_001CF754[2] = {
#include "data_inc/D_L16_001CF754.inc"
};

u32 D_L16_001CF75C[1] = {
#include "data_inc/D_L16_001CF75C.inc"
};

u32 D_L16_001CF760[1] = {
#include "data_inc/D_L16_001CF760.inc"
};

u32 D_L16_001CF764[1] = {
#include "data_inc/D_L16_001CF764.inc"
};

u32 D_L16_001CF768[1] = {
#include "data_inc/D_L16_001CF768.inc"
};

u32 D_L16_001CF76C[1] = {
#include "data_inc/D_L16_001CF76C.inc"
};

u32 D_L16_001CF770[1] = {
#include "data_inc/D_L16_001CF770.inc"
};

u32 D_L16_001CF774[1] = {
#include "data_inc/D_L16_001CF774.inc"
};

u32 D_L16_001CF778[1] = {
#include "data_inc/D_L16_001CF778.inc"
};

u32 D_L16_001CF77C[1] = {
#include "data_inc/D_L16_001CF77C.inc"
};

u32 D_L16_001CF780[1] = {
#include "data_inc/D_L16_001CF780.inc"
};

u32 D_L16_001CF784[1] = {
#include "data_inc/D_L16_001CF784.inc"
};

u32 D_L16_001CF788[1] = {
#include "data_inc/D_L16_001CF788.inc"
};

u32 D_L16_001CF78C[1] = {
#include "data_inc/D_L16_001CF78C.inc"
};

u32 D_L16_001CF790[1] = {
#include "data_inc/D_L16_001CF790.inc"
};

u32 D_L16_001CF794[1] = {
#include "data_inc/D_L16_001CF794.inc"
};

u32 D_L16_001CF798[1] = {
#include "data_inc/D_L16_001CF798.inc"
};

u32 D_L16_001CF79C[1] = {
#include "data_inc/D_L16_001CF79C.inc"
};

u32 D_L16_001CF7A0[1] = {
#include "data_inc/D_L16_001CF7A0.inc"
};

u32 D_L16_001CF7A4[1] = {
#include "data_inc/D_L16_001CF7A4.inc"
};

u32 D_L16_001CF7A8[1] = {
#include "data_inc/D_L16_001CF7A8.inc"
};

u32 D_L16_001CF7AC[1] = {
#include "data_inc/D_L16_001CF7AC.inc"
};

/* Starting nearest distance in the spawn search. */
u32 mp_spawn_initial_distance[1] = {
#include "data_inc/D_L16_001CF858.inc"
};

/* The first float initializes the local distance comparison. */
u32 mp_spawn_distance[31] = {
#include "data_inc/D_L16_001CF85C.inc"
};

/* Message passed for each screen during the match update. */
char mp_match_rule_hint[17] = {
#include "data_inc/D_L16_001CF8D8.inc"
};

u8 D_L16_001CF8E9[7] = {0}; /* D_L16_001CF8E9 */

/* Substitute text when no leader name is available. */
char mp_missing_leader_name[8] = {0}; /* D_L16_001CF8F0 */

/* Hint for a dominant blue side. */
char mp_blue_domination_hint[18] = {
#include "data_inc/D_L16_001CF8F8.inc"
};

u16 D_L16_001CF90A[3] = {0}; /* D_L16_001CF90A */

/* Hint for a dominant red side. */
char mp_red_domination_hint[17] = {
#include "data_inc/D_L16_001CF910.inc"
};

u8 D_L16_001CF921[7] = {0}; /* D_L16_001CF921 */

/* Hint shown when the score panel changes leader. */
char mp_lead_taken_hint[16] = {
#include "data_inc/D_L16_001CF928.inc"
};

/* Hint when the second team takes the lead. */
char mp_second_team_lead_hint[15] = {
#include "data_inc/D_L16_001CF938.inc"
};

u8 D_L16_001CF947[1] = {0}; /* D_L16_001CF947 */

/* Hint when the first team takes the lead. */
char mp_first_team_lead_hint[14] = {
#include "data_inc/D_L16_001CF948.inc"
};

u16 D_L16_001CF956[1] = {0}; /* D_L16_001CF956 */

/* Hint used for the thirty second warning. */
char mp_thirty_second_hint[18] = {
#include "data_inc/D_L16_001CF958.inc"
};

u16 D_L16_001CF96A[3] = {0}; /* D_L16_001CF96A */

/* Hint used for the ten second warning. */
char mp_ten_second_hint[18] = {
#include "data_inc/D_L16_001CF970.inc"
};

/* Four integers copied before adjusting the middle fields for the requested count. */
s32 mp_result_layout_base[4] = {
#include "data_inc/D_L16_001CFC78.inc"
};

/* Formats numeric columns on the results pages. */
char mp_result_number_format[3] = {
#include "data_inc/D_L16_001CFC88.inc"
};

/* Formats two localized strings together. */
char mp_status_line_format[6] = {
#include "data_inc/D_L16_001CFCA8.inc"
};

/* Left edges by layout and side. */
s32 mp_panel_left[10] = {
#include "data_inc/D_L16_001CFE30.inc"
};

/* Right edges by layout and side. */
s32 mp_panel_right[10] = {
#include "data_inc/D_L16_001CFE58.inc"
};

/* Top edges by layout and side. */
s32 mp_panel_top[10] = {
#include "data_inc/D_L16_001CFE80.inc"
};

/* Bottom edges by layout and side. */
s32 mp_panel_bottom[10] = {
#include "data_inc/D_L16_001CFEA8.inc"
};

/* Individual display colours by layout and side. */
s32 mp_panel_colours[10] = {
#include "data_inc/D_L16_001CFED0.inc"
};

/* Team display colours by layout and side. */
s32 mp_team_panel_colours[10] = {
#include "data_inc/D_L16_001CFEF8.inc"
};

/* Number of individual entries drawn and animated for each layout. */
u32 mp_panel_counts[6] = {
#include "data_inc/D_L16_001CFF20.inc"
};

/* Number of team entries drawn and animated for each layout. */
u32 mp_team_panel_counts[6] = {
#include "data_inc/D_L16_001CFF38.inc"
};

/* Icon width factors indexed by entry kind. */
f32 mp_panel_widths[8] = {
#include "data_inc/D_L16_001CFF50.inc"
};

/* Icon height factors indexed by entry kind at the start of the block. */
u32 mp_panel_heights[36] = {
#include "data_inc/D_L16_001CFF70.inc"
};

char D_L16_001D0002[22] = {
#include "data_inc/D_L16_001D0002.inc"
};

/* Four integers used by the caption icon routine. */
s32 mp_default_pickup_icons[4] = {
#include "data_inc/D_L16_001D0018.inc"
};

/* Formats a value referenced by a statistics row. */
char mp_stat_number_format[3] = {
#include "data_inc/D_L16_001D00D8.inc"
};

/* Formats numeric settings for menu text. */
char mp_settings_number_format[3] = {
#include "data_inc/D_L16_001D0238.inc"
};

u8 D_L16_001D023B[5] = {0}; /* D_L16_001D023B */

/* Formats localized settings as text. */
char mp_settings_label_format[3] = {
#include "data_inc/D_L16_001D0240.inc"
};

u8 D_L16_001D0243[5] = {0}; /* D_L16_001D0243 */

/* Initial text for both options before resolving their labels. */
char mp_option_default_text[8] = {0}; /* D_L16_001D0248 */

/* Formats an option label together with its value. */
char mp_option_pair_format[8] = {
#include "data_inc/D_L16_001D0250.inc"
};

/* Formats the fading counter. */
char mp_counter_format[3] = {
#include "data_inc/D_L16_001D0358.inc"
};

/* Shared number format for both score boxes. */
char mp_score_box_format[5] = {
#include "data_inc/D_L16_001D03E8.inc"
};

u8 D_L16_001D03ED[3] = {0}; /* D_L16_001D03ED */

/* Left edge of each score box. */
s32 mp_score_box_left[2] = {
#include "data_inc/D_L16_001D03F0.inc"
};

/* Right edge of each score box. */
s32 mp_score_box_right[2] = {
#include "data_inc/D_L16_001D03F8.inc"
};

/* Top edge of each score box. */
s32 mp_score_box_top[2] = {
#include "data_inc/D_L16_001D0400.inc"
};

/* Bottom edge of each score box. */
s32 mp_score_box_bottom[2] = {
#include "data_inc/D_L16_001D0408.inc"
};

/* Base colours combined with the current opacity. */
s32 mp_score_box_colours[2] = {
#include "data_inc/D_L16_001D0410.inc"
};

/* Horizontal position for each score. */
s32 mp_score_text_x[2] = {
#include "data_inc/D_L16_001D0418.inc"
};

/* First pair supplies the vertical positions for both scores. */
s32 mp_score_text_y[32] = {
#include "data_inc/D_L16_001D0420.inc"
};

/* Name used when starting the level modules. */
char mp_coop_archive_path[] = {
#include "data_inc/D_L16_001D04D8.inc"
};

/* The object selects a value by side. */
s32 mp_side_values[2] = {
#include "data_inc/D_L16_001D3688.inc"
};

/* Lower bound of the random timer for each side. */
f32 mp_side_timer_low[2] = {
#include "data_inc/D_L16_001D3690.inc"
};

/* Upper bound of the random timer for each side. */
f32 mp_side_timer_high[2] = {
#include "data_inc/D_L16_001D3698.inc"
};

/* Shown on both screens when the second flag is taken. */
char mp_second_flag_taken_hint[24] = {
#include "data_inc/D_L16_001D3F38.inc"
};

/* Shown on both screens when the first flag is taken. */
char mp_first_flag_taken_hint[23] = {
#include "data_inc/D_L16_001D3F50.inc"
};

u8 D_L16_001D3F67[1] = {0}; /* D_L16_001D3F67 */

/* Announces the return of the second flag. */
char mp_second_flag_return_hint[24] = {
#include "data_inc/D_L16_001D3F68.inc"
};

/* Announces the return of the first flag. */
char mp_first_flag_return_hint[23] = {
#include "data_inc/D_L16_001D3F80.inc"
};

u8 D_L16_001D3F97[1] = {0}; /* D_L16_001D3F97 */

/* Score announcement for the second flag. */
char mp_second_flag_score_hint[16] = {
#include "data_inc/D_L16_001D3F98.inc"
};

/* Score announcement for the first flag. */
char mp_first_flag_score_hint[17] = {
#include "data_inc/D_L16_001D3FA8.inc"
};

/* The first three floats control the damped angle update. */
SpringBlock mp_angle_spring[1] = {
#include "data_inc/D_L16_001D3FF8.inc"
};

/* Hint addressed to the player using the jump pad. */
char mp_jump_pad_hint[14] = {
#include "data_inc/D_L16_001D4B38.inc"
};

/* Shared announcement when the second team advances. */
char mp_second_team_objective_hint[15] = {
#include "data_inc/D_L16_001D4E10.inc"
};

/* Sent to the player touching the force field. */
char mp_forcefield_contact_hint[24] = {
#include "data_inc/D_L16_001D4F40.inc"
};

/* Prompt for lowering the force field. */
char mp_lower_forcefield_hint[22] = {
#include "data_inc/D_L16_001D4F58.inc"
};

/* Jump table of a switch in UpdateRespawn. */
u32 switch_update_respawn[6] = {
#include "data_inc/D_L16_001D57F0.inc"
};

/* Text passed when allocating the table pool. */
char mp_pool_allocation_label[38] = {
#include "data_inc/D_L16_001D6128.inc"
};

/* Effect entries selected by an object byte. */
MpDebrisMotion mp_fragment_motion[7] = {
#include "data_inc/D_L16_001D6248.inc"
};

/* Variant keys used to create fragments and identify the selected object entry. */
s32 mp_fragment_keys[8] = {
#include "data_inc/D_L16_001D62F0.inc"
};

/* Seven local offsets transformed by the source object. */
MatchFragmentOffsets mp_fragment_offsets[1] = {
#include "data_inc/D_L16_001D6310.inc"
};

/* Parameters passed with each fragment direction. */
MpDebrisSettings mp_fragment_launch_settings[1] = {
#include "data_inc/D_L16_001D6368.inc"
};

/* Passed with the movement state during the update. */
SpringBlock mp_prop_bob_spring[1] = {
#include "data_inc/D_L16_001D73A8.inc"
};

/* Integer table passed during initial actor setup. */
s32 mp_actor_piece_settings[46] = {
#include "data_inc/D_L16_001D79F8.inc"
};

/* The leading floats limit yaw changes by level. */
u32 mp_turn_limits[] = {
#include "data_inc/D_L16_001D8158.inc"
};

char D_L17_001C3480[2] = {
#include "data_inc/D_L17_001C3480.inc"
};

u32 D_PAL_L16_001A3588[13] = {
#include "data_inc/D_PAL_L16_001A3588.inc"
};

u32 D_PAL_L16_001D0A74[2] = {
#include "data_inc/D_PAL_L16_001D0A74.inc"
};
