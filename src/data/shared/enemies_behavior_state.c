/* Enemy updates pass the leading float as a movement step. */
u32 enemy_movement_step[122] = {
#include "data_inc/D_L01_0020D840.inc"
};

/* Advance state passes these settings to the path step. */
u32 ram_advance_path[12] = {
#include "data_inc/D_L08_00271678.inc"
};
