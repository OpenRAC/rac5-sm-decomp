/* Effect setup passes this address with a second parameter block. */
u8 D_L01_001F44F8[5] = {
#include "data_inc/D_L01_001F44F8.inc"
};

/* Points to the active level records including lighting and object classes. */
u32 level_asset_table[1] = {0}; /* D_L01_00206D90 */

/* Bounds the loop that spawns debris. */
u32 debris_burst_count[] = {
#include "data_inc/D_L01_00207490.inc"
};

/* Created during setup and used at the piece position. */
s32 debris_piece_effect[1] = {
#include "data_inc/D_L01_002074AC.inc"
};

/* Model key for each piece of the debris burst. */
s32 bee_debris_models[3] = {
#include "data_inc/D_L01_0021C970.inc"
};

/* Passed with each debris velocity at launch. */
DebrisLaunch bee_debris_launch_settings[1] = {
#include "data_inc/D_L01_0021C998.inc"
};

/* Starts with the initial velocity vectors for the debris. */
u32 D_L01_0021C9B0[40] = {
#include "data_inc/D_L01_0021C9B0.inc"
};

/* The debris burst uses the start as launch parameters. */
u32 D_L01_0021E688[36] = {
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
PlanarPoint break_piece_sides[4] = {
#include "data_inc/D_L01_0021ED80.inc"
};

/* Passed with the direction when launching each broken piece. */
DebrisLaunch break_piece_launch_settings[1] = {
#include "data_inc/D_L01_0021EDE8.inc"
};

/* Surface particle emitted at the center of the break. */
BreakSurfaceParticle break_center_effect[1] = {
#include "data_inc/D_L01_0021EE00.inc"
};

/* Particle options for the shrapnel update. */
DebrisMotion head_shrapnel_options[1] = {
#include "data_inc/D_L01_002220F8.inc"
};

/* The shrapnel update reads a particle emitter at the start. */
u32 D_L01_00222138[] = {
#include "data_inc/D_L01_00222138.inc"
};

/* First cached handle passed with the linked object effect. */
s32 linked_break_effect_a[1] = {
#include "data_inc/D_L02_0021DC4C.inc"
};

/* Second cached handle passed with the linked object effect. */
s32 linked_break_effect_b[5] = {
#include "data_inc/D_L02_0021DC50.inc"
};

/* Local point transformed to locate the center of the pieces. */
LocalPointSlot object_piece_center[1] = {0}; /* D_L02_00235758 */

/* Creation key selected by piece index. */
u32 object_piece_keys[4] = {
#include "data_inc/D_L02_00235768.inc"
};

/* Launch parameters passed with the piece and direction. */
u32 object_piece_launch_settings[6] = {
#include "data_inc/D_L02_00235790.inc"
};

/* Joint selected to position each piece. */
s32 object_piece_joints[34] = {
#include "data_inc/D_L02_002357A8.inc"
};
