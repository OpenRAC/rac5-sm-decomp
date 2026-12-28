/* Returns a word indexed from one after checking the index. */
s32 item_select_colors[8] = {
#include "data_inc/D_L01_001EF188.inc"
};

/* Set after the one time setup calls. */
u8 level_setup_done[1] = {0}; /* D_L01_001EF240 */

/* Startup stores the handle for the first lookup or an invalid sentinel. */
u32 level_primary_handle[1] = {
#include "data_inc/D_L01_001EF2A4.inc"
};

/* Startup enables all bits and the slot loop tests one bit per slot. */
u32 level_slot_mask[1] = {
#include "data_inc/D_L01_001EF2A8.inc"
};

/* Startup counts the resolved slots and the slot loop reads this bound. */
u8 level_slot_count[1] = {0}; /* D_L01_001EF2AC */

/* Controls the extra copy when restoring staged records. */
u8 restore_extra_data[1] = {
#include "data_inc/D_L01_001EF2B8.inc"
};

/* Bits removed from the combined volume flags before clearing this mask. */
u32 trigger_clear_mask[1] = {0}; /* D_L01_001EF3C4 */

/* Bits added to the volume flags before clearing this mask. */
u32 trigger_set_mask[1] = {0}; /* D_L01_001EF3C8 */

/* Points to the active backup of world instances. */
DataAddress world_backup_slot[1] = {0}; /* D_L01_001EF3CC */

/* Startup saves the low bits of the second header word. */
u32 level_header_low_bits[1] = {0}; /* D_L01_001EF3D0 */

/* Points past the first two words of the loaded block. */
u32 level_payload_start[1] = {0}; /* D_L01_001EF3D4 */

/* Enables the point test against registered volumes. */
u8 trigger_volumes_enabled[28] = {
#include "data_inc/D_L01_001EF3D8.inc"
};

/* Level number copied into game state after the transition. */
s32 pending_level_number[1] = {
#include "data_inc/D_L01_001EF3F8.inc"
};

/* Countdown reset on activity. */
u32 frontend_idle_ticks[1] = {
#include "data_inc/D_L01_001EF3FC.inc"
};

/* Tracks the fade and delay before changing levels. */
u32 level_exit_phase[1] = {0}; /* D_L01_001EF400 */

/* First word counts down after the exit fade. */
u8 level_exit_delay[] = {
#include "data_inc/D_L01_001EF404.inc"
};

/* Readiness flag for the notification sequence. */
u8 notification_ready[1] = {0}; /* D_L01_001EF408 */

/* Frame update counts down to the mode check. */
s32 mode_change_delay[1] = {0}; /* D_L01_001EF410 */

/* Phase of the notification toggle sequence. */
u32 notification_phase[1] = {0}; /* D_L01_001EF420 */

/* First byte prevents repeating the level change. */
u8 level_exit_applied[] = {
#include "data_inc/D_L01_001EF430.inc"
};

/* First word counts frames and supplies timing for effects. */
u32 game_frame_counter[] = {
#include "data_inc/D_L01_001F3FB8.inc"
};

/* Level selection passes the saved value to the mode change routine. */
u32 requested_level_number[1] = {
#include "data_inc/D_L01_001F3FCC.inc"
};

u32 receive_mailbox_id[1] = {0}; /* D_L01_001F4354 */

/* First word receives a mailbox payload value. */
s32 mailbox_received_argument[] = {
#include "data_inc/D_L01_001F435C.inc"
};

/* Cleared after accepting or cancelling the first request. */
u8 confirmation_pending[1] = {0}; /* D_L01_001F4498 */

/* Checked after the first request and cleared on acceptance. */
u8 alternate_confirmation_pending[11] = {
#include "data_inc/D_L01_001F4499.inc"
};

/* Record setup caches the budget and uses it to compute the weight per atom. */
s32 level_record_budget[1] = {
#include "data_inc/D_L01_001F44A4.inc"
};

/* Set during initialization of the level record manager. */
s32 record_manager_init_flag[1] = {0}; /* D_L01_001F44A8 */

u32 D_L01_001F44AC[1] = {0}; /* D_L01_001F44AC */

/* The atom manager copies the settings after filling the links and slot count. The last word is unidentified. */
AtomSettings level_atom_settings[1] = {
#include "data_inc/D_L01_001F44B0.inc"
};

