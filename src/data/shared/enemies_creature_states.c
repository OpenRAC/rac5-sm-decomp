/* Object pointer compared and cleared during state changes. */
u32 current_sprout_object[1] = {0}; /* D_L02_0021DE0C */

/* Upper bound applied to movement speed on a state change. */
f32 sprout_speed_limit[2] = {
#include "data_inc/D_L02_0023FCF8.inc"
};
