/* Passed to the beam start routine with the segment endpoints. */
s32 menu_beam_resource[1] = {
#include "data_inc/D_L01_001F4554.inc"
};

/* Style used by the inner menu beams. */
MenuBeamStyle menu_beam_style[1] = {
#include "data_inc/D_L01_0020D580.inc"
};

/* Indexed styles used by the outer menu beams. */
MenuBeamStyle menu_beam_styles[8] = {
#include "data_inc/D_L01_0020D598.inc"
};

/* Base position for both endpoints of each menu beam. */
Vec3 menu_beam_origin[1] = {
#include "data_inc/D_L01_0020D658.inc"
};
