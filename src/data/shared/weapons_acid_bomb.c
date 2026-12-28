/* Start of the sound pointers indexed by the splash handler. */
u32 acid_bomb_sounds[1] = {0}; /* D_L01_002070D0 */

/* Passed to the emitter at the splash position. */
u32 acid_bomb_splash_emitter[1] = {
#include "data_inc/D_L01_002070DC.inc"
};

/* Used with the contact point and side on impact. */
u32 acid_drop_contact_effect[3] = {
#include "data_inc/D_L01_002070E0.inc"
};

/* Hit flash color by upgrade state. */
u32 acid_hit_flash_colors[2] = {
#include "data_inc/D_L01_0021AEB8.inc"
};

/* Trail color by upgrade state. */
u32 acid_hit_trail_colors[2] = {
#include "data_inc/D_L01_0021AEC0.inc"
};

/* Splash and hit parameter by upgrade state. */
s32 acid_splash_parameters[2] = {
#include "data_inc/D_L01_0021AED0.inc"
};

/* First color pair checked against the drop color. */
u32 acid_drop_first_colors[2] = {
#include "data_inc/D_L01_0021AED8.inc"
};

/* Second color pair checked against the drop color. */
u32 acid_drop_second_colors[2] = {
#include "data_inc/D_L01_0021AEE0.inc"
};

/* Third color pair checked against the drop color. */
u32 acid_drop_third_colors[2] = {
#include "data_inc/D_L01_0021AEE8.inc"
};

/* Drop color by upgrade state and drop index. */
AcidDropColors acid_hit_drop_colors[2] = {
#include "data_inc/D_L01_0021AEF0.inc"
};

/* Selects the texture for each acid drop. */
s32 acid_drop_texture_indices[10] = {
#include "data_inc/D_L01_0021AF40.inc"
};

/* Selects the blend for each acid drop. */
s32 acid_drop_blend_indices[10] = {
#include "data_inc/D_L01_0021AF68.inc"
};

/* The particle list is selected by drop index at the start of this block. */
s32 D_L01_0021AF90[40] = {
#include "data_inc/D_L01_0021AF90.inc"
};