/* Consumed by the timer to suppress one frame step. */
u8 skip_frame_step[26] = {
#include "data_inc/D_L01_001F4535.inc"
};

/* Optional callback invoked during object processing */
u32 object_event_callback[1] = {0}; /* D_L01_001F6154 */

/* Scales the displacement along the surface normal */
f32 marker_normal_scale[1] = {
#include "data_inc/D_L01_001F61E4.inc"
};

/* The options display reads the fade for each entry. */
f32 option_fades[4] = {0}; /* D_L01_001F61EC */

/* Address used to access controller input and port state. */
u32 controller_state_address[1] = {
#include "data_inc/D_L01_001F625C.inc"
};

/* Palette sampled randomly for the blur effect */
s32 edge_blur_colors[4] = {
#include "data_inc/D_L01_001F6440.inc"
};

/* Frame timestamp subtracted from the CPU completion time. */
u32 cpu_time_start[2] = {0}; /* D_L01_001F6730 */

/* Starts with the timestamp used to measure the next frame interval. */
u32 stat_previous_frame_time[8] = {
#include "data_inc/D_L01_001F6750.inc"
};

/* Swap counter used when ending a loading frame. */
s32 loading_frame_swap_count[1] = {0}; /* D_L01_001F6844 */

/* Initial level copied when queuing a message */
s32 help_initial_level[2] = {
#include "data_inc/D_L01_001FC2B8.inc"
};

/* Sets the x coordinate of the base image. */
u16 level_select_base_x[1] = {
#include "data_inc/D_L01_001FEF3C.inc"
};

u16 D_L01_001FEF3E[1] = {0}; /* D_L01_001FEF3E */

/* Sets the y coordinate of the base image. */
u16 level_select_base_y[1] = {
#include "data_inc/D_L01_001FEF40.inc"
};

u16 D_L01_001FEF42[1] = {0}; /* D_L01_001FEF42 */

/* Sets the width of the base image. */
u16 level_select_base_width[1] = {
#include "data_inc/D_L01_001FEF44.inc"
};

u16 D_L01_001FEF46[1] = {0}; /* D_L01_001FEF46 */

/* Sets the height of the base image. */
u16 level_select_base_height[1] = {
#include "data_inc/D_L01_001FEF48.inc"
};

u16 D_L01_001FEF4A[1] = {0}; /* D_L01_001FEF4A */

/* Sets the x coordinate of the planet image. */
u16 level_select_planet_x[1] = {
#include "data_inc/D_L01_001FEF4C.inc"
};

u16 D_L01_001FEF4E[1] = {0}; /* D_L01_001FEF4E */

/* Sets the y coordinate of the planet image. */
u16 level_select_planet_y[1] = {
#include "data_inc/D_L01_001FEF50.inc"
};

u16 D_L01_001FEF52[1] = {0}; /* D_L01_001FEF52 */

/* Sets the width of the planet image. */
u16 level_select_planet_width[1] = {
#include "data_inc/D_L01_001FEF54.inc"
};

u16 D_L01_001FEF56[1] = {0}; /* D_L01_001FEF56 */

/* Sets the height of the planet image. */
u16 level_select_planet_height[1] = {
#include "data_inc/D_L01_001FEF58.inc"
};

/* Identifies the slot drawn at the interpolated size. */
s32 level_select_animated_slot[1] = {
#include "data_inc/D_L01_001FEF68.inc"
};

/* Positions and picture indices shared by loading and drawing. */
LevelSelectSlot level_select_slots[10] = {
#include "data_inc/D_L01_001FEFA8.inc"
};

/* Blocks menu updates and drawing until the panel resumes. */
u8 level_select_suspended[1] = {0}; /* D_L01_001FF000 */

/* Selects the transition phase and suppresses preview drawing during the change. */
s32 item_set_transition_state[1] = {0}; /* D_L01_00202C48 */

/* Counts updates between fading out and replacing the current item. */
u32 item_set_transition_ticks[1] = {0}; /* D_L01_00202C58 */

/* Triggers the item request when the transition counter reaches it. */
u32 item_set_load_tick[1] = {
#include "data_inc/D_L01_00202C5C.inc"
};

/* The first field scales the horizontal component of the sprite right vector. */
ShimmerSettings shimmer_settings[1] = {
#include "data_inc/D_L01_00206A4C.inc"
};

/* Points to the active level records including lighting and object classes. */
u32 level_asset_table[1] = {0}; /* D_L01_00206D90 */

