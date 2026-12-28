/* Crystal shutdown converts the leading float for burst emission. */
u32 gravity_crystal_burst_handle[] = {
#include "data_inc/D_L01_00207A38.inc"
};

/* Particle type for the bursts emitted by the gravity crystal. */
BurstParticleType gravity_crystal_burst_particles[1] = {
#include "data_inc/D_L01_00221F70.inc"
};

/* The debris emitter uses the leading matrix to turn particle directions. */
u32 D_L01_00221FA8[46] = {
#include "data_inc/D_L01_00221FA8.inc"
};
