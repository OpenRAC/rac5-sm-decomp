/* First byte blocks the mine update when set. */
u8 race_mine_update_disabled[12] = {
#include "data_inc/D_L22_001660CC.inc"
};

/* Set on activation and used to find racers by index. */
MpObjectRef skyboard_race_controller[1] = {0}; /* D_L22_001668A4 */
