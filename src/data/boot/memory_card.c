u32 D_01EDC200[2] = {
#include "data_inc/D_01EDC200.inc"
};

/* Assigned as the single player title in the card command. */
char memcard_single_title[256] = {
#include "data_inc/D_01EDC208.inc"
};

char memcard_single_save[256] = {
#include "data_inc/D_01EDC308.inc"
};

/* Single player description supplied to the card command. */
char memcard_single_description[256] = {
#include "data_inc/D_01EDC408.inc"
};

/* Converted to Japanese character encoding for the icon title. */
char memcard_icon_title[29] = {
#include "data_inc/D_01EDC508.inc"
};

u8 D_01EDC525[11] = {0}; /* D_01EDC525 */

char memcard_multi_save[256] = {
#include "data_inc/D_01EDC530.inc"
};

/* Multiplayer description supplied to the card command. */
char memcard_multi_description[256] = {
#include "data_inc/D_01EDC630.inc"
};

/* Assembled from the directory and filename before card operations. */
char memcard_path_buffer[37] = {
#include "data_inc/D_01EDC730.inc"
};

u8 D_01EDC755[27] = {0}; /* D_01EDC755 */

/* Used for directory creation and as the save filename. */
char memcard_directory[18] = {
#include "data_inc/D_01EDC770.inc"
};

u16 D_01EDC782[3] = {0}; /* D_01EDC782 */

/* Appended to the directory path for listing entries. */
char memcard_search_pattern[2] = {
#include "data_inc/D_01EDC788.inc"
};

u16 D_01EDC78A[3] = {0}; /* D_01EDC78A */

/* Appended for the last file selection step. */
char memcard_last_filename[9] = {
#include "data_inc/D_01EDC790.inc"
};

u8 D_01EDC799[7] = {0}; /* D_01EDC799 */

/* Shared by the normal copy and removal icons. */
char memcard_icon_filename[9] = {
#include "data_inc/D_01EDC7A0.inc"
};

u8 D_01EDC7A9[3] = {0}; /* D_01EDC7A9 */

/* Filename pointer copied into the path for a card operation. */
TextAddress memcard_selected_filename[1] = {
#include "data_inc/D_01EDC7AC.inc"
};

/* Compared with the directory result and incremented for the search limit. */
s32 memcard_expected_entries[1] = {
#include "data_inc/D_01EDC7B0.inc"
};

/* Marks whether the card operation flow has begun. */
u8 memcard_operation_started[1] = {0}; /* D_01EDC7B4 */

u8 D_01EDC7B5[3] = {0}; /* D_01EDC7B5 */

/* Points to the active command and its stack of states. */
DataAddress memcard_client_command[1] = {0}; /* D_01EDC7B8 */

/* First word cleared on card initialization. */
MemcardInitBlock memcard_init_reset_block[1] = {
#include "data_inc/D_01EDC7BC.inc"
};

/* Read and written by the game identifier accessors. */
s32 mcpi_game_id[1] = {0}; /* D_01EDC7D0 */

/* Mailbox created for the local endpoint. */
s32 mcpi_my_msg_box_id[1] = {0}; /* D_01EDC7D4 */

/* Mailbox created for the other endpoint. */
s32 mcpi_their_msg_box_id[1] = {0}; /* D_01EDC7D8 */

/* Updated from the incoming message payload. */
s32 mcpi_load_progress[1] = {0}; /* D_01EDC7DC */

/* Reused when sending load progress. */
McpMessagePacket mcpi_progress_packet[1] = {0}; /* D_01EDC7E0 */

u32 D_01EDC7F4[1] = {0}; /* D_01EDC7F4 */

/* Filled and sent when announcing a new level. */
McpMessagePacket mcpi_new_level_packet[1] = {
#include "data_inc/D_01EDC7F8.inc"
};

/* Widescreen setting shared by the level and memory card code. */
u8 MCP_WideScreenMaster[1] = {0}; /* D_01EDDA98 */

/* Multiplayer sets this flag to skip movies on return. */
u8 MCP_BypassBootMoviesOnComingBack[1] = {0}; /* D_01EDDA99 */

/* First byte records whether to skip the card check on return. */
u8 MCP_BypassMemcardCheckOnComingBack[10] = {
#include "data_inc/D_01EDDA9A.inc"
};

/* Controls the vignette drawn during transition frames. */
u8 g_TransVignette[1] = {
#include "data_inc/D_01EDDAA4.inc"
};

u8 D_01EDDAA5[3] = {0}; /* D_01EDDAA5 */

