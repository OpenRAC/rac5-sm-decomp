/* Run lengths in groups of eight coefficients indexed by the run code. */
u8 bink_audio_run_lengths[16] = {
#include "data_inc/D_01EFC1D8.inc"
};

/* Band boundaries compared with half the sample rate. */
u32 bink_audio_band_frequencies[25] = {
#include "data_inc/D_01EFC1E8.inc"
};

/* Band scales indexed by the code read from the audio stream. */
f32 bink_audio_band_scales[256] = {
#include "data_inc/D_01EFC250.inc"
};

/* Audio decoding indexes powers of two here and file operations address controls inside the same range. */
u32 D_01EFC650[32] = {
#include "data_inc/D_01EFC650.inc"
};
