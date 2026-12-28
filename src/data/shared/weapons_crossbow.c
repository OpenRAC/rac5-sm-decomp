/* Bolt settings by level with a gauge icon and a slot id. */
CrossbowStage crossbow_stages[4] = {
#include "data_inc/D_L01_002074F8.inc"
};

/* Sound pointer used while adjusting the zoom. */
u32 crossbow_zoom_sound[3] = {
#include "data_inc/D_L01_00207538.inc"
};

/* Draw list for the first shot trail. */
u32 crossbow_first_trail_handle[1] = {
#include "data_inc/D_L01_00207544.inc"
};

/* Draw list for the second shot trail. */
u32 crossbow_second_trail_handle[1] = {
#include "data_inc/D_L01_00207548.inc"
};

/* Cached group for the first two particle requests. */
s32 crossbow_primary_particles[1] = {
#include "data_inc/D_L01_0020754C.inc"
};

/* Cached group for the other shot particles. */
s32 crossbow_secondary_particles[1] = {
#include "data_inc/D_L01_00207550.inc"
};

/* Packed texture for the larger shot glow. */
u32 crossbow_large_glow_texture[1] = {
#include "data_inc/D_L01_00207554.inc"
};

/* Packed texture for the smaller shot glow. */
u32 crossbow_small_glow_texture[1] = {
#include "data_inc/D_L01_00207558.inc"
};

/* Three layers with a height and effect handle in each. */
u32 crossbow_beam_layers[55] = {
#include "data_inc/D_L01_00207560.inc"
};

/* Supplied during crossbow setup and updates. */
Vec4 crossbow_activation_vector[1] = {
#include "data_inc/D_L01_0021FB98.inc"
};

/* The crossbow hit search takes its settings from the start. */
u32 D_L01_0021FBB8[38] = {
#include "data_inc/D_L01_0021FBB8.inc"
};

/* Density sets the sample count for the first shot trail. */
TrailPathSettings crossbow_first_trail_settings[1] = {
#include "data_inc/D_L01_0021FCC8.inc"
};

/* Density sets the sample count for the second shot trail. */
TrailPathSettings crossbow_second_trail_settings[1] = {
#include "data_inc/D_L01_0021FCE0.inc"
};