/* Color passed to the system at frame end. */
u32 g_MCP_FrameSwapColor[1] = {
#include "data_inc/D_01EDDAA8.inc"
};

/* Guards graphics setup and frame rendering. */
u8 mcp_graphics_ready[1] = {0}; /* D_01EDDAAC */

u8 D_01EDDAAD[3] = {0}; /* D_01EDDAAD */

/* Current state returned by the state query. */
s32 g_mcpState[1] = {0}; /* D_01EDDAB0 */

/* Selects the current phase of the level transition. */
s32 g_substate[1] = {0}; /* D_01EDDAB8 */

u32 D_01EDDABC[3] = {0}; /* D_01EDDABC */

/* Enables texture and particle initialization on the first transition. */
s32 mcp_first_transition[1] = {
#include "data_inc/D_01EDDAC8.inc"
};

/* Selects the transition effect and camera update. */
s32 g_transMode[1] = {
#include "data_inc/D_01EDDACC.inc"
};

/* Incremented during rendering and passed to positional sound playback. */
u32 g_mcpFrameCount[1] = {0}; /* D_01EDDAD0 */

/* First word counts frames since the transition fade began. */
u32 mcp_transition_fade_frames[2] = {
#include "data_inc/D_01EDDADC.inc"
};

/* First word prevents reloading the multiplayer player resources. */
s32 mcp_multiplayer_wad_loaded[5] = {
#include "data_inc/D_01EDDAF0.inc"
};

/* Maximum character drop added to the text window bottom. */
s32 mcp_max_char_drop[1] = {0}; /* D_01EDDB04 */

/* Prevents repeated font texture registration. */
u8 mcp_font_textures_registered[1] = {0}; /* D_01EDE320 */

/* Elapsed animation time used to interpolate between keys. */
f32 mcptrans_elapsed[1] = {0}; /* D_01EDE344 */

/* Destination level used for planet text. */
s32 mcptrans_level[1] = {
#include "data_inc/D_01EDE348.inc"
};

/* Previous level used to choose the transition state. */
s32 mcptrans_prev_level[1] = {
#include "data_inc/D_01EDE34C.inc"
};

/* Each set bit enables drawing the corresponding static mesh. */
u32 mcptrans_mesh_mask[1] = {
#include "data_inc/D_01EDE350.inc"
};

/* Bounds the static mesh draw loop. */
u8 mcptrans_mesh_count[1] = {0}; /* D_01EDE354 */

u8 D_01EDE355[3] = {0}; /* D_01EDE355 */

/* Positional sound updated during rendering and released at shutdown. */
DataAddress mcptrans_shutdown_sound[1] = {0}; /* D_01EDE358 */

/* Selects the landing sequence and enables planet text. */
u8 mcptrans_active_landing[1] = {0}; /* D_01EDE35C */

/* Requested landing flag copied into the active transition. */
u8 mcptrans_landing[1] = {0}; /* D_01EDE35D */

u16 D_01EDE35E[1] = {0}; /* D_01EDE35E */

/* Flight sequences selected by a randomized index. */
DataAddress g_fly_transitions[4] = {
#include "data_inc/D_01EE3BE0.inc"
};

/* Bounds the random choice of flight sequence. */
u32 g_num_fly_trans[1] = {
#include "data_inc/D_01EE3BF0.inc"
};

u32 D_01EE3BF4[3] = {0}; /* D_01EE3BF4 */

/* Landing sequences selected by a randomized index. */
DataAddress g_land_transitions[3] = {
#include "data_inc/D_01EE7E60.inc"
};

/* Bounds the landing sequence index. */
u32 g_num_land_trans[1] = {
#include "data_inc/D_01EE7E6C.inc"
};

/* Flight sequences for Clank. */
DataAddress g_clank_transitions[3] = {
#include "data_inc/D_01EEC0D0.inc"
};

/* Bounds the choice of flight sequence for Clank. */
u32 g_num_clank_trans[1] = {
#include "data_inc/D_01EEC0DC.inc"
};

/* Landing sequences for Clank. */
DataAddress g_clank_land_transitions[3] = {
#include "data_inc/D_01EF0340.inc"
};

/* Bounds the choice of landing sequence for Clank. */
u32 g_num_clank_land_trans[1] = {
#include "data_inc/D_01EF034C.inc"
};

/* Initial camera position before applying a transition. */
VectorSlot mcptrans_default_camera[1] = {
#include "data_inc/D_01EF0350.inc"
};

/* Initial position used before path animation. */
Vec3 mcptrans_default_position[1] = {
#include "data_inc/D_01EF0360.inc"
};

