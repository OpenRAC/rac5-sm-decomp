/* Start of the animation table indexed by state and variant. */
char ship_animation_entries[386] = {
#include "data_inc/D_L01_00225B60.inc"
};

/* Scale factors for either sign and the threshold for idle animation. */
AnimationInput metalis_animation_input[1] = {
#include "data_inc/D_L04_00244A48.inc"
};

/* Blend followed by animation indices for positive negative and idle input. */
AnimationSelection metalis_animation_selection[1] = {
#include "data_inc/D_L04_00244A54.inc"
};
