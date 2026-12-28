/* First byte of the positional sound pointer. */
u8 explosive_bee_sound[1] = {0}; /* D_L01_002077E4 */

/* Default trail style for the bee. */
u32 bee_trail_normal[10] = {
#include "data_inc/D_L01_002077F0.inc"
};

/* Trail style selected for the upgraded bee. */
u32 bee_trail_upgraded[10] = {
#include "data_inc/D_L01_00207818.inc"
};

/* Bee update passes this trail style in state six. */
u32 D_L01_00207840[10] = {
#include "data_inc/D_L01_00207840.inc"
};

/* Bee update selects this trail style after the target check. */
u32 D_L01_00207868[10] = {
#include "data_inc/D_L01_00207868.inc"
};

/* Added to speed for the distance check by level. */
f32 explosive_bee_distance_offsets[8] = {
#include "data_inc/D_L01_00220E30.inc"
};

/* Scale limit selected by bee level. */
f32 explosive_bee_scale_limits[8] = {
#include "data_inc/D_L01_00220E50.inc"
};
