/* Break effect plays the sound referenced by the first word. */
u32 D_L01_002085A4[] = {
#include "data_inc/D_L01_002085A4.inc"
};

/* Object creation key for each debris piece. */
s32 torso_debris_keys[5] = {
#include "data_inc/D_L06_00210098.inc"
};

/* Launch ranges for thrown debris pieces. */
ThrowRanges torso_debris_launch[1] = {
#include "data_inc/D_L06_002100C8.inc"
};

/* Joint used to place each new debris piece. */
s32 torso_debris_joints[5] = {
#include "data_inc/D_L06_002100E0.inc"
};