/* Scales elapsed time using the chosen transition speed. */
f32 mcptrans_time_scale[1] = {
#include "data_inc/D_01EF036C.inc"
};

/* Wrapped distance subtracted from repeated mesh positions. */
f32 mcptrans_scroll_depth[1] = {
#include "data_inc/D_01EF0370.inc"
};

/* Previous sequence index used to avoid an immediate repeat. */
s32 mcptrans_last_index[1] = {
#include "data_inc/D_01EF0374.inc"
};

/* Starting key for the next animation event scan. */
u32 mcptrans_last_key[1] = {0}; /* D_01EF0378 */

/* Set when the active animation completes. */
u8 mcptrans_complete[1] = {0}; /* D_01EF037C */

/* Inactive transitions report completion immediately. */
u8 mcptrans_active[1] = {
#include "data_inc/D_01EF037D.inc"
};

/* Set by animation key flags and read by the fade query. */
u8 mcptrans_fade_requested[1] = {0}; /* D_01EF037E */

u8 D_01EF037F[1] = {0}; /* D_01EF037F */

/* Particle system registered for ship exhaust. */
s32 mcptrans_ship_exhaust_system[1] = {0}; /* D_01EF0380 */

/* Particle system registered for Clank exhaust. */
s32 mcptrans_clank_exhaust_system[1] = {0}; /* D_01EF0384 */

/* Particle system registered for skyboard exhaust. */
s32 mcptrans_skyboard_exhaust_system[1] = {0}; /* D_01EF0388 */

/* Selects the particle texture for all three exhaust systems. */
s32 mcptrans_exhaust_texture_index[1] = {
#include "data_inc/D_01EF0390.inc"
};

/* Bounds the ship exhaust joint loop. */
u32 mcptrans_ship_emitter_count[1] = {
#include "data_inc/D_01EF0394.inc"
};

/* Used for Clank exhaust and also bounds the skyboard matrix loop. */
u32 mcptrans_clank_emitter_count[1] = {
#include "data_inc/D_01EF0398.inc"
};

u32 D_01EF039C[1] = {0}; /* D_01EF039C */

/* Ship exhaust matrices updated from bone indices. */
McpExhaustEmitter mcptrans_ship_emitters[2] = {
#include "data_inc/D_01EF03A0.inc"
};

/* World matrices positioned at the exhaust offsets. */
McpExhaustEmitter mcptrans_clank_emitters[2] = {
#include "data_inc/D_01EF0430.inc"
};

/* Local exhaust positions transformed by the world matrix. */
Vec3 mcptrans_clank_offsets[2] = {
#include "data_inc/D_01EF04C0.inc"
};

/* Passed to the skyboard exhaust emitter. */
u32 mcptrans_skyboard_emitter_count[1] = {
#include "data_inc/D_01EF04D8.inc"
};

u32 D_01EF04DC[1] = {0}; /* D_01EF04DC */

/* Skyboard exhaust matrices updated from bone indices. */
McpExhaustEmitter mcptrans_skyboard_emitters[2] = {
#include "data_inc/D_01EF04E0.inc"
};

/* Controls how many star streaks to emit per frame. */
f32 mcptrans_streak_rate[1] = {
#include "data_inc/D_01EF0570.inc"
};

u32 D_01EF0574[1] = {0}; /* D_01EF0574 */

/* Center of the star streak emission box. */
VectorSlot mcptrans_streak_center[1] = {0}; /* D_01EF0578 */

/* Subtracted from and added to the center for the box bounds. */
VectorSlot mcptrans_streak_extent[1] = {
#include "data_inc/D_01EF0588.inc"
};

/* Assigned to the box emitter before emission. */
u32 mcptrans_streak_parameters[11] = {
#include "data_inc/D_01EF0598.inc"
};

/* Handle returned by star streak registration. */
s32 mcptrans_streak_system[1] = {0}; /* D_01EF05C4 */

/* Copied into the final row of the camera matrix. */
McpCameraPosition mcptrans_camera_translation[1] = {
#include "data_inc/D_01EF05D0.inc"
};

/* Accumulated time driving sinusoidal yaw. */
f32 mcptrans_yaw_phase[1] = {0}; /* D_01EF05E8 */

/* Scaled time driving sinusoidal pitch. */
f32 mcptrans_pitch_phase[1] = {0}; /* D_01EF05EC */

/* Motion vector supplied to the streak drag setter. */
Vec3 mcptrans_streak_drag[1] = {
#include "data_inc/D_01EF05F0.inc"
};

/* Uniform scale applied to repeated meshes. */
f32 mcptrans_mesh_scale[1] = {
#include "data_inc/D_01EF05FC.inc"
};