/* Added to relative offsets when activating level objects. */
u32 level_asset_base[2] = {
#include "data_inc/D_L01_00206D94.inc"
};

/* First word tracks bytes left as archive chunks are read. */
u32 wad_bytes_remaining[3] = {
#include "data_inc/D_L01_00206E80.inc"
};

/* First word supplies the context for asset lookup by signature. */
u32 wad_asset_context[] = {
#include "data_inc/D_L01_00206E8C.inc"
};

/* Default factors indexed by the first validated argument. */
u32 default_multiplier_bases[4] = {
#include "data_inc/D_L01_00206EF8.inc"
};

/* Alternate factors selected by the second validated argument. */
u32 alternate_multiplier_bases[4] = {
#include "data_inc/D_L01_00206F08.inc"
};

/* Text keys indexed by level number after remapping. */
s32 level_name_keys[12] = {
#include "data_inc/D_L01_00206F58.inc"
};

/* Incremented before packing the slot index into the handle. */
u16 priority_slot_generation[] = {
#include "data_inc/D_L01_0020771E.inc"
};

/* Tag scan clears or sets the leading flag. */
u8 tag_lookup_latch[] = {
#include "data_inc/D_L01_002087A5.inc"
};

/* Packed key updated before resolving the effect handle. */
u32 decoy_ring_descriptor[1] = {
#include "data_inc/D_L01_00208A8C.inc"
};

/* Clock hour decoded at activation. */
s32 teleporter_start_hour[1] = {0}; /* D_L01_00208E50 */

/* Clock minute decoded at activation. */
s32 teleporter_start_minute[1] = {0}; /* D_L01_00208E54 */

/* Clock seconds converted to floating point at activation. */
f32 teleporter_start_seconds[1] = {0}; /* D_L01_00208E58 */

/* Frame saved at activation to measure elapsed time. */
u32 teleporter_start_frame[] = {
#include "data_inc/D_L01_00208E5C.inc"
};

FrameInfoPrefix vector_new_frame_prefix[1] = {
#include "data_inc/D_L01_0020999C.inc"
};

u32 D_L01_002099A8[1] = {
#include "data_inc/D_L01_002099A8.inc"
};

u32 vector_new_frame_tail[14] = {
#include "data_inc/D_L01_002099AC.inc"
};

/* Address called by terminate and replaced by its setter. */
u32 terminate_handler[1] = {
#include "data_inc/D_L01_002099E4.inc"
};

/* Address called by unexpected and replaced by its setter. */
u32 unexpected_handler[1] = {
#include "data_inc/D_L01_00209FDC.inc"
};

u32 D_L01_0020B384[1] = {
#include "data_inc/D_L01_0020B384.inc"
};

/* Second argument selects the value passed to the helper. */
u32 attachment_slot_hashes[6] = {
#include "data_inc/D_L01_0020B498.inc"
};

/* Returns a word selected by index. */
u32 scaled_index_values[14] = {
#include "data_inc/D_L01_0020B730.inc"
};

/* Jump table of a switch in ApplyLevelUnlocks. */
u32 switch_apply_level_unlocks[10] = {
#include "data_inc/D_L01_0020BD90.inc"
};

/* Helper result and scale select an entry in this table. */
s32 level_mode_lookup[58] = {
#include "data_inc/D_L01_0020BE40.inc"
};

/* Entry sizes and counts for level kind one. */
LevelPoolSpec level_pools_one[5] = {
#include "data_inc/D_L01_0020BF30.inc"
};

/* Entry sizes and counts for level kind two. */
LevelPoolSpec level_pools_two[6] = {
#include "data_inc/D_L01_0020BF58.inc"
};

/* Entry sizes and counts for level kind three. */
LevelPoolSpec level_pools_three[5] = {
#include "data_inc/D_L01_0020BF88.inc"
};

/* Entry sizes and counts for level kind four. */
LevelPoolSpec level_pools_four[5] = {
#include "data_inc/D_L01_0020BFB0.inc"
};

/* Entry sizes and counts for level kind five. */
LevelPoolSpec level_pools_five[5] = {
#include "data_inc/D_L01_0020BFD8.inc"
};

/* Entry sizes and counts for level kind six. */
LevelPoolSpec level_pools_six[5] = {
#include "data_inc/D_L01_0020C000.inc"
};

