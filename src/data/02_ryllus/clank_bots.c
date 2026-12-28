/* Settings passed to the body rescaling routine. */
f32 flinger_body_scale_a[10] = {
#include "data_inc/D_L02_0021C400.inc"
};

/* Alternate settings passed to the body rescaling routine. */
f32 flinger_body_scale_b[9] = {
#include "data_inc/D_L02_0021C428.inc"
};

/* Activation inserts a shared index into this packed word. */
u32 bot_flinger_emission_word[1] = {
#include "data_inc/D_L02_0021C44C.inc"
};

/* Pointer to the first target in the asset. */
u32 bot_flinger_target_begin[1] = {0}; /* D_L02_0021C450 */

/* Pointer just past the last target in the asset. */
u32 bot_flinger_target_end[2] = {
#include "data_inc/D_L02_0021C454.inc"
};

/* Packed texture used to draw a body effect sprite. */
u32 clank_bot_sprite_texture[5] = {
#include "data_inc/D_L02_0021C520.inc"
};

/* Glow color selected when the bright flag is set. */
Vec4 clank_port_bright_color[1] = {
#include "data_inc/D_L02_0021C560.inc"
};

/* Glow color selected when the bright flag is clear. */
Vec4 clank_port_normal_color[1] = {
#include "data_inc/D_L02_0021C570.inc"
};

/* Default color for glow triangle corners. */
Vec4 clank_port_corner_color[1] = {
#include "data_inc/D_L02_0021C580.inc"
};

/* First corner color for the initial glow triangles. */
Vec4 clank_port_first_corner_color[1] = {
#include "data_inc/D_L02_0021C590.inc"
};

/* Jump table of a switch in UpdateBotFlinger. */
u32 switch_update_bot_flinger[7] = {
#include "data_inc/D_L02_00232E30.inc"
};

u32 D_L02_00232E4C[1] = {0}; /* D_L02_00232E4C */

/* Jump table of a switch in SetFlingerBodyState. */
u32 switch_set_flinger_body_state[7] = {
#include "data_inc/D_L02_00232E50.inc"
};

u32 D_L02_00232E6C[1] = {0}; /* D_L02_00232E6C */

u8 D_L02_00233037[1] = {0}; /* D_L02_00233037 */

/* Offset from the flinger position used to place the player. */
Vec3 bot_flinger_player_offset[1] = {
#include "data_inc/D_L02_00233038.inc"
};

u32 D_L02_00233044[1] = {0}; /* D_L02_00233044 */

/* Spring for movement components. */
MotionSpring bot_flinger_move_spring[1] = {
#include "data_inc/D_L02_00233048.inc"
};

u32 D_L02_00233054[1] = {0}; /* D_L02_00233054 */

/* Spring used for horizontal heading. */
MotionSpring bot_flinger_heading_spring[1] = {
#include "data_inc/D_L02_00233058.inc"
};

u32 D_L02_00233064[1] = {0}; /* D_L02_00233064 */

/* Offset from the center to the target search origin. */
VectorSlot bot_flinger_search_offset[1] = {
#include "data_inc/D_L02_00233068.inc"
};

/* Spring for the clamped vertical heading. */
MotionSpring bot_flinger_vertical_spring[1] = {
#include "data_inc/D_L02_00233078.inc"
};

u32 D_L02_00233084[1] = {0}; /* D_L02_00233084 */

/* Spring for restoring the scale vector. */
MotionSpring bot_flinger_scale_spring[1] = {
#include "data_inc/D_L02_00233088.inc"
};

u32 D_L02_00233094[1] = {0}; /* D_L02_00233094 */

/* Spring controlling lean while steering. */
MotionSpring bot_flinger_lean_spring[1] = {
#include "data_inc/D_L02_00233098.inc"
};

u32 D_L02_002330A4[1] = {0}; /* D_L02_002330A4 */

/* Address passed with the object on a flinger state change. */
s32 bot_flinger_spawn_parameters[6] = {
#include "data_inc/D_L02_002330A8.inc"
};

/* Beam settings used when changing the flinger state. */
u32 bot_flinger_beam_settings[38] = {
#include "data_inc/D_L02_002330C0.inc"
};

/* Jump table of a switch in UpdateClankBot. */
u32 switch_update_clank_bot[26] = {
#include "data_inc/D_L02_00234860.inc"
};

/* Table pointer stored in bot state on activation. */
u32 clank_bot_state_table[38] = {
#include "data_inc/D_L02_00234AB0.inc"
};

/* Shown near the height of the punch target. */
char clank_punch_target_help[17] = {
#include "data_inc/D_L02_0023A298.inc"
};

u8 D_L02_0023A2A9[7] = {0}; /* D_L02_0023A2A9 */

/* Shown in the usage zone while the punch target flag is clear. */
char clank_usage_zone_help[16] = {
#include "data_inc/D_L02_0023A2B0.inc"
};

/* Shown when the bot query returns three. */
char clank_bot_count_help[19] = {
#include "data_inc/D_L02_0023A2C0.inc"
};

u8 D_L02_0023A2D3[5] = {0}; /* D_L02_0023A2D3 */

