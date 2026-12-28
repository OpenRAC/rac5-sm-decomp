/* Goal playback uses the first word with the voice slot. */
u32 D_L04_00221E44[2] = {
#include "data_inc/D_L04_00221E44.inc"
};

/* Texture scale for the first scrolling layer. */
TossScale microbot_goal_first_scale[1] = {
#include "data_inc/D_L04_0023D7B8.inc"
};

/* Second layer scale continues into the adjacent block. */
char microbot_goal_second_scale[5] = {
#include "data_inc/D_L04_0023D7C0.inc"
};

/* Texture scale for the third scrolling layer. */
TossScale microbot_goal_third_scale[1] = {
#include "data_inc/D_L04_0023D7C8.inc"
};
