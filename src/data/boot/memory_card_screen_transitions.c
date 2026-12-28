/* Controls the vignette drawn during transition frames. */
u8 g_TransVignette[1] = {
#include "data_inc/D_01EDDAA4.inc"
};

/* Color passed to the system at frame end. */
u32 g_MCP_FrameSwapColor[1] = {
#include "data_inc/D_01EDDAA8.inc"
};

/* Selects the current phase of the level transition. */
s32 g_substate[1] = {0}; /* D_01EDDAB8 */

/* Enables texture and particle initialization on the first transition. */
s32 mcp_first_transition[1] = {
#include "data_inc/D_01EDDAC8.inc"
};

/* Selects the transition effect and camera update. */
s32 g_transMode[1] = {
#include "data_inc/D_01EDDACC.inc"
};

/* First word counts frames since the transition fade began. */
u32 mcp_transition_fade_frames[2] = {
#include "data_inc/D_01EDDADC.inc"
};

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

/* Positional sound updated during rendering and released at shutdown. */
MpSoundRef mcptrans_shutdown_sound[1] = {0}; /* D_01EDE358 */

/* Selects the landing sequence and enables planet text. */
u8 mcptrans_active_landing[1] = {0}; /* D_01EDE35C */

/* Requested landing flag copied into the active transition. */
u8 mcptrans_landing[1] = {0}; /* D_01EDE35D */

/* Flight sequences selected by a randomized index. */
McpTransitionRef g_fly_transitions[4] = {
#include "data_inc/D_01EE3BE0.inc"
};

/* Bounds the random choice of flight sequence. */
u32 g_num_fly_trans[1] = {
#include "data_inc/D_01EE3BF0.inc"
};

/* Landing sequences selected by a randomized index. */
McpTransitionRef g_land_transitions[3] = {
#include "data_inc/D_01EE7E60.inc"
};

/* Bounds the landing sequence index. */
u32 g_num_land_trans[1] = {
#include "data_inc/D_01EE7E6C.inc"
};

/* Flight sequences for Clank. */
McpTransitionRef g_clank_transitions[3] = {
#include "data_inc/D_01EEC0D0.inc"
};

/* Bounds the choice of flight sequence for Clank. */
u32 g_num_clank_trans[1] = {
#include "data_inc/D_01EEC0DC.inc"
};

/* Landing sequences for Clank. */
McpTransitionRef g_clank_land_transitions[3] = {
#include "data_inc/D_01EF0340.inc"
};

/* Bounds the choice of landing sequence for Clank. */
u32 g_num_clank_land_trans[1] = {
#include "data_inc/D_01EF034C.inc"
};

