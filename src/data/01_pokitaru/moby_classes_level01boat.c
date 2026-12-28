/* Components scale the attachment axes on the boat. */
PaddedDirection boat_attachment_scales[1] = {
#include "data_inc/D_L01_00222D30.inc"
};

/* Smooths boat speed toward the requested speed. */
SwingSpring boat_speed_spring[1] = {
#include "data_inc/D_L01_00222D40.inc"
};

/* The leading spring controls boat turning. */
u32 D_L01_00222D50[34] = {
#include "data_inc/D_L01_00222D50.inc"
};
