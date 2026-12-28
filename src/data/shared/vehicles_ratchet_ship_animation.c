/* Scales the up vector added to the ship position. */
f32 ship_vertical_offset[1] = {
#include "data_inc/D_L01_00208AB4.inc"
};

/* Joint count for the first ship parts. */
u32 ship_first_joint_count[1] = {
#include "data_inc/D_L01_00208AB8.inc"
};

/* Storage passed to the first ship parts. */
u32 ship_first_joint_storage[36] = {
#include "data_inc/D_L01_00208AC0.inc"
};

/* Joint count for the remaining ship parts. */
u32 ship_last_joint_count[1] = {
#include "data_inc/D_L01_00208B50.inc"
};

/* Storage passed to the remaining ship parts. */
u32 ship_last_joint_storage[] = {
#include "data_inc/D_L01_00208B58.inc"
};
