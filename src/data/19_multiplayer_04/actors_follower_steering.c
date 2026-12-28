/* Smooths the gain used to steer the follower. */
MpSpring follower_gain_spring[1] = {
#include "data_inc/D_L19_001D4670.inc"
};

/* Controls angular steering with stiffness scaled by gain. */
MpSpring follower_turn_spring[1] = {
#include "data_inc/D_L19_001D4680.inc"
};