/* Entry sizes and counts for level kind seven. */
LevelPoolSpec level_pools_seven[4] = {
#include "data_inc/D_L01_0020C028.inc"
};

/* Entry sizes and counts for level kind eight. */
LevelPoolSpec level_pools_eight[6] = {
#include "data_inc/D_L01_0020C048.inc"
};

/* Entry sizes and counts for level kind nine. */
LevelPoolSpec level_pools_nine[3] = {
#include "data_inc/D_L01_0020C078.inc"
};

/* Entry sizes and counts for level kind ten. */
LevelPoolSpec level_pools_ten[5] = {
#include "data_inc/D_L01_0020C090.inc"
};

/* Entry sizes and counts for level kind twenty two and twenty three. */
LevelPoolSpec level_pools_twenty_two_and_twenty_three[1] = {
#include "data_inc/D_L01_0020C0B8.inc"
};

/* Entry sizes and counts for level kind sixteen to nineteen. */
LevelPoolSpec level_pools_sixteen_to_nineteen[4] = {
#include "data_inc/D_L01_0020C0C0.inc"
};

/* Entry sizes and counts for level kind twenty. */
LevelPoolSpec level_pools_twenty[1] = {
#include "data_inc/D_L01_0020C0E0.inc"
};

/* Entry sizes and counts for the default pool setup. */
LevelPoolSpec level_pools_default[1] = {
#include "data_inc/D_L01_0020C0E8.inc"
};

/* Entry sizes and counts for level kind fifteen and twenty one. */
LevelPoolSpec level_pools_fifteen_and_twenty_one[1] = {
#include "data_inc/D_L01_0020C0F0.inc"
};

u32 D_L01_0020C0F8[2] = {0}; /* D_L01_0020C0F8 */

/* Jump table of a switch in InitLevel. */
u32 switch_init_level[24] = {
#include "data_inc/D_L01_0020C100.inc"
};

/* Jump table of a switch in RunPendingGameRequest. */
u32 switch_run_pending_game_request[10] = {
#include "data_inc/D_L01_0020C2A0.inc"
};

u32 D_L01_0020C2C8[2] = {0}; /* D_L01_0020C2C8 */

/* Jump table of a switch in RunStateEntryAction. */
u32 switch_run_state_entry_action[10] = {
#include "data_inc/D_L01_0020C2D0.inc"
};

char D_L01_0020C2F8[18] = {
#include "data_inc/D_L01_0020C2F8.inc"
};

/* Diagnostic text passed by the weapon check. */
char item_lookup_failure_help[14] = {
#include "data_inc/D_L01_0020C778.inc"
};

/* Selected index chooses the return value. */
s32 capped_mode_lookup[4] = {
#include "data_inc/D_L01_0020CC60.inc"
};

/* Diagnostic text passed to the error handler. */
char registration_help[21] = {
#include "data_inc/D_L01_0020CC78.inc"
};

u8 D_L01_0020CC8D[3] = {0}; /* D_L01_0020CC8D */

/* Lookup subtracts one from the index before reading a word. */
u32 slot_scan_lengths[10] = {
#include "data_inc/D_L01_0020CC90.inc"
};

/* Slot index selects a threshold for the counter test. */
CounterThresholdStorage counter_threshold[1] = {
#include "data_inc/D_L01_0020CCB8.inc"
};

/* Source name passed to record table allocation. */
char record_manager_source[19] = {
#include "data_inc/D_L01_0020D048.inc"
};

u8 D_L01_0020D05B[5] = {0}; /* D_L01_0020D05B */

/* Level setting selects the initial allocation budget. */
s32 record_manager_budgets[12] = {
#include "data_inc/D_L01_0020D060.inc"
};

/* Initial link copied during record setup. */
RecordManagerLink record_link_template[1] = {0}; /* D_L01_0020D098 */

DataAddress atom_settings_name_ptr[1] = {
#include "data_inc/D_L01_0020D0F0.inc"
};

u32 D_L01_0020D0F4[25] = {
#include "data_inc/D_L01_0020D0F4.inc"
};

/* Loop treats the first ten words as a range. */
RecordLookupStorage record_lookup[1] = {
#include "data_inc/D_L01_0020D158.inc"
};

/* Buffer setup passes this text with the buffer size. */
char resource_entry_key[25] = {
#include "data_inc/D_L01_0020D798.inc"
};

