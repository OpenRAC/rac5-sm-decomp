/* Joint indices for the lower pair of flames. */
s32 metalis_flame_lower_joints[2] = {
#include "data_inc/D_L04_00244848.inc"
};

/* Joint indices for the optional upper pair of flames. */
s32 metalis_flame_upper_joints[2] = {
#include "data_inc/D_L04_00244850.inc"
};

/* Heat level selects the spark pair and vertical offset. */
FlameShot metalis_flame_shots[4] = {
#include "data_inc/D_L04_002448A0.inc"
};

/* Each of the first four flame rows supplies a part count. */
u32 D_L04_002448E0[86] = {
#include "data_inc/D_L04_002448E0.inc"
};
