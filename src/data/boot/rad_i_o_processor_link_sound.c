/* The leading counter selects the interrupt variant of command dispatch. */
s32 rad_iop_handler_depth[2] = {
#include "data_inc/D_01EFC168.inc"
};

/* Each channel skips repeated buffer clearing while silent. */
s32 rad_channel_silent[2] = {0}; /* D_01EFC1B8 */

/* The channel selects the sound callback output and transfer source. */
RadAudioBuffer rad_channel_buffers[2] = {0}; /* D_01EFC1C0 */
