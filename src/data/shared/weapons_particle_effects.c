/* Cached emitter for the flame cone. */
s32 flamethrower_cone_handle[1] = {
#include "data_inc/D_L01_002078B0.inc"
};

/* Number of beams attempted per emission. */
u32 flame_beam_count[1] = {
#include "data_inc/D_L01_002078B4.inc"
};

/* Random velocity bound on each axis. */
f32 flame_velocity_spread[1] = {
#include "data_inc/D_L01_002078B8.inc"
};

/* Velocity bound for the alternate beam. */
f32 flame_alt_velocity_spread[1] = {0}; /* D_L01_002078BC */

/* Random displacement bound on the horizontal axes. */
f32 flame_horizontal_spread[1] = {
#include "data_inc/D_L01_002078C0.inc"
};

/* Lower bound for random beam width. */
f32 flame_min_width[1] = {
#include "data_inc/D_L01_002078C4.inc"
};

/* Normal upper bound for beam width. */
f32 flame_max_width[1] = {
#include "data_inc/D_L01_002078C8.inc"
};

/* Upgraded upper bound for beam width. */
f32 flame_upgraded_max_width[1] = {
#include "data_inc/D_L01_002078CC.inc"
};

/* Default taper passed to beam creation. */
f32 flame_taper[1] = {
#include "data_inc/D_L01_002078D0.inc"
};

/* Taper for the alternate beam. */
f32 flame_alt_taper[1] = {
#include "data_inc/D_L01_002078D4.inc"
};

/* Local offset transformed by the weapon matrix. */
Vec4 flame_muzzle_offset[1] = {
#include "data_inc/D_L01_002078E0.inc"
};

/* Reload value for the emission countdown. */
f32 flame_emission_interval[1] = {
#include "data_inc/D_L01_002078F0.inc"
};

/* Decremented once per emission update. */
f32 flame_emission_countdown[1] = {
#include "data_inc/D_L01_002078F4.inc"
};

/* Default beam lifetime in frames. */
s32 flame_beam_frames[1] = {
#include "data_inc/D_L01_002078F8.inc"
};

/* Alternate beam lifetime in frames. */
s32 flame_alt_beam_frames[1] = {
#include "data_inc/D_L01_002078FC.inc"
};

/* Scales the negative weapon up vector. */
f32 flame_downward_scale[1] = {
#include "data_inc/D_L01_00207934.inc"
};

/* Gates emission at the transformed muzzle. */
u32 flame_muzzle_phase[1] = {0}; /* D_L01_00207938 */

/* Default configuration passed to the cone emitter. */
u32 flame_cone_normal[4] = {
#include "data_inc/D_L01_00207948.inc"
};

/* Cone configuration selected by the upgrade test. */
u32 flame_cone_upgraded[11] = {
#include "data_inc/D_L01_00207978.inc"
};

/* Flame emission reads the first color. */
u32 D_L01_002212FC[3] = {
#include "data_inc/D_L01_002212FC.inc"
};
