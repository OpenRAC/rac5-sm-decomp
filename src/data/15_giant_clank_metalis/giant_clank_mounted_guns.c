/* Particle index and parameters at the start of the burst style table. */
GunBurstStart giant_clank_burst_styles[1] = {
#include "data_inc/D_L15_0015BA90.inc"
};

/* Shell index selects light and light size. */
GunShellStart giant_clank_shell_styles[1] = {
#include "data_inc/D_L15_0015BD28.inc"
};

/* Beam index selects a light. */
GunBeamStart giant_clank_beam_styles[1] = {
#include "data_inc/D_L15_0016F838.inc"
};

/* Maps gun kind to streak style. */
s32 giant_clank_streak_indices[12] = {
#include "data_inc/D_L15_0016F968.inc"
};

/* Maps gun kind to beam style. */
s32 giant_clank_beam_indices[12] = {
#include "data_inc/D_L15_0016F998.inc"
};

/* Maps gun kind to a sound. */
GiantClankGunIndices giant_clank_sound_indices[1] = {
#include "data_inc/D_L15_0016F9C8.inc"
};
