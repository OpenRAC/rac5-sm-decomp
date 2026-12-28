/* Initializes the first subrecord when the slot is ready. */
s32 monster_ram_first_handle[1] = {
#include "data_inc/D_L08_00251E9C.inc"
};

/* Initializes the second subrecord when the slot is ready. */
s32 monster_ram_second_handle[1] = {
#include "data_inc/D_L08_00251EA0.inc"
};

/* Spawner plays the leading sound pointer at a position. */
u32 monster_ram_spawn_sound[2] = {
#include "data_inc/D_L08_00251EA4.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_farmer_bot[13] = {
#include "data_inc/D_L08_0026C410.inc"
};

u8 D_L08_0026C4F3[5] = {0}; /* D_L08_0026C4F3 */

/* Movement settings used in the twelfth state. */
FarmerPath farmer_bot_state_twelve_path[1] = {
#include "data_inc/D_L08_0026C4F8.inc"
};

/* Movement settings selected in the eleventh state. */
FarmerPath farmer_bot_state_eleven_path[1] = {
#include "data_inc/D_L08_0026C528.inc"
};

/* Group movement settings used in the ninth state. */
FarmerPath farmer_bot_group_path[1] = {
#include "data_inc/D_L08_0026C558.inc"
};

/* Leading settings used when following the waypoint list. */
FarmerWaypoints farmer_bot_waypoint_path[1] = {
#include "data_inc/D_L08_0026C588.inc"
};

u16 D_L08_0026C6DA[3] = {0}; /* D_L08_0026C6DA */

/* Vehicle activation passes these settings with its owner. */
u32 farmer_vehicle_link_settings[6] = {
#include "data_inc/D_L08_0026C6E0.inc"
};

/* Vehicle steering and animation selection share these settings. */
DriveSettings farmer_vehicle_drive[1] = {
#include "data_inc/D_L08_0026C6F8.inc"
};

/* Vehicle update reads an animation blend from this table. */
u32 farmer_vehicle_animations[36] = {
#include "data_inc/D_L08_0026C728.inc"
};

/* Jump table of a switch in UpdateHappyRam. */
u32 switch_update_happy_ram[11] = {
#include "data_inc/D_L08_0026D6F0.inc"
};

/* Turn settings used with the proxy target. */
f32 happy_ram_target_turn[4] = {
#include "data_inc/D_L08_0026D7F8.inc"
};

/* Turn settings used with the current rates. */
f32 happy_ram_turn[4] = {
#include "data_inc/D_L08_0026D808.inc"
};

/* Ram movement passes these settings to the path step. */
u32 happy_ram_path[12] = {
#include "data_inc/D_L08_0026D818.inc"
};

/* First bytes supply the animation and blend for a reaction. */
u32 happy_ram_reaction[32] = {
#include "data_inc/D_L08_0026D848.inc"
};

/* Jump table of a switch in HappyRamVehicle_update. */
u32 switch_happy_ram_vehicle_update[6] = {
#include "data_inc/D_L08_0026D940.inc"
};

u16 D_L08_0026D982[3] = {0}; /* D_L08_0026D982 */

/* Vehicle motion copies the animation and blend bytes. */
MotionBytes happy_ram_vehicle_motion[1] = {
#include "data_inc/D_L08_0026D988.inc"
};

u32 D_L08_0026D98C[1] = {0}; /* D_L08_0026D98C */

/* Steering and driving share these settings. */
DriveSettings happy_ram_vehicle_drive[1] = {
#include "data_inc/D_L08_0026D9A0.inc"
};

/* Activation passes this address with the resolved owner. */
RamHookBlock happy_ram_target_hooks[1] = {
#include "data_inc/D_L08_0026D9D0.inc"
};

/* Jump table of a switch in UpdateMonsterRam. */
u32 switch_update_monster_ram[21] = {
#include "data_inc/D_L08_00271490.inc"
};

/* Waypoint follower uses these settings with the path and turn count. */
f32 monster_ram_waypoint_path[12] = {
#include "data_inc/D_L08_002716A8.inc"
};

/* Ram movement uses these settings to step along the path. */
f32 monster_ram_path[12] = {
#include "data_inc/D_L08_00271708.inc"
};

/* First bytes supply an animation and blend percentage. */
u32 monster_ram_motion[32] = {
#include "data_inc/D_L08_00271738.inc"
};

/* Spawner kind selects the initial timer. */
u32 monster_ram_spawn_times[32] = {
#include "data_inc/D_L08_00271928.inc"
};
