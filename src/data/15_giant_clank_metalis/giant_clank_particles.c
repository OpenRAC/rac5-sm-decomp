/* Trail setup pointers indexed by ship ribbon. */
DataAddress giant_clank_ship_ribbons[3] = {
#include "data_inc/D_L15_0015C6E0.inc"
};

/* Scaled to translate the ship model. */
Vec3 giant_clank_ship_translation[1] = {
#include "data_inc/D_L15_0016FC58.inc"
};

/* Local start positions for ship trails. */
Vec3 giant_clank_ship_trail_offsets[3] = {
#include "data_inc/D_L15_0016FC98.inc"
};

/* Callback table assigned to thrown parts. */
u8 giant_clank_thrown_callbacks[40] = {
#include "data_inc/D_L15_0016FD70.inc"
};
