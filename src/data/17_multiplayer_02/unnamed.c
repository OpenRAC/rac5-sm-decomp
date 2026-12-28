char D_L17_0018E200[8] = {
#include "data_inc/D_L17_0018E200.inc"
};

u16 D_L17_001A009A[1] = {
#include "data_inc/D_L17_001A009A.inc"
};

u8 D_L17_001B11A5[3] = {0}; /* D_L17_001B11A5 */

/* Played at the object position when available. */
MpSoundRef mp_proximity_sound[1] = {0}; /* D_L17_001B11AC */

/* Resolved during setup and played on a turret state change. */
MpSoundRef mp_turret_state_sound[1] = {0}; /* D_L17_001B11C8 */

u32 D_L17_001B1214[1] = {0}; /* D_L17_001B1214 */

/* Matching a record identifier selects the place index. */
MpWaterKeys mp_water_place_keys[1] = {
#include "data_inc/D_L17_001B1250.inc"
};

/* First byte prevents a second walk of the node chain. */
u8 spawn_building_nodes_ready[28] = {
#include "data_inc/D_L17_001B1818.inc"
};

u32 D_L17_001C39F8[1] = {
#include "data_inc/D_L17_001C39F8.inc"
};

u32 D_L17_001C39FC[1] = {
#include "data_inc/D_L17_001C39FC.inc"
};

u32 D_L17_001C3A90[1] = {
#include "data_inc/D_L17_001C3A90.inc"
};

u32 D_L17_001C3A94[1] = {
#include "data_inc/D_L17_001C3A94.inc"
};

u32 D_L17_001C3A98[1] = {
#include "data_inc/D_L17_001C3A98.inc"
};

u32 D_L17_001C3A9C[1] = {
#include "data_inc/D_L17_001C3A9C.inc"
};

u32 D_L17_001C3AA0[1] = {
#include "data_inc/D_L17_001C3AA0.inc"
};

u32 D_L17_001C3AA4[1] = {
#include "data_inc/D_L17_001C3AA4.inc"
};

u32 D_L17_001C3AB8[1] = {
#include "data_inc/D_L17_001C3AB8.inc"
};

u32 D_L17_001C3ABC[1] = {
#include "data_inc/D_L17_001C3ABC.inc"
};

u32 D_L17_001C3AC0[1] = {
#include "data_inc/D_L17_001C3AC0.inc"
};

u32 D_L17_001C3AC4[1] = {
#include "data_inc/D_L17_001C3AC4.inc"
};

u32 D_L17_001C3AC8[1] = {
#include "data_inc/D_L17_001C3AC8.inc"
};

u32 D_L17_001C3ACC[1] = {
#include "data_inc/D_L17_001C3ACC.inc"
};

u32 D_L17_001C3B78[1] = {
#include "data_inc/D_L17_001C3B78.inc"
};

u32 D_L17_001C3B7C[1] = {
#include "data_inc/D_L17_001C3B7C.inc"
};

u32 D_L17_001C3B80[1] = {
#include "data_inc/D_L17_001C3B80.inc"
};

u32 D_L17_001C3B84[1] = {
#include "data_inc/D_L17_001C3B84.inc"
};

u32 D_L17_001C3BA0[1] = {
#include "data_inc/D_L17_001C3BA0.inc"
};

u32 D_L17_001C3BA4[1] = {
#include "data_inc/D_L17_001C3BA4.inc"
};

u32 D_L17_001C4F18[1] = {
#include "data_inc/D_L17_001C4F18.inc"
};

u32 D_L17_001C4F1C[39] = {
#include "data_inc/D_L17_001C4F1C.inc"
};

u8 D_L17_001C64B5[131] = {
#include "data_inc/D_L17_001C64B5.inc"
};

char D_L17_001C6C08[13] = {
#include "data_inc/D_L17_001C6C08.inc"
};

u8 D_L17_001C6C15[3] = {0}; /* D_L17_001C6C15 */

u32 D_L17_001C6C18[1] = {
#include "data_inc/D_L17_001C6C18.inc"
};