/* Base position before applying the scrolling depth. */
Vec4 mcptrans_mesh_position[1] = {
#include "data_inc/D_01EF0600.inc"
};

/* Rotation combined with the repeated mesh transform. */
Vec3 mcptrans_mesh_rotation[1] = {
#include "data_inc/D_01EF0610.inc"
};

/* First float carries fractional particle emission between frames. */
f32 mcptrans_streak_remainder[13] = {
#include "data_inc/D_01EF061C.inc"
};

/* First byte guards fade initialization. */
u8 mcptrans_fade_ready[20] = {
#include "data_inc/D_01EF0650.inc"
};

/* Accumulates elapsed time in the shrink camera callback. */
f32 mcptrans_shrink_camera_time[1] = {0}; /* D_01EF0664 */

/* Subtracted from both spiral angles before wrapping. */
f32 mcptrans_spiral_angle_step[1] = {
#include "data_inc/D_01EF0668.inc"
};

/* Starting size shared by both shrinking spirals. */
f32 mcptrans_spiral_size[1] = {
#include "data_inc/D_01EF066C.inc"
};

/* Color passed when starting the first spiral. */
u32 mcptrans_first_spiral_color[1] = {
#include "data_inc/D_01EF0670.inc"
};

/* Color passed when starting the second spiral. */
u32 mcptrans_second_spiral_color[1] = {
#include "data_inc/D_01EF0674.inc"
};

/* Shared starting point whose height changes during shrink. */
VectorSlot mcptrans_spiral_start[1] = {
#include "data_inc/D_01EF0678.inc"
};

/* Both spiral groups use the leading vector as their center. */
SpiralAnchor mcptrans_shrink_spiral_center[1] = {
#include "data_inc/D_01EF0688.inc"
};

/* The ramp lowers the first anchor from this leading height. */
SpiralHeight mcptrans_shrink_start_base_y[1] = {
#include "data_inc/D_01EF069C.inc"
};

/* The ramp lowers the second anchor from this leading height. */
FloatSettingBlock mcptrans_shrink_center_base_y[1] = {
#include "data_inc/D_01EF06AC.inc"
};

/* Animation copies the same radius to all axes of the leading vector. */
VectorSlot mcptrans_shrink_spiral_radii[1] = {
#include "data_inc/D_01EF06B8.inc"
};

/* The leading float sets the spiral radius before ramp subtraction. */
FloatSettingBlock mcptrans_shrink_base_radius[1] = {
#include "data_inc/D_01EF06C8.inc"
};

/* The transition creates and stops this positional sound. */
DataAddress mcptrans_shrink_sound[1] = {0}; /* D_01EF06D4 */

/* Rendering translates the model by this vector. */
Vec3 mcptrans_shrink_translation[1] = {
#include "data_inc/D_01EF06D8.inc"
};

/* Animation adds the sine term to this value before subtracting the ramp. */
f32 mcptrans_shrink_oscillation_base[1] = {
#include "data_inc/D_01EF06E4.inc"
};

/* Multiplies elapsed time to give the sine argument. */
f32 mcptrans_shrink_angular_frequency[1] = {
#include "data_inc/D_01EF06E8.inc"
};

/* Scales the sine term on all axes. */
f32 mcptrans_shrink_amplitude[1] = {
#include "data_inc/D_01EF06EC.inc"
};

/* The ramp stops when the result falls below this threshold. */
f32 mcptrans_shrink_stop_threshold[1] = {
#include "data_inc/D_01EF06F0.inc"
};

/* Prevents further ramp updates after the threshold crossing. */
u8 mcptrans_shrink_ramp_stopped[1] = {0}; /* D_01EF06F4 */

u8 D_01EF06F5[3] = {0}; /* D_01EF06F5 */

/* Multiplies elapsed time to give the ramp. */
f32 mcptrans_shrink_ramp_rate[1] = {
#include "data_inc/D_01EF06F8.inc"
};

/* Scales the ramp subtracted from each spiral radius. */
f32 mcptrans_shrink_radius_rate[1] = {
#include "data_inc/D_01EF06FC.inc"
};

/* Scales the ramp subtracted from both trail widths. */
f32 mcptrans_shrink_width_rate[1] = {
#include "data_inc/D_01EF0700.inc"
};

/* Scales the drop in both anchor heights. */
f32 mcptrans_shrink_anchor_rate[1] = {
#include "data_inc/D_01EF0704.inc"
};

/* Prevents restarting the spirals and sound on later frames. */
u8 mcptrans_shrink_active[1] = {0}; /* D_01EF0708 */

