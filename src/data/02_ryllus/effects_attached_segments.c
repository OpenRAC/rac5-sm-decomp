/* Parameters passed with the launch direction. */
u32 linked_effect_launch_settings[6] = {
#include "data_inc/D_L02_0023B340.inc"
};

/* Initial vector used to build the launch direction. */
u32 linked_effect_direction[34] = {
#include "data_inc/D_L02_0023B358.inc"
};

/* Parameters passed with the direction on retirement. */
u32 attached_effect_launch_settings[6] = {
#include "data_inc/D_L02_0023B658.inc"
};

/* First vector copied and scaled when retiring the effect. */
u32 attached_effect_direction[38] = {
#include "data_inc/D_L02_0023B670.inc"
};
