/* Turn settings used to test alignment before the dash. */
f32 luna_dash_alignment[4] = {
#include "data_inc/D_L08_0026F788.inc"
};

/* Smooths the speed toward the dash target. */
TurnSpring luna_dash_speed_spring[1] = {
#include "data_inc/D_L08_0026F7A8.inc"
};

/* Damage selected by difficulty when the dash hits. */
f32 luna_dash_damage[2] = {
#include "data_inc/D_L08_0026F7B8.inc"
};

/* Lower corner for the dash containment test. */
Vec3 luna_dash_box_low[1] = {
#include "data_inc/D_L08_0026F7C0.inc"
};

/* Upper corner for the dash containment test. */
Vec3 luna_dash_box_high[1] = {
#include "data_inc/D_L08_0026F7D0.inc"
};