u8 D_01EF0709[3] = {0}; /* D_01EF0709 */

/* Animation adds frame time and shutdown clears the timer. */
f32 mcptrans_shrink_elapsed[1] = {0}; /* D_01EF070C */

/* Animation subtracts the leading float from the oscillating value. */
FloatSettingBlock mcptrans_shrink_ramp[1] = {
#include "data_inc/D_01EF0710.inc"
};

/* Camera updates add the frame interval. */
f32 mcptrans_fall_camera_time[1] = {0}; /* D_01EF071C */

/* Initialization copies this vector to the model translation. */
Vec3 mcptrans_fall_initial_translation[1] = {
#include "data_inc/D_01EF0720.inc"
};

u32 D_01EF072C[1] = {0}; /* D_01EF072C */

/* Rendering applies this scale to the model. */
Vec3 mcptrans_fall_scale[1] = {
#include "data_inc/D_01EF0730.inc"
};

/* Animation advances the destination along the depth axis at this rate. */
f32 mcptrans_fall_z_speed[1] = {
#include "data_inc/D_01EF073C.inc"
};

/* Animation multiplies this rate by frame time to advance the angle. */
f32 mcptrans_fall_rotation_rate[1] = {
#include "data_inc/D_01EF0740.inc"
};

/* Rendering rotates about the depth axis by this angle. */
f32 mcptrans_fall_angle[1] = {0}; /* D_01EF0744 */

/* Prevents restarting the sound on later frames. */
u8 mcptrans_fall_active[1] = {0}; /* D_01EF0748 */

u8 D_01EF0749[3] = {0}; /* D_01EF0749 */

/* The transition creates and stops this positional sound. */
DataAddress mcptrans_fall_sound[1] = {0}; /* D_01EF074C */

/* Added to the particle count on each emitter update. */
f32 mcptrans_fall_speck_rate[1] = {
#include "data_inc/D_01EF0750.inc"
};

u32 D_01EF0754[1] = {0}; /* D_01EF0754 */

/* The first three components center the emission box. */
Vec4 mcptrans_fall_speck_center[1] = {
#include "data_inc/D_01EF0758.inc"
};

/* The emitter adds and subtracts the first three components to form box bounds. */
Vec4 mcptrans_fall_speck_half_extent[1] = {
#include "data_inc/D_01EF0768.inc"
};

/* The emitter reads particle ranges and the drawing routine uses fade speed and opacity. */
StreckParameters mcptrans_fall_speck_parameters[1] = {
#include "data_inc/D_01EF0778.inc"
};

/* Particle system handle returned at registration and passed to the emitter. */
s32 mcptrans_fall_speck_system[1] = {0}; /* D_01EF07A4 */

/* Animation passes this motion to the streak particle system. */
Vec3 mcptrans_fall_drag[1] = {
#include "data_inc/D_01EF07A8.inc"
};

/* Rendering sets the screen clear color from this word. */
u32 mcptrans_fall_clear_color[1] = {
#include "data_inc/D_01EF07B4.inc"
};

/* The leading float carries fractional particles to the next update. */
FloatSettingBlock mcptrans_fall_speck_remainder[1] = {
#include "data_inc/D_01EF07B8.inc"
};

/* Camera updates add the frame interval. */
f32 mcptrans_dream_camera_time[1] = {0}; /* D_01EF07C4 */

/* The transition creates and stops this positional sound. */
DataAddress mcptrans_dream_sound[1] = {0}; /* D_01EF07C8 */

u32 D_01EF07CC[1] = {0}; /* D_01EF07CC */

/* Rendering translates the model by this vector. */
Vec3 mcptrans_dream_translation[1] = {
#include "data_inc/D_01EF07D0.inc"
};

/* Animation multiplies this rate by frame time to advance the angle. */
f32 mcptrans_dream_rotation_rate[1] = {
#include "data_inc/D_01EF07DC.inc"
};

/* Rendering negates this angle for rotation about the vertical axis. */
f32 mcptrans_dream_angle[1] = {0}; /* D_01EF07E0 */

/* Animation adds the sine term to this value before subtracting the ramp. */
f32 mcptrans_dream_oscillation_base[1] = {
#include "data_inc/D_01EF07E4.inc"
};

/* Multiplies elapsed time to give the sine argument. */
f32 mcptrans_dream_angular_frequency[1] = {
#include "data_inc/D_01EF07E8.inc"
};

/* Scales the sine term on all axes. */
f32 mcptrans_dream_amplitude[1] = {
#include "data_inc/D_01EF07EC.inc"
};