/* Index selects the argument used for both transform calls. */
s32 attached_frame_indices[2] = {
#include "data_inc/D_L01_0020DB10.inc"
};

/* Offset distance for each attached part. */
f32 attached_part_distances[2] = {
#include "data_inc/D_L01_0020DB18.inc"
};

/* Point transformation uses three offset triples at the start. */
u32 triangle_offset[] = {
#include "data_inc/D_L01_0020DB20.inc"
};

/* Stored as the link value when the record is initialized. */
u32 record_link[43] = {
#include "data_inc/D_L01_0020DD98.inc"
};

/* An object field selects the integer passed after the object. */
s32 directional_transition_ids[4] = {
#include "data_inc/D_L01_0020E8C0.inc"
};

/* Jump table of a switch in RunPendingTransition. */
u32 switch_run_pending_transition[11] = {
#include "data_inc/D_L01_0020EC10.inc"
};

u32 D_L01_0020EC3C[1] = {0}; /* D_L01_0020EC3C */

/* Searched in order for a matching record key. */
TrackLookup actor_record_key_pairs[4] = {
#include "data_inc/D_L01_0020F5C8.inc"
};

/* Signature calculation indexes the leading table with the input byte combined with the low signature byte. */
u32 g_signatureTable[] = {
#include "data_inc/D_L01_00217140.inc"
};

/* Copied into the same field of both mesh vertices. */
f32 quad_vertex_component[1] = {
#include "data_inc/D_L01_002176C0.inc"
};

/* The configuration reader accepts this spelling for true regardless of case. */
char config_true_token[8] = {
#include "data_inc/D_L01_00217728.inc"
};

/* The full word comparison selects true only after the initial letter checks. */
char config_on_token[3] = {
#include "data_inc/D_L01_00217730.inc"
};

u8 D_L01_00217733[5] = {0}; /* D_L01_00217733 */

/* The configuration reader accepts this spelling for true regardless of case. */
char config_yes_token[4] = {
#include "data_inc/D_L01_00217738.inc"
};

u32 D_L01_0021773C[1] = {0}; /* D_L01_0021773C */

/* The configuration reader accepts this spelling for false regardless of case. */
char config_false_token[8] = {
#include "data_inc/D_L01_00217740.inc"
};

/* The configuration reader accepts this spelling for false regardless of case. */
char config_off_token[4] = {
#include "data_inc/D_L01_00217748.inc"
};

u32 D_L01_0021774C[1] = {0}; /* D_L01_0021774C */

/* The configuration reader accepts this spelling for false regardless of case. */
char config_no_token[3] = {
#include "data_inc/D_L01_00217750.inc"
};

u8 D_L01_00217753[5] = {0}; /* D_L01_00217753 */

/* Source file passed to the configuration allocator. */
char config_alloc_source[25] = {
#include "data_inc/D_L01_00217758.inc"
};

/* Jump table of a switch in ParseConfigEntryValues. */
u32 switch_parse_config_entry_values[10] = {
#include "data_inc/D_L01_002177B0.inc"
};

char D_L01_002177D8[3] = {
#include "data_inc/D_L01_002177D8.inc"
};

/* Separates fields in the output line. */
char config_field_separator[2] = {
#include "data_inc/D_L01_00217808.inc"
};

u16 D_L01_0021780A[3] = {0}; /* D_L01_0021780A */

/* Introduces the value list in the output line. */
char config_value_separator[3] = {
#include "data_inc/D_L01_00217810.inc"
};

u8 D_L01_00217813[5] = {0}; /* D_L01_00217813 */

/* Ends an automatically written configuration line. */
char config_write_suffix[19] = {
#include "data_inc/D_L01_00217818.inc"
};

u8 D_L01_0021782B[5] = {0}; /* D_L01_0021782B */

/* Jump table of a switch in WriteConfigEntry. */
u32 switch_write_config_entry[22] = {
#include "data_inc/D_L01_00217830.inc"
};

u32 D_L01_00217888[2] = {0}; /* D_L01_00217888 */

char level_config_key_0[13] = {
#include "data_inc/D_L01_00217890.inc"
};

u8 D_L01_0021789D[3] = {0}; /* D_L01_0021789D */

u32 D_L01_002178A0[1] = {
#include "data_inc/D_L01_002178A0.inc"
};

u32 D_L01_002178A4[9] = {
#include "data_inc/D_L01_002178A4.inc"
};

char level_config_key_1[13] = {
#include "data_inc/D_L01_002178C8.inc"
};

