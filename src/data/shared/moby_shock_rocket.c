/* Local muzzle point also passed to the sound routine. */
LocalPointSlot shock_rocket_muzzle[1] = {
#include "data_inc/D_L01_00226C68.inc"
};

/* Local directions rotated for each shot. */
Vec3 shock_rocket_directions[4] = {
#include "data_inc/D_L01_00226C78.inc"
};

/* Direction indices by volley size and shot. */
RocketDirectionRow shock_rocket_patterns[4] = {
#include "data_inc/D_L01_00226CA8.inc"
};

/* Settings for the rocket target search. */
u32 shock_rocket_aim_settings[10] = {
#include "data_inc/D_L01_00226CB8.inc"
};

/* Sound data passed with the local muzzle point. */
u32 shock_rocket_sound_data[34] = {
#include "data_inc/D_L01_00226CE0.inc"
};