u32 D_L17_001C6C1C[25] = {
#include "data_inc/D_L17_001C6C1C.inc"
};

u8 D_L17_001C6C91[7] = {0}; /* D_L17_001C6C91 */

/* Sent to the matching player when the attraction hint is enabled. */
char mp_attract_mines_hint[19] = {
#include "data_inc/D_L17_001C6CA8.inc"
};

u8 D_L17_001C6CBB[5] = {0}; /* D_L17_001C6CBB */

/* Sent to the matching player when the base hint is enabled. */
char mp_place_on_base_hint[19] = {
#include "data_inc/D_L17_001C6CC0.inc"
};

u8 D_L17_001C6CD3[5] = {0}; /* D_L17_001C6CD3 */

/* Sent to the matching player when the field hint is enabled. */
char mp_place_on_forcefield_hint[25] = {
#include "data_inc/D_L17_001C6CD8.inc"
};

u8 D_L17_001C6CF1[7] = {0}; /* D_L17_001C6CF1 */

/* Pulls the angle toward its target and clamps the rate. */
MpSpring beacon_angle_spring[1] = {
#include "data_inc/D_L17_001C6CF8.inc"
};

u32 D_L17_001C6D04[1] = {0}; /* D_L17_001C6D04 */

char D_L17_001C6D90[10] = {
#include "data_inc/D_L17_001C6D90.inc"
};

u16 D_L17_001C6D9A[3] = {0}; /* D_L17_001C6D9A */

u32 D_L17_001C6DA0[1] = {
#include "data_inc/D_L17_001C6DA0.inc"
};

u32 D_L17_001C6DA4[25] = {
#include "data_inc/D_L17_001C6DA4.inc"
};

/* Sent when the other object belongs to the recorded owner. */
char mp_avoid_mines_hint[17] = {
#include "data_inc/D_L17_001C6E08.inc"
};

u8 D_L17_001C6E19[7] = {0}; /* D_L17_001C6E19 */

u32 D_L17_001C6E2C[1] = {0}; /* D_L17_001C6E2C */

char D_L17_001C6EB8[20] = {
#include "data_inc/D_L17_001C6EB8.inc"
};

u32 D_L17_001C6ECC[1] = {0}; /* D_L17_001C6ECC */

u32 D_L17_001C6ED0[1] = {
#include "data_inc/D_L17_001C6ED0.inc"
};

u32 D_L17_001C6ED4[55] = {
#include "data_inc/D_L17_001C6ED4.inc"
};

u16 D_L17_001C72B6[69] = {
#include "data_inc/D_L17_001C72B6.inc"
};

char D_L17_001C7340[20] = {
#include "data_inc/D_L17_001C7340.inc"
};

u32 D_L17_001C7354[1] = {0}; /* D_L17_001C7354 */

u32 D_L17_001C7358[1] = {
#include "data_inc/D_L17_001C7358.inc"
};

u32 D_L17_001C735C[4] = {
#include "data_inc/D_L17_001C735C.inc"
};

u32 D_L17_001C736C[1] = {
#include "data_inc/D_L17_001C736C.inc"
};

u32 D_L17_001C7370[20] = {
#include "data_inc/D_L17_001C7370.inc"
};

u8 D_L17_001C73D5[3] = {0}; /* D_L17_001C73D5 */

u8 D_L17_001C73E7[1] = {0}; /* D_L17_001C73E7 */

u16 D_L17_001C73F6[1] = {0}; /* D_L17_001C73F6 */

char D_L17_001C73F8[26] = {
#include "data_inc/D_L17_001C73F8.inc"
};

char D_L17_001C7490[15] = {
#include "data_inc/D_L17_001C7490.inc"
};

u8 D_L17_001C749F[1] = {0}; /* D_L17_001C749F */

u32 D_L17_001C74A0[1] = {
#include "data_inc/D_L17_001C74A0.inc"
};

u32 D_L17_001C74A4[4] = {
#include "data_inc/D_L17_001C74A4.inc"
};

u32 D_L17_001C74B4[1] = {
#include "data_inc/D_L17_001C74B4.inc"
};