/* Allows animation to update the ramp from elapsed time. */
u8 mcptrans_dream_ramp_enabled[1] = {0}; /* D_01EF07F0 */

u8 D_01EF07F1[3] = {0}; /* D_01EF07F1 */

/* Multiplies elapsed time to give the ramp. */
f32 mcptrans_dream_ramp_rate[1] = {
#include "data_inc/D_01EF07F4.inc"
};

/* Prevents restarting the sound on later frames. */
u8 mcptrans_dream_active[1] = {0}; /* D_01EF07F8 */

u8 D_01EF07F9[3] = {0}; /* D_01EF07F9 */

/* Added to the particle count on each emitter update. */
f32 mcptrans_dream_speck_rate[1] = {
#include "data_inc/D_01EF07FC.inc"
};

/* The first three components center the emission box. */
Vec4 mcptrans_dream_speck_center[1] = {
#include "data_inc/D_01EF0800.inc"
};

/* The emitter adds and subtracts the first three components to form box bounds. */
Vec4 mcptrans_dream_speck_half_extent[1] = {
#include "data_inc/D_01EF0810.inc"
};

/* The emitter reads particle ranges and the drawing routine uses fade speed and opacity. */
StreckParameters mcptrans_dream_speck_parameters[1] = {
#include "data_inc/D_01EF0820.inc"
};

/* Particle system handle returned at registration and passed to the emitter. */
s32 mcptrans_dream_speck_system[1] = {0}; /* D_01EF084C */

/* Animation adds frame time before computing the sine term. */
f32 mcptrans_dream_elapsed[1] = {0}; /* D_01EF0850 */

/* Animation subtracts this offset from the oscillating value. */
f32 mcptrans_dream_ramp[1] = {0}; /* D_01EF0854 */

/* Animation passes this motion to the streak particle system. */
Vec3 mcptrans_dream_drag[1] = {
#include "data_inc/D_01EF0858.inc"
};

/* The leading float carries fractional particles to the next update. */
FloatSettingBlock mcptrans_dream_speck_remainder[1] = {
#include "data_inc/D_01EF0864.inc"
};

/* The active microcode index avoids redundant program uploads. */
s32 cur_MC[1] = {
#include "data_inc/D_01EF5710.inc"
};

/* Operation code returned and cleared on memory card synchronization. */
s32 mc_pending_command[1] = {0}; /* D_01EFE2C8 */

/* Semaphore polled before issuing a memory card operation. */
s32 mc_command_sema[1] = {
#include "data_inc/D_01EFE2CC.inc"
};

/* Semaphore signalled on completion and waited on by memory card sync. */
s32 mc_sync_sema[1] = {
#include "data_inc/D_01EFE2D0.inc"
};

/* Thread identifier used when shutting down the memory card library. */
s32 mc_worker_thread[1] = {
#include "data_inc/D_01EFE2D4.inc"
};

/* File opened during memory card initialization. */
char memcard_init_path[19] = {
#include "data_inc/D_01F1BF08.inc"
};

u8 D_01F1BF1B[5] = {0}; /* D_01F1BF1B */

/* Access mode for the file opened during memory card initialization. */
char memcard_init_open_mode[3] = {
#include "data_inc/D_01F1BF20.inc"
};

u8 D_01F1BF23[13] = {0}; /* D_01F1BF23 */

/* One direction per memory card icon light. */
Vec4 memcard_icon_light_directions[3] = {
#include "data_inc/D_01F1BF30.inc"
};

/* One color per memory card icon light. */
Vec4 memcard_icon_light_colors[3] = {
#include "data_inc/D_01F1BF60.inc"
};

/* Word copied to the head of the system save data. */
u32 memcard_save_header[1] = {
#include "data_inc/D_01F1BF90.inc"
};

u32 D_01F1BF94[1] = {0}; /* D_01F1BF94 */

/* Directory passed to the free entry query. */
char mc_entry_space_path[2] = {
#include "data_inc/D_01F1BF98.inc"
};

u16 D_01F1BF9A[3] = {0}; /* D_01F1BF9A */

BootDispatchMemcardEnterState memcard_enter_state_switch_targets[1] = {
#include "data_inc/D_01F1BFA0.inc"
};

BootDispatchMemcardUpdate memcard_update_switch_targets[1] = {
#include "data_inc/D_01F1BFF0.inc"
};

BootDispatchMemcardProcessRequests memcard_process_requests_switch_targets[1] = {
#include "data_inc/D_01F1C050.inc"
};

/* Name supplied when creating the first message box. */
char mcpi_first_box_name[10] = {
#include "data_inc/D_01F1C218.inc"
};

