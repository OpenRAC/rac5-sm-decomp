/* Pulse update supplies these settings for each ribbon. */
u32 clank_pulse_ribbon_settings[9] = {
#include "data_inc/D_L09_001F24E0.inc"
};

/* Shared handle used to initialize pulse ribbons. */
ResourceSlot clank_pulse_ribbon_handle[1] = {0}; /* D_L09_001F2504 */
