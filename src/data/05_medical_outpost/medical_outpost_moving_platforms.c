/* Bounds the loop rebasing live platform actors. */
u32 outpost_platform_base_count[1] = {
#include "data_inc/D_L05_001F77FC.inc"
};

/* Limits the enabled links processed within the base loop. */
u32 outpost_platform_link_count[1] = {
#include "data_inc/D_L05_001F7800.inc"
};

/* Each spark plays this sound through its own slot. */
ResolvedSoundSlot outpost_platform_spark_sound[1] = {0}; /* D_L05_001F7810 */

/* Played on the platform without saving a voice. */
ResolvedSoundSlot outpost_platform_sound[1] = {0}; /* D_L05_001F7814 */

/* Copied to the platform matrix position. */
Vec3 outpost_platform_start[1] = {
#include "data_inc/D_L05_002112E0.inc"
};

/* Subtracting the origin gives each forward direction. */
Vec3 outpost_platform_targets[3] = {
#include "data_inc/D_L05_002112F0.inc"
};
