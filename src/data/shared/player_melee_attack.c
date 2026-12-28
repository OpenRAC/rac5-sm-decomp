/* Passed with the direction when computing a melee point. */
u32 D_L01_00216D00[272] = {
#include "data_inc/D_L01_00216D00.inc"
};

/* Copied as a four component vector during effect initialization. */
Vec4 shared_homogeneous_origin[1] = {
#include "data_inc/D_L01_00217E68.inc"
};

/* Points selected by index during a melee strike. */
Vec3 melee_points[8] = {
#include "data_inc/D_L01_0022A0A0.inc"
};

/* Speed, spread, gravity and lift for the melee arc. */
MeleeArc melee_arc_settings[1] = {
#include "data_inc/D_L01_0022A160.inc"
};

/* Template used by melee and thrown wrench effects. */
u32 wrench_effect_template[] = {
#include "data_inc/D_L01_0022A208.inc"
};
