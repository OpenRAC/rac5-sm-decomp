/* Four floats used as the disc range for beam emission. */
SquaredDiscRange laser_tracer_disc[1] = {
#include "data_inc/D_L01_002081A8.inc"
};

/* Settings copied during trail setup. */
u32 laser_tracer_trail_settings[104] = {
#include "data_inc/D_L01_002083F0.inc"
};

/* Bone index used to build the tracer aim pose. */
u8 laser_tracer_aim_bone[1] = {
#include "data_inc/D_L01_0020DE88.inc"
};

/* Second activation sample also used as a vector. */
Vec3 laser_tracer_second_sample[1] = {
#include "data_inc/D_L01_00222948.inc"
};

/* Components passed separately when building the view frame. */
PaddedDirection laser_tracer_frame_components[1] = {
#include "data_inc/D_L01_00222958.inc"
};

/* First sample for tracer activation. */
WeaponSample laser_tracer_first_sample[1] = {
#include "data_inc/D_L01_00222968.inc"
};

/* Transformed to locate the beam endpoint. */
PaddedDirection laser_tracer_end_offset[1] = {
#include "data_inc/D_L01_00222978.inc"
};

/* Transformed relative to the back frame for the beam origin. */
PaddedDirection laser_tracer_origin_offset[1] = {
#include "data_inc/D_L01_00222A00.inc"
};

/* Basis used to adjust the tracer aim pose. */
BasisRows laser_tracer_aim_basis[1] = {
#include "data_inc/D_L01_00222AB0.inc"
};
