/* Sentry turret stores playback in its charge voice. */
SoundPointer sentry_turret_charge_sound[1] = {0}; /* D_L06_001F7BB4 */

/* Sentry turret stores playback in its hum voice. */
SoundPointer sentry_turret_hum_sound[1] = {0}; /* D_L06_001F7BB8 */

/* Shot times indexed by shot in the shorter sequence. */
f32 sentry_short_shot_times[2] = {
#include "data_inc/D_L06_00214180.inc"
};

/* Shot times indexed by shot in the longer sequence. */
f32 sentry_long_shot_times[5] = {
#include "data_inc/D_L06_00214188.inc"
};
