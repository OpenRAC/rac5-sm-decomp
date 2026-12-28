/* First byte of the handle passed with shot size. */
u8 spitfire_trail_prefix[1] = {0}; /* D_L01_00208D5C */

/* Angle and size ranges and colors for the shot particle fan. */
ParticleFanSettings spitfire_trail_settings[1] = {
#include "data_inc/D_L01_00208D60.inc"
};
