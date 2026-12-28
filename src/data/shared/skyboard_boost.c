/* First byte enables an additional update for active pickups. */
u8 boost_active_update_enabled[16] = {
#include "data_inc/D_L22_00166438.inc"
};

/* Enables a short burst during each cycle below the level limit. */
u8 boost_burst_enabled[1] = {0}; /* D_L22_0016645A */

/* Enables the effect at the start of each cycle. */
u8 boost_periodic_effect_enabled[1] = {0}; /* D_L22_0016645B */

/* First word passed to the periodic boost effect. */
s32 boost_periodic_effect_arg[11] = {
#include "data_inc/D_L22_00166460.inc"
};