u32 D_L17_001C74B8[20] = {
#include "data_inc/D_L17_001C74B8.inc"
};

char D_L17_001C7508[39] = {
#include "data_inc/D_L17_001C7508.inc"
};

u8 D_L17_001C752F[1] = {0}; /* D_L17_001C752F */

/* Translations copied into the water matrices in order. */
Vec3 mp_water_origins[6] = {
#include "data_inc/D_L17_001C7530.inc"
};

/* Rotation angles paired with the water origins. */
f32 mp_water_angles[6] = {
#include "data_inc/D_L17_001C7578.inc"
};

u8 D_L17_001C75F9[151] = {
#include "data_inc/D_L17_001C75F9.inc"
};

char D_L17_001C9590[14] = {
#include "data_inc/D_L17_001C9590.inc"
};

u16 D_L17_001C959E[1] = {0}; /* D_L17_001C959E */

u32 D_L17_001C95A0[1] = {
#include "data_inc/D_L17_001C95A0.inc"
};

u32 D_L17_001C95A4[4] = {
#include "data_inc/D_L17_001C95A4.inc"
};

u32 D_L17_001C95B4[1] = {
#include "data_inc/D_L17_001C95B4.inc"
};

u32 D_L17_001C95B8[20] = {
#include "data_inc/D_L17_001C95B8.inc"
};

u8 D_L17_001C961D[3] = {0}; /* D_L17_001C961D */

u32 D_L17_001C9634[1] = {0}; /* D_L17_001C9634 */

u32 D_L17_001C964C[1] = {0}; /* D_L17_001C964C */

u8 D_L17_001C9663[5] = {0}; /* D_L17_001C9663 */

u8 D_L17_001C967B[5] = {0}; /* D_L17_001C967B */

u16 D_L17_001C9692[3] = {0}; /* D_L17_001C9692 */

char D_L17_001C9698[53] = {
#include "data_inc/D_L17_001C9698.inc"
};

u8 D_L17_001C96CD[3] = {0}; /* D_L17_001C96CD */

char D_L17_001C9760[22] = {
#include "data_inc/D_L17_001C9760.inc"
};

u16 D_L17_001C9776[1] = {0}; /* D_L17_001C9776 */

u32 D_L17_001C9778[1] = {
#include "data_inc/D_L17_001C9778.inc"
};

u32 D_L17_001C977C[25] = {
#include "data_inc/D_L17_001C977C.inc"
};

/* Fade gravity and bounce parameters indexed by debris kind. */
MpDebrisMotion spawn_debris_motion[12] = {
#include "data_inc/D_L17_001C9810.inc"
};

char D_L17_001C9DF8[12] = {
#include "data_inc/D_L17_001C9DF8.inc"
};

u32 D_L17_001C9E04[1] = {0}; /* D_L17_001C9E04 */

u32 D_L17_001C9E08[1] = {
#include "data_inc/D_L17_001C9E08.inc"
};

u32 D_L17_001C9E0C[4] = {
#include "data_inc/D_L17_001C9E0C.inc"
};

u32 D_L17_001C9E1C[1] = {
#include "data_inc/D_L17_001C9E1C.inc"
};

u32 D_L17_001C9E20[20] = {
#include "data_inc/D_L17_001C9E20.inc"
};

u32 D_L17_001C9E70[20] = {
#include "data_inc/D_L17_001C9E70.inc"
};

u32 D_L17_001C9EC0[22] = {
#include "data_inc/D_L17_001C9EC0.inc"
};

char D_L17_001C9F18[107] = {
#include "data_inc/D_L17_001C9F18.inc"
};

u8 D_L17_001C9F83[5] = {0}; /* D_L17_001C9F83 */

u32 D_L17_001CB7D0[44] = {
#include "data_inc/D_L17_001CB7D0.inc"
};

char D_PAL_L17_0018F680[8] = {
#include "data_inc/D_PAL_L17_0018F680.inc"
};

u32 D_PAL_L17_001CCBD0[44] = {
#include "data_inc/D_PAL_L17_001CCBD0.inc"
};
