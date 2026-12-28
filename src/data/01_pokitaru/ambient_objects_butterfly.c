/* Smooths the butterfly heading toward its direction. */
PaddedSpring butterfly_turn_spring[1] = {
#include "data_inc/D_L01_0021DF48.inc"
};

/* Smooths the flutter offset. */
PaddedSpring butterfly_flutter_spring[1] = {
#include "data_inc/D_L01_0021DF58.inc"
};

/* The leading spring smooths the butterfly rate. */
u32 D_L01_0021DF68[34] = {
#include "data_inc/D_L01_0021DF68.inc"
};
