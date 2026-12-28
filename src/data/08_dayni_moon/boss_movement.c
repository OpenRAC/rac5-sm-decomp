/* Dash update measures facing with these turn settings. */
f32 luna_dash_turn[4] = {
#include "data_inc/D_L08_0026F778.inc"
};

/* Smooths the turn toward the player. */
TurnSpring luna_orbit_turn_spring[1] = {
#include "data_inc/D_L08_0026F830.inc"
};

/* Smooths the orbit radius using the drift rate. */
TurnSpring luna_orbit_radius_spring[1] = {
#include "data_inc/D_L08_0026F840.inc"
};