u8 D_L01_002178D5[3] = {0}; /* D_L01_002178D5 */

u32 D_L01_002178D8[1] = {
#include "data_inc/D_L01_002178D8.inc"
};

u32 D_L01_002178DC[9] = {
#include "data_inc/D_L01_002178DC.inc"
};

char level_config_key_2[8] = {
#include "data_inc/D_L01_00217900.inc"
};

u32 D_L01_00217908[1] = {
#include "data_inc/D_L01_00217908.inc"
};

u32 D_L01_0021790C[9] = {
#include "data_inc/D_L01_0021790C.inc"
};

char level_config_key_3[10] = {
#include "data_inc/D_L01_00217930.inc"
};

u16 D_L01_0021793A[3] = {0}; /* D_L01_0021793A */

u32 D_L01_00217940[1] = {
#include "data_inc/D_L01_00217940.inc"
};

u32 D_L01_00217944[9] = {
#include "data_inc/D_L01_00217944.inc"
};

char level_config_key_4[5] = {
#include "data_inc/D_L01_00217968.inc"
};

u8 D_L01_0021796D[3] = {0}; /* D_L01_0021796D */

u32 D_L01_00217970[1] = {
#include "data_inc/D_L01_00217970.inc"
};

u32 D_L01_00217974[9] = {
#include "data_inc/D_L01_00217974.inc"
};

char level_config_key_5[10] = {
#include "data_inc/D_L01_00217998.inc"
};

u16 D_L01_002179A2[3] = {0}; /* D_L01_002179A2 */

u32 D_L01_002179A8[1] = {
#include "data_inc/D_L01_002179A8.inc"
};

u32 D_L01_002179AC[9] = {
#include "data_inc/D_L01_002179AC.inc"
};

char level_config_key_6[5] = {
#include "data_inc/D_L01_002179D0.inc"
};

u8 D_L01_002179D5[3] = {0}; /* D_L01_002179D5 */

u32 D_L01_002179D8[1] = {
#include "data_inc/D_L01_002179D8.inc"
};

u32 D_L01_002179DC[9] = {
#include "data_inc/D_L01_002179DC.inc"
};

char level_config_key_7[16] = {
#include "data_inc/D_L01_00217A00.inc"
};

u32 D_L01_00217A10[1] = {
#include "data_inc/D_L01_00217A10.inc"
};

char section_config_key_24[8] = {
#include "data_inc/D_L01_00217C30.inc"
};

u32 D_L01_00217C38[1] = {
#include "data_inc/D_L01_00217C38.inc"
};

u32 D_L01_00217C3C[9] = {
#include "data_inc/D_L01_00217C3C.inc"
};

char section_config_key_25[14] = {
#include "data_inc/D_L01_00217C60.inc"
};

u16 D_L01_00217C6E[1] = {0}; /* D_L01_00217C6E */

u32 D_L01_00217C70[1] = {
#include "data_inc/D_L01_00217C70.inc"
};

u32 D_L01_00217C74[9] = {
#include "data_inc/D_L01_00217C74.inc"
};

char section_config_key_26[7] = {
#include "data_inc/D_L01_00217C98.inc"
};

u8 D_L01_00217C9F[1] = {0}; /* D_L01_00217C9F */

u32 D_L01_00217CA0[1] = {
#include "data_inc/D_L01_00217CA0.inc"
};

u32 D_L01_00217CA4[9] = {
#include "data_inc/D_L01_00217CA4.inc"
};

char section_config_key_27[12] = {
#include "data_inc/D_L01_00217CC8.inc"
};

u32 D_L01_00217CD4[1] = {0}; /* D_L01_00217CD4 */

u32 D_L01_00217CD8[1] = {
#include "data_inc/D_L01_00217CD8.inc"
};

u32 D_L01_00217CDC[9] = {
#include "data_inc/D_L01_00217CDC.inc"
};

char section_config_key_28[14] = {
#include "data_inc/D_L01_00217D00.inc"
};

u16 D_L01_00217D0E[1] = {0}; /* D_L01_00217D0E */

u32 D_L01_00217D10[1] = {
#include "data_inc/D_L01_00217D10.inc"
};

u32 D_L01_00217D14[9] = {
#include "data_inc/D_L01_00217D14.inc"
};

char section_config_key_29[8] = {
#include "data_inc/D_L01_00217D38.inc"
};

