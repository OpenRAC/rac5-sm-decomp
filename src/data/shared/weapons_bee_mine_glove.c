/* Start of the resolved sound pointers indexed by the mine update. */
u32 bee_mine_sounds[1] = {0}; /* D_L01_002071D4 */

/* Sound record played by the mine update. */
u32 bee_mine_sound[] = {
#include "data_inc/D_L01_002071D8.inc"
};

/* Copied into the bee mine throw state. */
f32 bee_mine_throw_initial_value[1] = {
#include "data_inc/D_L01_0021C578.inc"
};

/* Multiplies the sine of the phase by mine strength variant. */
f32 bee_mine_bob_amplitudes[2] = {
#include "data_inc/D_L01_0021C650.inc"
};

/* Lower random phase increment by strength variant. */
f32 bee_mine_phase_min[2] = {
#include "data_inc/D_L01_0021C658.inc"
};

/* Starts with the upper random phase increments by strength variant. */
u32 D_L01_0021C660[34] = {
#include "data_inc/D_L01_0021C660.inc"
};

/* First sample supplied when activating the glove. */
u32 bee_mine_first_sample[4] = {
#include "data_inc/D_L01_0021C760.inc"
};

/* Second sample supplied when activating the glove. */
u32 bee_mine_second_sample[4] = {
#include "data_inc/D_L01_0021C770.inc"
};

/* Bee mine throw setup copies the first sample. */
u32 D_L01_0021C780[34] = {
#include "data_inc/D_L01_0021C780.inc"
};
