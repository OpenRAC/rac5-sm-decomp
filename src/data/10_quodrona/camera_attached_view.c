/* Receives a clamped distance adjustment plus a base shift. */
u32 attached_view_shift[2] = {
#include "data_inc/D_L10_00211804.inc"
};

/* Orientation used to place the attached camera. */
ViewBasis attached_view_basis[1] = {
#include "data_inc/D_L10_0022E020.inc"
};

/* Second endpoint of the distance blend. */
Vec3 attached_view_far_offset[1] = {
#include "data_inc/D_L10_0022E0A0.inc"
};

/* First endpoint of the distance blend. */
Vec3 attached_view_near_offset[1] = {
#include "data_inc/D_L10_0022E0B0.inc"
};

/* Used to compute the attached view position. */
Vec3 attached_view_local_offset[1] = {
#include "data_inc/D_L10_0022E0C0.inc"
};

/* Controls pitch and pitch speed. */
ViewSpring attached_view_pitch_spring[1] = {
#include "data_inc/D_L10_0022E0D0.inc"
};