u32 D_L01_00217D40[1] = {
#include "data_inc/D_L01_00217D40.inc"
};

/* Used as the up axis for camera and object orientation. */
Vec4 shared_world_up[1] = {
#include "data_inc/D_L01_00217E88.inc"
};

/* File mode passed with the archive path. */
char wad_open_mode[3] = {
#include "data_inc/D_L01_00217F48.inc"
};

u8 D_L01_00217F4B[5] = {0}; /* D_L01_00217F4B */

/* Checked after reading the archive header. */
char wad_header_magic[5] = {
#include "data_inc/D_L01_00217F50.inc"
};

/* Compared with the first bytes of the input blob. */
char asset_handle_header_tag[5] = {
#include "data_inc/D_L01_00218028.inc"
};

u8 D_L01_0021802D[3] = {0}; /* D_L01_0021802D */

/* Allocation site for a file buffer and related records. */
char wad_record_alloc_source[22] = {
#include "data_inc/D_L01_00218030.inc"
};

u16 D_L01_00218046[1] = {0}; /* D_L01_00218046 */

/* Checked against the start of the file header. */
char asset_link_header_tag[5] = {
#include "data_inc/D_L01_00218048.inc"
};

/* Compared with the first bytes of a package. */
char package_header_tag[5] = {
#include "data_inc/D_L01_0021A090.inc"
};

u8 D_L01_0021A095[3] = {0}; /* D_L01_0021A095 */

/* Mode passed when opening a package by key. */
char package_read_mode[2] = {
#include "data_inc/D_L01_0021A098.inc"
};

u16 D_L01_0021A09A[59] = {
#include "data_inc/D_L01_0021A09A.inc"
};

/* Jump table of a switch in GetLevelNameEntry. */
u32 switch_get_level_name_entry_2[10] = {
#include "data_inc/D_L01_0021A130.inc"
};

/* Selects level budgets and branches during setup. */
s32 level_setting[1] = {
#include "data_inc/D_L01_0021A7F0.inc"
};

u32 D_L01_0021A7F4[1] = {0}; /* D_L01_0021A7F4 */

/* Passed to the level configuration loader. */
char level_config_name[] = {
#include "data_inc/D_L01_0021A7F8.inc"
};

/* Jump table of a switch in AgentOfDoom_RunState. */
u32 switch_agent_of_doom_run_state[11] = {
#include "data_inc/D_L01_0021B380.inc"
};

u32 D_L01_0021B3AC[1] = {0}; /* D_L01_0021B3AC */

/* Position selected when the agent test fails. */
Vec2 agent_default_position[1] = {
#include "data_inc/D_L01_0021B428.inc"
};

/* Position selected when the agent test succeeds. */
Vec2 agent_alternate_position[1] = {
#include "data_inc/D_L01_0021B430.inc"
};

/* Passed with the item and its state during part updates. */
DebrisMotion agent_part_update_settings[1] = {
#include "data_inc/D_L01_0021B7A8.inc"
};

/* Passed alongside the velocity of a launched part. */
DebrisLaunch agent_part_launch_settings[1] = {
#include "data_inc/D_L01_0021B7C0.inc"
};

/* Parameters used to advance the crab. */
f32 crab_advance_settings[12] = {
#include "data_inc/D_L01_0021E9C8.inc"
};

/* Passed with the current state and a scalar during part updates. */
DebrisMotion break_piece_update_settings[1] = {
#include "data_inc/D_L01_0021EDD0.inc"
};

/* Passed with the direction when launching each broken piece. */
DebrisLaunch break_piece_launch_settings[1] = {
#include "data_inc/D_L01_0021EDE8.inc"
};

/* Resource names follow the settings. */
u32 registration_middle_defaults[] = {
#include "data_inc/D_L01_0021F9F8.inc"
};

/* Passed alongside the launch direction. */
DebrisLaunch head_shrapnel_launch_settings[1] = {
#include "data_inc/D_L01_00222110.inc"
};

/* Initial direction copied into the local vector. */
Vec3 bounce_direction_seed[1] = {
#include "data_inc/D_L01_00225328.inc"
};

/* Spring parameters for the rise speed at the start of the block. */
u32 sharkagator_fin_rise_settings[] = {
#include "data_inc/D_L01_002268A0.inc"
};

/* Scales the mixed buffer value by the number of neighbours. */
u32 neighbour_mix_factors[12] = {
#include "data_inc/D_L01_002269D0.inc"
};

