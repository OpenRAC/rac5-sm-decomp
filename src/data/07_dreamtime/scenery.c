/* Electric glass reads the level from the cached record. */
DataAddress electric_glass_shared[1] = {0}; /* D_L07_0021CFE4 */

/* Door update plays the sound referenced at the start. */
u32 dreamtime_exploding_door_sound[3] = {
#include "data_inc/D_L07_0021CFF4.inc"
};

/* Setup writes the packet passed to each guard beam segment. */
GuardPacket guard_beam_packet[1] = {
#include "data_inc/D_L07_0021D000.inc"
};

/* Guard beam draws segments using the count returned by setup. */
s32 guard_beam_count[1] = {
#include "data_inc/D_L07_0021D050.inc"
};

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

/* Sound resolved for positional playback on the platform. */
DataAddress dreamtime_platform_sound[1] = {0}; /* D_L07_0021D07C */

/* Preserves the start flag during activation. */
u8 dreamtime_platform_keep_start[1] = {0}; /* D_L07_0021D080 */

/* Platform activation can clear the leading start flag. */
u8 dreamtime_platform_start[11] = {
#include "data_inc/D_L07_0021D081.inc"
};

/* Cached class used to walk the statue areas. */
DataAddress dreamtime_statue_class[1] = {0}; /* D_L07_0021D094 */

/* Falling statue tracks playback in its sound slot. */
DataAddress falling_statue_sound[1] = {0}; /* D_L07_0021D098 */

/* Tower update passes this handle with the object position. */
s32 dreamtime_tower_effect_handle[1] = {0}; /* D_L07_0021D0BC */

/* Address stored in the second effect parameter record. */
TowerEffectBlock dreamtime_tower_effect_settings[1] = {
#include "data_inc/D_L07_0021D0C0.inc"
};

/* First sound resolved for the tower update. */
DataAddress dreamtime_tower_sound_a[1] = {0}; /* D_L07_0021D0F8 */

/* Tower update uses the second sound pointer at the start. */
u32 dreamtime_tower_sound_b[3] = {
#include "data_inc/D_L07_0021D0FC.inc"
};

/* Jump table of a switch in UpdateElectricGlass. */
u32 switch_update_electric_glass[1] = {
#include "data_inc/D_L07_00239028.inc"
};

u32 D_L07_0023902C[1] = {0}; /* D_L07_0023902C */

u8 D_L07_00239087[1] = {0}; /* D_L07_00239087 */

/* First offset copied during electric glass update. */
Vec3 electric_glass_offset_a[1] = {
#include "data_inc/D_L07_00239088.inc"
};

u32 D_L07_00239094[1] = {0}; /* D_L07_00239094 */

/* Alternate offset at the start of the block. */
PositionBlock electric_glass_offset_b[1] = {
#include "data_inc/D_L07_00239098.inc"
};

u8 D_L07_002391E1[7] = {0}; /* D_L07_002391E1 */

/* Door update places transforms at successive positions. */
DoorPositions exploding_door_positions[1] = {
#include "data_inc/D_L07_002391E8.inc"
};

/* Scale applied to the platform transform on activation. */
VectorSlot dreamtime_platform_scale[1] = {
#include "data_inc/D_L07_00239740.inc"
};

u8 D_L07_0023984D[3] = {0}; /* D_L07_0023984D */

/* Stage index selects speed and callbacks for platform motion. */
PlatformStages dreamtime_platform_stages[1] = {
#include "data_inc/D_L07_00239850.inc"
};

/* Leading spring smooths the scaled stage speed. */
SpringBlock dreamtime_platform_speed_spring[1] = {
#include "data_inc/D_L07_002398B8.inc"
};

/* Weights applied to the forward or side axis to form the target. */
f32 falling_statue_axis_weights[4] = {
#include "data_inc/D_L07_00239B70.inc"
};

/* Three rows of weights sampled during the fall. */
f32 falling_statue_curves[12] = {
#include "data_inc/D_L07_00239B80.inc"
};

/* Particle emission reads the coordinates of each point. */
StatuePoints statue_emission_points[1] = {
#include "data_inc/D_L07_00239BB0.inc"
};
