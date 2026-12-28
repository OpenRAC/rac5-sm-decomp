/* Sound pointer for the flight voice. */
u32 dropship_flight_sound[1] = {0}; /* D_L01_0020764C */

/* Sound pointer for the departure voice. */
u32 dropship_leave_sound[7] = {
#include "data_inc/D_L01_00207650.inc"
};

/* Enemy code passes the leading pointer to sound playback. */
AddressBlock20 path_enemy_sound[1] = {
#include "data_inc/D_L01_00208724.inc"
};

u32 D_L01_0021E788[2] = {0}; /* D_L01_0021E788 */

/* Jump table of a switch in UpdateCrab. */
u32 switch_update_crab[26] = {
#include "data_inc/D_L01_0021E790.inc"
};

u32 D_L01_0021E7F8[2] = {0}; /* D_L01_0021E7F8 */

/* Jump table of a switch in ChangeCrabState. */
u32 switch_change_crab_state[39] = {
#include "data_inc/D_L01_0021E800.inc"
};

u32 D_L01_0021E89C[1] = {0}; /* D_L01_0021E89C */

u8 D_L01_0021E991[7] = {0}; /* D_L01_0021E991 */

CrabTravel crab_motion_settings[1] = {
#include "data_inc/D_L01_0021E998.inc"
};

u32 D_L01_0021E9C4[1] = {0}; /* D_L01_0021E9C4 */

/* Copied by value into the crab state request. */
u8 crab_movement_animation_ids[4] = {
#include "data_inc/D_L01_0021EA38.inc"
};

u32 D_L01_0021EA3C[1] = {0}; /* D_L01_0021EA3C */

/* Passed with both turn rates during the crab update. */
f32 crab_turn_settings[4] = {
#include "data_inc/D_L01_0021EA40.inc"
};

/* Jump table of a switch in UpdateDropshipB. */
u32 switch_update_dropship_b[5] = {
#include "data_inc/D_L01_00220070.inc"
};

u32 D_L01_00220084[1] = {0}; /* D_L01_00220084 */

u16 D_L01_00220242[3] = {0}; /* D_L01_00220242 */

/* Resource names follow the settings. */
DropPoint dropship_local_drop_point[1] = {
#include "data_inc/D_L01_00220248.inc"
};

/* Jump table of a switch in SetPathEnemyState. */
u32 switch_set_path_enemy_state[18] = {
#include "data_inc/D_L01_00223D40.inc"
};

/* Particle settings used at sampled points along the trail. */
u32 shrapnel_trail_particles[48] = {
#include "data_inc/D_L01_002292C8.inc"
};

/* Jump table of a switch in UpdateTrainingBot. */
u32 switch_update_training_bot[16] = {
#include "data_inc/D_L01_00229400.inc"
};

u8 D_L01_0022950D[3] = {0}; /* D_L01_0022950D */

/* The training bot uses these movement and turn settings on its path. */
PathMotion training_bot_path_settings[1] = {
#include "data_inc/D_L01_00229510.inc"
};

/* Turn settings passed with the training bot direction. */
f32 training_bot_turn_settings[4] = {
#include "data_inc/D_L01_00229560.inc"
};

/* Particle parameters shared by the burst and bounds updates. */
u32 training_bot_particles[16] = {
#include "data_inc/D_L01_00229570.inc"
};

/* Four bytes passed by value to the path routine. */
u8 training_bot_path_bytes[4] = {
#include "data_inc/D_L01_002295C0.inc"
};

u32 D_L01_002295C4[1] = {0}; /* D_L01_002295C4 */

/* Local point transformed to locate the fragment center. */
VectorSlot shrapnel_local_center[1] = {
#include "data_inc/D_L01_00229728.inc"
};

/* Object key selected by fragment index. */
s32 shrapnel_spawn_keys[4] = {
#include "data_inc/D_L01_00229748.inc"
};

/* Flight parameters passed with the fragment direction. */
u32 shrapnel_launch_settings[6] = {
#include "data_inc/D_L01_00229770.inc"
};

/* Attachment selected by fragment index. */
s32 shrapnel_attachment_indices[4] = {
#include "data_inc/D_L01_002297A0.inc"
};