u16 D_01F1C222[3] = {0}; /* D_01F1C222 */

/* Name supplied when creating the second message box. */
char mcpi_second_box_name[11] = {
#include "data_inc/D_01F1C228.inc"
};

/* Formats the other message box identifier for module startup. */
char mcp_their_box_format[8] = {
#include "data_inc/D_01F1DF08.inc"
};

/* Formats the local message box identifier for module startup. */
char mcp_my_box_format[8] = {
#include "data_inc/D_01F1DF10.inc"
};

/* Formats the current thread identifier for module startup. */
char mcp_thread_format[8] = {
#include "data_inc/D_01F1DF18.inc"
};

/* Formats the address of the globals for module startup. */
char mcp_globals_format[7] = {
#include "data_inc/D_01F1DF20.inc"
};

BootDispatchMcptransInitState mcptrans_init_state_switch_targets[1] = {
#include "data_inc/D_01F1E080.inc"
};

/* Position used to construct transition audio. */
Vec3 mcp_transition_sound_position[1] = {
#include "data_inc/D_01F1E0D8.inc"
};

u32 D_01F1E0E4[1] = {0}; /* D_01F1E0E4 */

/* Scale applied before translating the transition model. */
Vec3 mcp_transition_scale[1] = {
#include "data_inc/D_01F1E0E8.inc"
};

u32 D_01F1E0F4[1] = {0}; /* D_01F1E0F4 */

/* Supplies the horizontal components of the transition axes. */
Vec3 mcp_transition_axis_x[1] = {
#include "data_inc/D_01F1E0F8.inc"
};

u32 D_01F1E104[1] = {0}; /* D_01F1E104 */

/* Supplies the vertical components of the transition axes. */
Vec3 mcp_transition_axis_y[1] = {
#include "data_inc/D_01F1E108.inc"
};

u32 D_01F1E114[1] = {0}; /* D_01F1E114 */

/* Starts with the asset signatures used to find transition parts. */
TransitionSignatureBlock mcp_transition_parts[1] = {
#include "data_inc/D_01F1E118.inc"
};

/* First axis copied to the shrink transition matrix. */
Vec3 mcp_shrink_axis_first[1] = {
#include "data_inc/D_01F1E1A8.inc"
};

u32 D_01F1E1B4[1] = {0}; /* D_01F1E1B4 */

/* Starts with the second axis for the shrink transition matrix. */
TransitionAxisBlock mcp_shrink_axis_second[1] = {
#include "data_inc/D_01F1E1B8.inc"
};

/* First axis copied to the fall transition matrix. */
Vec3 mcp_fall_axis_first[1] = {
#include "data_inc/D_01F1E250.inc"
};

u32 D_01F1E25C[1] = {0}; /* D_01F1E25C */

/* Starts with the second axis for the fall transition matrix. */
TransitionAxisBlock mcp_fall_axis_second[1] = {
#include "data_inc/D_01F1E260.inc"
};

/* First axis copied to the dream transition matrix. */
Vec3 mcp_dream_axis_first[1] = {
#include "data_inc/D_01F1E2F8.inc"
};

u32 D_01F1E304[1] = {0}; /* D_01F1E304 */

/* Starts with the second axis for the dream transition matrix. */
DreamAxisBlock mcp_dream_axis_second[1] = {
#include "data_inc/D_01F1E308.inc"
};

/* Name of the first module loaded during system startup. */
char mcp_iop_module_first[8] = {
#include "data_inc/D_01F1EFA8.inc"
};

/* Name of the second module loaded during system startup. */
char mcp_iop_module_second[6] = {
#include "data_inc/D_01F1EFB0.inc"
};

u16 D_01F1EFB6[1] = {0}; /* D_01F1EFB6 */

/* Name of the third module loaded during system startup. */
char mcp_iop_module_third[7] = {
#include "data_inc/D_01F1EFB8.inc"
};

u8 D_01F1EFBF[1] = {0}; /* D_01F1EFBF */

/* Name of the fourth module loaded during system startup. */
char mcp_iop_module_fourth[7] = {
#include "data_inc/D_01F1EFC0.inc"
};

u8 D_01F1EFC7[1] = {0}; /* D_01F1EFC7 */

/* Name of the fifth module loaded during system startup. */
char mcp_iop_module_fifth[6] = {
#include "data_inc/D_01F1EFC8.inc"
};

u16 D_01F1EFCE[1] = {0}; /* D_01F1EFCE */

/* Name of the sixth module loaded during system startup. */
char mcp_iop_module_sixth[7] = {
#include "data_inc/D_01F1EFD0.inc"
};