/* Shown inside the attack zone. */
char clank_attack_zone_help[20] = {
#include "data_inc/D_L02_0023A2D8.inc"
};

u32 D_L02_0023A2EC[1] = {0}; /* D_L02_0023A2EC */

/* Shown after sustained stick input. */
char clank_stick_help[18] = {
#include "data_inc/D_L02_0023A2F0.inc"
};

u16 D_L02_0023A302[3] = {0}; /* D_L02_0023A302 */

/* Shown for a particular bot mode. */
char clank_bot_mode_help[16] = {
#include "data_inc/D_L02_0023A308.inc"
};

/* Shown after two misses without a successful throw. */
char clank_missed_throw_help[17] = {
#include "data_inc/D_L02_0023A318.inc"
};

u8 D_L02_0023A329[7] = {0}; /* D_L02_0023A329 */

/* Shown after four misses without a successful throw. */
char clank_repeated_miss_help[17] = {
#include "data_inc/D_L02_0023A330.inc"
};

u8 D_L02_0023A341[7] = {0}; /* D_L02_0023A341 */

/* Shown after three successful throws. */
char clank_successful_throw_help[18] = {
#include "data_inc/D_L02_0023A348.inc"
};

u16 D_L02_0023A35A[3] = {0}; /* D_L02_0023A35A */

/* Shown after two throws at the button. */
char clank_button_throw_help[21] = {
#include "data_inc/D_L02_0023A360.inc"
};

u8 D_L02_0023A375[3] = {0}; /* D_L02_0023A375 */

/* Shown after four throws at the button. */
char clank_button_repeat_help[19] = {
#include "data_inc/D_L02_0023A378.inc"
};

u8 D_L02_0023A38B[5] = {0}; /* D_L02_0023A38B */

/* Shown after the first bridge throw. */
char clank_bridge_throw_help[27] = {
#include "data_inc/D_L02_0023A390.inc"
};

u8 D_L02_0023A3AB[5] = {0}; /* D_L02_0023A3AB */

/* Shown after six bridge throws. */
char clank_bridge_repeat_help[21] = {
#include "data_inc/D_L02_0023A3B0.inc"
};

u8 D_L02_0023A3C5[3] = {0}; /* D_L02_0023A3C5 */

/* Shown after three column throws. */
char clank_column_throw_help[21] = {
#include "data_inc/D_L02_0023A3C8.inc"
};

u8 D_L02_0023A3DD[3] = {0}; /* D_L02_0023A3DD */

/* Shown in the wait zone before the bots have waited. */
char clank_wait_help[20] = {
#include "data_inc/D_L02_0023A3E0.inc"
};

u32 D_L02_0023A3F4[1] = {0}; /* D_L02_0023A3F4 */

/* Shown in the follow zone before the bots have followed. */
char clank_follow_help[18] = {
#include "data_inc/D_L02_0023A3F8.inc"
};

u16 D_L02_0023A40A[3] = {0}; /* D_L02_0023A40A */

/* Shown when the respawn check finds a lost bot. */
char clank_lost_bot_help[19] = {
#include "data_inc/D_L02_0023A410.inc"
};

u8 D_L02_0023A423[5] = {0}; /* D_L02_0023A423 */

/* Target identifiers compared during Clank help selection. */
u8 clank_help_targets[128] = {
#include "data_inc/D_L02_0023A718.inc"
};

u32 D_L02_0023D408[2] = {0}; /* D_L02_0023D408 */

/* Jump table of a switch in update. */
u32 switch_update_pygmy[21] = {
#include "data_inc/D_L02_0023D410.inc"
};

u32 D_L02_0023D464[3] = {0}; /* D_L02_0023D464 */

/* Jump table of a switch in SetPygmyState. */
u32 switch_set_pygmy_state[22] = {
#include "data_inc/D_L02_0023D470.inc"
};

u8 D_L02_0023D56F[1] = {0}; /* D_L02_0023D56F */

/* Settings used with the direction components. */
u32 pygmy_turn_settings[4] = {
#include "data_inc/D_L02_0023D570.inc"
};

/* Movement parameters shared with the attached proxy. */
u32 pygmy_path_settings[12] = {
#include "data_inc/D_L02_0023D5A0.inc"
};

/* The path helper uses the movement and turn parameters. */
PathMotion pygmy_drift_path[1] = {
#include "data_inc/D_L02_0023D5D0.inc"
};

u32 D_L02_0023D748[2] = {0}; /* D_L02_0023D748 */

/* Jump table of a switch in UpdatePygmyB. */
u32 switch_update_pygmy_b[19] = {
#include "data_inc/D_L02_0023D750.inc"
};

u32 D_L02_0023D79C[1] = {0}; /* D_L02_0023D79C */

/* Jump table of a switch in SetPygmyState. */
u32 switch_set_pygmy_state_2[20] = {
#include "data_inc/D_L02_0023D7A0.inc"
};

/* Drift parameters passed by the second pygmy variant. */
u32 pygmy_b_drift_settings[9] = {
#include "data_inc/D_L02_0023D944.inc"
};
