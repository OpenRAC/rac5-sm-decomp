/* Smooths horizontal heading components toward the leader. */
SwingSpring scout_heading_spring[1] = {
#include "data_inc/D_L01_0021B568.inc"
};

/* First float passed by address with the movement direction. */
u32 D_L01_0022A500[] = {
#include "data_inc/D_L01_0022A500.inc"
};

/* First word caches a global sound used by the movement handler. */
u32 D_L04_00220DA0[4] = {
#include "data_inc/D_L04_00220DA0.inc"
};

/* Starting value for the random heading calculation. */
f32 metalis_heading_base[1] = {
#include "data_inc/D_L04_002396F0.inc"
};
