/* Symmetric random range for emitted particle size. */
f32 robot_head_size_spread[1] = {
#include "data_inc/D_L06_001F7E14.inc"
};

/* Growth passed to the robot head particle emitter. */
f32 robot_head_particle_growth[1] = {
#include "data_inc/D_L06_001F7E18.inc"
};

/* First frame argument for robot head particles. */
f32 robot_head_particle_frames_a[1] = {
#include "data_inc/D_L06_001F7E1C.inc"
};

/* Second frame argument for robot head particles. */
f32 robot_head_particle_frames_b[1] = {
#include "data_inc/D_L06_001F7E20.inc"
};

/* Symmetric random range for particle turn. */
f32 robot_head_turn_spread[1] = {
#include "data_inc/D_L06_001F7E24.inc"
};

/* Symmetric random range for particle spin. */
f32 robot_head_spin_spread[1] = {0}; /* D_L06_001F7E28 */

/* Packed particle color passed to the emitter. */
u32 robot_head_particle_color[1] = {
#include "data_inc/D_L06_001F7E2C.inc"
};

/* Symmetric random range for emission rate. */
f32 robot_head_rate_spread[1] = {0}; /* D_L06_001F7E30 */

/* First word limits the particle emission loop. */
u32 robot_head_particle_count[2] = {
#include "data_inc/D_L06_001F7E34.inc"
};

/* Speed and turn settings used when the head is not alerted. */
HeadMovement robot_head_normal_motion[1] = {
#include "data_inc/D_L06_00216410.inc"
};

/* Color used when following a path. */
ColorBytes robot_head_path_color[1] = {
#include "data_inc/D_L06_00216490.inc"
};
