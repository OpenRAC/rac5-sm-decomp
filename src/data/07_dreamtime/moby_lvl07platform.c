/* Number of links to resolve in the first platform list. */
u32 dreamtime_platform_first_count[1] = {0}; /* D_L07_0021D06C */

/* Number of links to resolve in the second platform list. */
u32 dreamtime_platform_second_count[1] = {0}; /* D_L07_0021D070 */

/* Number of links to resolve in the third platform list. */
u32 dreamtime_platform_third_count[1] = {
#include "data_inc/D_L07_0021D074.inc"
};

/* Height written to the platform transform on activation. */
f32 dreamtime_platform_height[1] = {
#include "data_inc/D_L07_0021D078.inc"
};

/* Preserves the start flag during activation. */
u8 dreamtime_platform_keep_start[1] = {0}; /* D_L07_0021D080 */

/* Platform activation can clear the leading start flag. */
u8 dreamtime_platform_start[11] = {
#include "data_inc/D_L07_0021D081.inc"
};

/* Stage index selects speed and callbacks for platform motion. */
PlatformStages dreamtime_platform_stages[1] = {
#include "data_inc/D_L07_00239850.inc"
};

/* Leading spring smooths the scaled stage speed. */
PlatformSpring dreamtime_platform_speed_spring[1] = {
#include "data_inc/D_L07_002398B8.inc"
};