/* Initial camera position before applying a transition. */
DataVectorSlot mcptrans_default_camera[1] = {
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

/* Particle system registered for ship exhaust. */
s32 mcptrans_ship_exhaust_system[1] = {0}; /* D_01EF0380 */

/* Particle system registered for Clank exhaust. */
s32 mcptrans_clank_exhaust_system[1] = {0}; /* D_01EF0384 */

/* Particle system registered for skyboard exhaust. */
s32 mcptrans_skyboard_exhaust_system[1] = {0}; /* D_01EF0388 */

/* Delays exhaust emission while the countdown is positive. */
s32 m_bDrawParticlesCountdown[1] = {
#include "data_inc/D_01EF038C.inc"
};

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

/* Skyboard exhaust matrices updated from bone indices. */
McpExhaustEmitter mcptrans_skyboard_emitters[2] = {
#include "data_inc/D_01EF04E0.inc"
};

/* Controls how many star streaks to emit per frame. */
f32 mcptrans_streak_rate[1] = {
#include "data_inc/D_01EF0570.inc"
};

/* Center of the star streak emission box. */
DataVectorSlot mcptrans_streak_center[1] = {0}; /* D_01EF0578 */

/* Subtracted from and added to the center for the box bounds. */
DataVectorSlot mcptrans_streak_extent[1] = {
#include "data_inc/D_01EF0588.inc"
};

/* Assigned to the box emitter before emission. */
u32 mcptrans_streak_parameters[11] = {
#include "data_inc/D_01EF0598.inc"
};

/* Handle returned by star streak registration. */
s32 mcptrans_streak_system[1] = {0}; /* D_01EF05C4 */

/* Suppresses the alternate skyboard drawing path while in space. */
u8 g_bSkyboardInSpace[1] = {0}; /* D_01EF05C8 */

/* Opacity used to draw the planet name. */
f32 g_planetTextAlpha[1] = {0}; /* D_01EF05CC */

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

/* Rendering translates the model by this vector. */
Vec3 mcptrans_shrink_translation[1] = {
#include "data_inc/D_01EF06D8.inc"
};

/* Prevents further ramp updates after the threshold crossing. */
u8 mcptrans_shrink_ramp_stopped[1] = {0}; /* D_01EF06F4 */

/* Initialization copies this vector to the model translation. */
Vec3 mcptrans_fall_initial_translation[1] = {
#include "data_inc/D_01EF0720.inc"
};

/* Rendering applies this scale to the model. */
Vec3 mcptrans_fall_scale[1] = {
#include "data_inc/D_01EF0730.inc"
};

/* Rendering rotates about the depth axis by this angle. */
f32 mcptrans_fall_angle[1] = {0}; /* D_01EF0744 */

/* Particle system handle returned at registration and passed to the emitter. */
s32 mcptrans_fall_speck_system[1] = {0}; /* D_01EF07A4 */

/* Rendering sets the screen clear color from this word. */
u32 mcptrans_fall_clear_color[1] = {
#include "data_inc/D_01EF07B4.inc"
};

/* Rendering translates the model by this vector. */
Vec3 mcptrans_dream_translation[1] = {
#include "data_inc/D_01EF07D0.inc"
};

/* Rendering negates this angle for rotation about the vertical axis. */
f32 mcptrans_dream_angle[1] = {0}; /* D_01EF07E0 */

/* Allows animation to update the ramp from elapsed time. */
u8 mcptrans_dream_ramp_enabled[1] = {0}; /* D_01EF07F0 */

/* Particle system handle returned at registration and passed to the emitter. */
s32 mcptrans_dream_speck_system[1] = {0}; /* D_01EF084C */

/* Position used to construct transition audio. */
Vec3 mcp_transition_sound_position[1] = {
#include "data_inc/D_01F1E0D8.inc"
};

/* Scale applied before translating the transition model. */
Vec3 mcp_transition_scale[1] = {
#include "data_inc/D_01F1E0E8.inc"
};

/* Supplies the horizontal components of the transition axes. */
Vec3 mcp_transition_axis_x[1] = {
#include "data_inc/D_01F1E0F8.inc"
};

/* Supplies the vertical components of the transition axes. */
Vec3 mcp_transition_axis_y[1] = {
#include "data_inc/D_01F1E108.inc"
};

/* Starts with the asset signatures used to find transition parts. */
TransitionSignatureBlock mcp_transition_parts[1] = {
#include "data_inc/D_01F1E118.inc"
};

/* First axis copied to the shrink transition matrix. */
Vec3 mcp_shrink_axis_first[1] = {
#include "data_inc/D_01F1E1A8.inc"
};

/* Starts with the second axis for the shrink transition matrix. */
TransitionAxisBlock mcp_shrink_axis_second[1] = {
#include "data_inc/D_01F1E1B8.inc"
};

/* First axis copied to the fall transition matrix. */
Vec3 mcp_fall_axis_first[1] = {
#include "data_inc/D_01F1E250.inc"
};

/* Starts with the second axis for the fall transition matrix. */
TransitionAxisBlock mcp_fall_axis_second[1] = {
#include "data_inc/D_01F1E260.inc"
};

/* First axis copied to the dream transition matrix. */
Vec3 mcp_dream_axis_first[1] = {
#include "data_inc/D_01F1E2F8.inc"
};

/* Starts with the second axis for the dream transition matrix. */
DreamAxisBlock mcp_dream_axis_second[1] = {
#include "data_inc/D_01F1E308.inc"
};

/* Starts with the identity matrix used when resetting the camera. */
IdentityMatrixBlock g_identityMatrix[1] = {
#include "data_inc/D_01F1E660.inc"
};