/* Jump table of a switch in EnterObjectState. */
u32 switch_enter_object_state[21] = {
#include "data_inc/D_L01_00228860.inc"
};

/* Settings for turning toward the movement direction. */
f32 robot_torso_direction_settings[9] = {
#include "data_inc/D_L01_00228E14.inc"
};

/* Speed, spread, gravity and lift for the melee arc. */
ArcSettings melee_arc_settings[1] = {
#include "data_inc/D_L01_0022A160.inc"
};

/* The sampler chooses a signed word from this list. */
s32 random_pair_long_table[12] = {
#include "data_inc/D_L01_0022A8A0.inc"
};

/* First three integers supply choices for a random pair. */
u32 random_pair_short_table[] = {
#include "data_inc/D_L01_0022A8D0.inc"
};

u8 D_L01_0022B30B[5] = {0}; /* D_L01_0022B30B */

u32 D_L01_0022B310[47] = {
#include "data_inc/D_L01_0022B310.inc"
};

DataAddress vector_new_frame_address[1] = {
#include "data_inc/D_L01_0022B738.inc"
};

/* Launch parameters passed with the piece and direction. */
u32 object_piece_launch_settings[6] = {
#include "data_inc/D_L02_00235790.inc"
};

/* Initial vector supplies the scaled ladder extents. */
u32 ladder_sprout_extents[34] = {
#include "data_inc/D_L02_00239AA0.inc"
};

/* Indexed presets supply floats and colour bytes to the state. */
u32 actor_state_presets[] = {
#include "data_inc/D_L03_00221510.inc"
};

char kalidon_pump_resource_strings[123] = {
#include "data_inc/D_L03_0023DFED.inc"
};

char kalidon_steam_resource_strings[127] = {
#include "data_inc/D_L03_0023E899.inc"
};

char kalidon_resource_string_pool[624] = {
#include "data_inc/D_L03_00245EC0.inc"
};

/* Three groups of five entries per row with the final word read separately. */
ArenaGroupRow arena_group_entries[3] = {
#include "data_inc/D_L04_00220600.inc"
};

/* Supplied with the group and its count. */
f32 flinger_vehicle_group_settings[2] = {
#include "data_inc/D_L04_00237960.inc"
};

/* Texture scale for the first scrolling layer. */
Vec2 microbot_goal_first_scale[1] = {
#include "data_inc/D_L04_0023D7B8.inc"
};

/* The scrolling layer copies both components of its scale. */
Vec2 microbot_goal_second_scale[1] = {
#include "data_inc/D_L04_0023D7C0.inc"
};

/* Texture scale for the third scrolling layer. */
Vec2 microbot_goal_third_scale[1] = {
#include "data_inc/D_L04_0023D7C8.inc"
};

/* Jump table of a switch in RequestBossState. */
u32 switch_request_boss_state[29] = {
#include "data_inc/D_L04_00241580.inc"
};

u32 D_L04_002415F4[3] = {0}; /* D_L04_002415F4 */

/* Attachment test uses this table with the timer. */
u32 clank_saw_attachment_settings[4] = {
#include "data_inc/D_L04_00244A90.inc"
};

/* Local offset for the first turret muzzle. */
VectorSlot sentry_first_muzzle_offset[1] = {
#include "data_inc/D_L06_002141A0.inc"
};

/* Local offset for the second turret muzzle. */
VectorSlot sentry_second_muzzle_offset[1] = {
#include "data_inc/D_L06_002141B0.inc"
};

/* The update decrements the first word while it is nonzero. */
u32 g_pLevelWadData[3] = {
#include "data_inc/D_L16_001B84EC.inc"
};

u32 D_L16_001C10E8[2] = {0}; /* D_L16_001C10E8 */

/* Jump table of a switch in StartLevelModules. */
u32 switch_start_level_modules[24] = {
#include "data_inc/D_L16_001C10F0.inc"
};

/* Jump table of a switch in RunPendingSceneRequest. */
u32 switch_run_pending_scene_request[10] = {
#include "data_inc/D_L16_001C1290.inc"
};

u32 D_L16_001C12B8[2] = {0}; /* D_L16_001C12B8 */

/* Weights the three object axes to position the linked character. */
Vec3 mounted_character_offset[1] = {
#include "data_inc/D_L17_001C82D8.inc"
};
