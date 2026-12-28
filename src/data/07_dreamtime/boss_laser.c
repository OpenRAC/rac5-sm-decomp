/* Laser update reads the packed flags patched at setup. */
u32 dreamtime_laser_flags[1] = {
#include "data_inc/D_L07_0021BA2C.inc"
};

/* First emitter used for a laser burst. */
ResourceSlot dreamtime_laser_emitter_a[1] = {
#include "data_inc/D_L07_0021BA30.inc"
};

/* Particle settings for the first laser burst. */
u32 dreamtime_laser_particle_a[4] = {
#include "data_inc/D_L07_0021BAC8.inc"
};

/* Second emitter used for a laser burst. */
ResourceSlot dreamtime_laser_emitter_b[1] = {
#include "data_inc/D_L07_0021BAE8.inc"
};

/* Particle settings for the second laser burst. */
u32 dreamtime_laser_particle_b[4] = {
#include "data_inc/D_L07_0021BB60.inc"
};

/* Motion settings passed with the laser burst. */
u32 dreamtime_laser_motion[4] = {
#include "data_inc/D_L07_0021BB80.inc"
};