u8 D_01F1EFD7[1] = {0}; /* D_01F1EFD7 */

/* Sound module path passed directly to the module loader. */
char mcp_sound_module[23] = {
#include "data_inc/D_01F1EFD8.inc"
};

DataAddress convert_card_result_switch_targets[6] = {
#include "data_inc/D_01F261A0.inc"
};

/* Separates module path components and identifies the top card directory. */
char card_path_separator[2] = {
#include "data_inc/D_01F261B8.inc"
};

char D_01F261BA[38] = {
#include "data_inc/D_01F261BA.inc"
};

/* Name checked before loading the serial interface manager. */
char card_serial_module[8] = {
#include "data_inc/D_01F261E0.inc"
};

/* Serial interface manager filename appended to the module directory. */
char card_serial_filename[12] = {
#include "data_inc/D_01F261E8.inc"
};

u32 D_01F261F4[1] = {0}; /* D_01F261F4 */

/* Module name used to find the card manager. */
char card_manager_module[6] = {
#include "data_inc/D_01F261F8.inc"
};

u16 D_01F261FE[1] = {0}; /* D_01F261FE */

/* Card manager filename appended to the module directory. */
char card_manager_filename[10] = {
#include "data_inc/D_01F26200.inc"
};

u16 D_01F2620A[3] = {0}; /* D_01F2620A */

/* Module name used to find the card server. */
char card_server_module[7] = {
#include "data_inc/D_01F26210.inc"
};

u8 D_01F26217[1] = {0}; /* D_01F26217 */

/* Card server filename appended to the module directory. */
char card_server_filename[11] = {
#include "data_inc/D_01F26218.inc"
};

u8 D_01F26223[5] = {0}; /* D_01F26223 */

/* Search wildcard appended to the top card directory. */
char card_top_wildcard[2] = {
#include "data_inc/D_01F26228.inc"
};

u16 D_01F2622A[3] = {0}; /* D_01F2622A */

/* Search suffix appended to a nested card directory. */
char card_subdir_wildcard[3] = {
#include "data_inc/D_01F26230.inc"
};

u8 D_01F26233[5] = {0}; /* D_01F26233 */

char D_01F26238[16] = {
#include "data_inc/D_01F26238.inc"
};

char D_01F26248[19] = {
#include "data_inc/D_01F26248.inc"
};

char D_01F2625B[29] = {
#include "data_inc/D_01F2625B.inc"
};

/* First device prefix accepted by the memory card path test. */
char card_first_prefix[6] = {
#include "data_inc/D_01F26278.inc"
};

u16 D_01F2627E[1] = {0}; /* D_01F2627E */

/* Second device prefix accepted by the memory card path test. */
char card_second_prefix[6] = {
#include "data_inc/D_01F26280.inc"
};

u16 D_01F26286[5] = {0}; /* D_01F26286 */

char D_01F26290[14] = {
#include "data_inc/D_01F26290.inc"
};

/* Name used when creating the memory card command semaphore. */
char mc_command_sema_name[16] = {
#include "data_inc/D_01F265A0.inc"
};

/* Name used when creating the memory card completion semaphore. */
char mc_sync_sema_name[17] = {
#include "data_inc/D_01F265B0.inc"
};

u8 D_01F265C1[7] = {0}; /* D_01F265C1 */

/* Printed when binding the memory card service fails. */
char mc_bind_error[19] = {
#include "data_inc/D_01F265C8.inc"
};

u8 D_01F265DB[5] = {0}; /* D_01F265DB */

/* Printed when waiting for the memory card service times out. */
char mc_bind_timeout[30] = {
#include "data_inc/D_01F265E0.inc"
};

u16 D_01F265FE[1] = {0}; /* D_01F265FE */

/* Reports failure of the first memory card version check. */
char mc_first_version_error[38] = {
#include "data_inc/D_01F26600.inc"
};

u16 D_01F26626[1] = {0}; /* D_01F26626 */

/* Reports failure of the second memory card version check. */
char mc_second_version_error[37] = {
#include "data_inc/D_01F26628.inc"
};

char D_01F2664D[35] = {
#include "data_inc/D_01F2664D.inc"
};

/* Name passed to the memory card thread creation routine. */
char mc_thread_name[23] = {
#include "data_inc/D_01F26670.inc"
};

u8 D_01F26687[1] = {0}; /* D_01F26687 */

char D_01F26688[35] = {
#include "data_inc/D_01F26688.inc"
};

u32 D_PAL_01EDC000[2] = {
#include "data_inc/D_PAL_01EDC000.inc"
};
