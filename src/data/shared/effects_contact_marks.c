/* Contact effect registration saves its group handle here. */
u32 D_L01_0020910C[1] = {
#include "data_inc/D_L01_0020910C.inc"
};

/* Start and range limits for the first contact curve. */
GradientLimits contact_mark_limits[1] = {
#include "data_inc/D_L01_00209188.inc"
};

/* The range helper squares the first two floats and stores the scaled difference. */
u32 D_L01_002091A8[] = {
#include "data_inc/D_L01_002091A8.inc"
};

/* Effect group used with the object and its contact. */
u32 D_L01_002091C4[1] = {
#include "data_inc/D_L01_002091C4.inc"
};

/* Start and range limits for the alternate contact curve. */
GradientLimits alternate_contact_mark_limits[1] = {
#include "data_inc/D_L01_00209238.inc"
};

/* The range helper squares the first two floats and stores the scaled difference. */
u32 D_L01_00209258[] = {
#include "data_inc/D_L01_00209258.inc"
};

/* Group handle returned during contact mark registration. */
u32 D_L01_002092A0[1] = {
#include "data_inc/D_L01_002092A0.inc"
};

/* Start and range limits for the shared contact curve. */
GradientLimits shared_contact_limits[1] = {
#include "data_inc/D_L01_00209318.inc"
};

/* Squared range shared by contact marks and ray decals. */
SquaredDiscRange shared_contact_range[1] = {
#include "data_inc/D_L01_00209338.inc"
};

/* Start and range limits for the mark effect curve. */
GradientLimits mark_effect_limits[1] = {
#include "data_inc/D_L01_00209610.inc"
};

/* The range helper squares the first two floats and stores the scaled difference. */
SquaredDiscRange mark_effect_range[1] = {
#include "data_inc/D_L01_00209630.inc"
};

/* Mark group created if its handle is unset. */
u32 D_L01_00209644[] = {
#include "data_inc/D_L01_00209644.inc"
};
