/* Dropship update plays this resolved sound. */
SoundPointer dreamtime_dropship_sound[1] = {0}; /* D_L07_0021B9D0 */

/* Class key selects the entry used by the breakable object. */
u32 dreamtime_breakable_kinds[10] = {
#include "data_inc/D_L07_0021B9E8.inc"
};

/* Enables the input check during arrival. */
u8 dropship_arrival_enabled[1] = {0}; /* D_L07_0021BA10 */

/* Arrival sequence copies this point into its state. */
Vec4 dropship_arrival_point[1] = {
#include "data_inc/D_L07_00234B50.inc"
};

/* Spring used to steer the forward vector during arrival. */
TurnSpring dropship_forward_spring[1] = {
#include "data_inc/D_L07_00234BD0.inc"
};
