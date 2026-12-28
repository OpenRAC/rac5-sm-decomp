char D_L09_001D8F80[8] = {
#include "data_inc/D_L09_001D8F80.inc"
};

/* Camera routines read the active camera through this slot. */
DataAddress inside_clank_active_camera[1] = {
#include "data_inc/D_L09_001D9054.inc"
};

/* Setter stores its signed argument. */
s32 inside_clank_launch_integer_1[1] = {0}; /* D_L09_001DE14C */

/* Setter stores its signed argument. */
s32 inside_clank_launch_integer_0[1] = {0}; /* D_L09_001DE150 */

/* Setter and getter share this unsigned value. */
u32 inside_clank_mcpi_destination_box[1] = {0}; /* D_L09_001DE158 */

/* Packed texture handle used to draw the shocker. */
u32 clank_shocker_texture[1] = {
#include "data_inc/D_L09_001F252C.inc"
};

/* Setup selects the shocker texture by this index. */
s32 clank_shocker_texture_index[1] = {
#include "data_inc/D_L09_001F2530.inc"
};

/* Packed texture handle used for the beam. */
u32 clank_shocker_beam_texture[1] = {
#include "data_inc/D_L09_001F2534.inc"
};

/* Setup selects the beam texture by this index. */
s32 clank_shocker_beam_texture_index[1] = {
#include "data_inc/D_L09_001F2538.inc"
};

/* Packed texture handle passed with the glow position. */
u32 clank_shocker_glow_texture[1] = {
#include "data_inc/D_L09_001F253C.inc"
};

/* Setup selects the glow texture by this index. */
s32 clank_shocker_glow_texture_index[1] = {
#include "data_inc/D_L09_001F2540.inc"
};

/* First activation creates the shared trail handle. */
s32 rail_spark_shared_handle[1] = {0}; /* D_L09_001F254C */

/* Activation patches the packed texture word for the spark. */
u32 rail_spark_texture[1] = {
#include "data_inc/D_L09_001F2550.inc"
};

/* Televator update plays the leading sound pointer. */
u32 clank_televator_sound[10] = {
#include "data_inc/D_L09_001F255C.inc"
};

u32 D_L09_001F26F8[1] = {
#include "data_inc/D_L09_001F26F8.inc"
};

u32 D_L09_001F26FC[5] = {
#include "data_inc/D_L09_001F26FC.inc"
};

/* Appearance and disappearance durations set the state timer. */
AppearanceTiming clank_enemy_appearance[1] = {
#include "data_inc/D_L09_001F2710.inc"
};

/* Played during the enemy state change. */
DataAddress clank_enemy_appearance_sound[1] = {0}; /* D_L09_001F272C */

/* Leading packed texture word used to draw lights. */
u32 nano_bot_light_texture[3] = {
#include "data_inc/D_L09_001F2730.inc"
};

/* Leading handle used for the spawn effect. */
s32 clank_spawn_emitter[3] = {
#include "data_inc/D_L09_001F2A04.inc"
};

u32 D_L09_00209588[2] = {0}; /* D_L09_00209588 */

/* Jump table of a switch in update. */
u32 switch_update_electro_soldier01[14] = {
#include "data_inc/D_L09_00209590.inc"
};

u32 D_L09_002095C8[2] = {0}; /* D_L09_002095C8 */

/* Jump table of a switch in SetSteeringEnemyState. */
u32 switch_set_steering_enemy_state_2[10] = {
#include "data_inc/D_L09_002095D0.inc"
};

char D_L09_002097A0[120] = {
#include "data_inc/D_L09_002097A0.inc"
};

char D_L09_0020B924[132] = {
#include "data_inc/D_L09_0020B924.inc"
};

char D_L09_0020BEA6[122] = {
#include "data_inc/D_L09_0020BEA6.inc"
};

char D_L09_0020C288[120] = {
#include "data_inc/D_L09_0020C288.inc"
};

char D_L09_0020C631[135] = {
#include "data_inc/D_L09_0020C631.inc"
};

