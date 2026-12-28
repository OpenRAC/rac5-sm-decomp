/* Leading pointer tracks the particle currently being processed */
ParticleUpdateState active_particle_state[1] = {
#include "data_inc/D_L01_001F6398.inc"
};

/* First bytes of the texture word patched at activation. */
char flamethrower_texture_prefix[3] = {
#include "data_inc/D_L01_002078AC.inc"
};

/* Size of the blended muzzle glow. */
f32 flame_blended_glow_size[1] = {
#include "data_inc/D_L01_00207900.inc"
};

/* Normal outer glow size. */
f32 flame_outer_glow_size[1] = {
#include "data_inc/D_L01_00207904.inc"
};

/* Outer glow size for the stronger flame. */
f32 flame_strong_outer_glow_size[1] = {
#include "data_inc/D_L01_00207908.inc"
};

/* Normal inner glow size. */
f32 flame_inner_glow_size[1] = {
#include "data_inc/D_L01_0020790C.inc"
};

/* Inner glow size for the stronger flame. */
f32 flame_strong_inner_glow_size[1] = {
#include "data_inc/D_L01_00207910.inc"
};

/* Texture for the blended glow. */
s32 flame_blended_glow_texture[1] = {
#include "data_inc/D_L01_00207914.inc"
};

/* Texture for the outer glow. */
s32 flame_outer_glow_texture[1] = {
#include "data_inc/D_L01_00207918.inc"
};

/* Texture for the inner glow. */
s32 flame_inner_glow_texture[1] = {
#include "data_inc/D_L01_0020791C.inc"
};

/* Lifetime in frames shared by the three glows. */
f32 flame_glow_frames[5] = {
#include "data_inc/D_L01_00207920.inc"
};

/* Cycles through seven steps during firing. */
u32 flame_late_phase[3] = {
#include "data_inc/D_L01_0020793C.inc"
};

/* First sample for flamethrower activation. */
u32 flamethrower_first_sample[4] = {
#include "data_inc/D_L01_002212B8.inc"
};

/* Second sample for flamethrower activation. */
u32 flamethrower_second_sample[4] = {
#include "data_inc/D_L01_002212C8.inc"
};

/* Includes the starting and ending colors of flame beams. */
u32 flame_beam_colors[5] = {
#include "data_inc/D_L01_002212D8.inc"
};

/* The late flamethrower update reads a color at the start. */
u32 D_L01_002212F0[3] = {
#include "data_inc/D_L01_002212F0.inc"
};

/* Passed with muzzle and smoke vectors during flame emission. */
u32 D_L01_00221308[2] = {
#include "data_inc/D_L01_00221308.inc"
};

/* Starts with the radius and height for flame particle updates. */
u32 D_L01_00221310[9] = {
#include "data_inc/D_L01_00221310.inc"
};

/* The first word limits release while testing for a faded effect. */
u32 D_L01_00221334[35] = {
#include "data_inc/D_L01_00221334.inc"
};

/* Activation replaces the packed index bits. */
u32 mp_flamethrower_packed_word[1] = {
#include "data_inc/D_L16_001BDADC.inc"
};