/* Pair of scale components copied when drawing the shocker. */
Vec2 clank_shocker_scale[1] = {
#include "data_inc/D_L09_0020C730.inc"
};

u32 D_L09_0020C738[2] = {0}; /* D_L09_0020C738 */

/* Jump table of a switch. */
u32 switch_update_lvl09_shocker[6] = {
#include "data_inc/D_L09_0020C740.inc"
};

char D_L09_0020C825[131] = {
#include "data_inc/D_L09_0020C825.inc"
};

u8 D_L09_0020C973[5] = {0}; /* D_L09_0020C973 */

/* Spark emission uses the count colors and random lifetime and size ranges. */
SparkBurst clank_spark_burst[1] = {
#include "data_inc/D_L09_0020C978.inc"
};

u8 D_L09_0020CAC5[3] = {0}; /* D_L09_0020CAC5 */

/* Leading position copied to the televator transform. */
PositionBlock clank_televator_position[1] = {
#include "data_inc/D_L09_0020CAC8.inc"
};

u32 D_L09_0020D688[2] = {0}; /* D_L09_0020D688 */

/* Jump table of a switch in UpdateNanoBot. */
u32 switch_update_nano_bot[13] = {
#include "data_inc/D_L09_0020D690.inc"
};

u32 D_L09_0020D6C4[3] = {0}; /* D_L09_0020D6C4 */

/* Jump table of a switch in SetAppearingEnemyState. */
u32 switch_set_appearing_enemy_state[9] = {
#include "data_inc/D_L09_0020D6D0.inc"
};

u32 D_L09_0020D6F4[1] = {0}; /* D_L09_0020D6F4 */

u8 D_L09_0020D7D9[7] = {0}; /* D_L09_0020D7D9 */

/* Passed to the path routine at the start of a phase. */
f32 nanobot_path_settings[12] = {
#include "data_inc/D_L09_0020D7E0.inc"
};

/* Used to move the bot in the alternate phase branch. */
f32 nanobot_motion_settings[12] = {
#include "data_inc/D_L09_0020D810.inc"
};

/* Impulse argument indexed by level. */
f32 nanobot_hit_strength[4] = {
#include "data_inc/D_L09_0020D840.inc"
};

/* The effect uses the follower count after the motion ranges and before the color limits. */
EffectSlotConfig nanobot_follower_config[1] = {
#include "data_inc/D_L09_0020D850.inc"
};

char D_L09_0020D8E8[128] = {
#include "data_inc/D_L09_0020D8E8.inc"
};

char D_L09_0020DD75[123] = {
#include "data_inc/D_L09_0020DD75.inc"
};

/* Jump table of a switch. */
u32 switch_shock_soldier01_update[16] = {
#include "data_inc/D_L09_0020F4A0.inc"
};

/* Jump table of a switch in SetGroupEnemyState. */
u32 switch_set_group_enemy_state_4[11] = {
#include "data_inc/D_L09_0020F4E0.inc"
};

u32 D_L09_0020F50C[1] = {0}; /* D_L09_0020F50C */

/* Passed with the heading pair during the soldier update. */
u32 shock_soldier_turn_parameters[4] = {
#include "data_inc/D_L09_0020F690.inc"
};

/* Preset passed to the spark spawner. */
u32 shock_soldier_spark_preset[42] = {
#include "data_inc/D_L09_0020F720.inc"
};

char D_L09_0020FBD4[124] = {
#include "data_inc/D_L09_0020FBD4.inc"
};

u32 D_L09_0020FE6C[1] = {0}; /* D_L09_0020FE6C */

/* Particle kind selects a burst record when the timer expires. */
u32 inside_clank_burst_presets[76] = {
#include "data_inc/D_L09_0020FE70.inc"
};

char D_PAL_L09_001DA480[8] = {
#include "data_inc/D_PAL_L09_001DA480.inc"
};

u32 D_PAL_L09_001F6410[1] = {
#include "data_inc/D_PAL_L09_001F6410.inc"
};

char D_PAL_L09_001F6414[228] = {
#include "data_inc/D_PAL_L09_001F6414.inc"
};
