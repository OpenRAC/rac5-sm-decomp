/* Pickup code uses the leading word as a sound reference. */
u32 D_L01_00208E70[] = {
#include "data_inc/D_L01_00208E70.inc"
};

/* Text displayed when a titanium bolt is collected. */
char titanium_bolt_message[22] = {
#include "data_inc/D_L01_00228610.inc"
};

/* Local point transformed by the bolt matrix. */
Vec4 titanium_bolt_local_point[1] = {
#include "data_inc/D_L01_002286B8.inc"
};

/* First swing parameter by index. */
f32 titanium_bolt_swing_first[2] = {
#include "data_inc/D_L01_002286C8.inc"
};

/* Color selected by the bolt effect index. */
s32 titanium_bolt_colors[2] = {
#include "data_inc/D_L01_002286D0.inc"
};

/* Second swing parameter by index. */
f32 titanium_bolt_swing_second[2] = {
#include "data_inc/D_L01_002286D8.inc"
};

/* Third swing parameter by index. */
f32 titanium_bolt_swing_third[2] = {
#include "data_inc/D_L01_002286E0.inc"
};

/* Fourth swing parameter by index. */
f32 titanium_bolt_swing_fourth[2] = {
#include "data_inc/D_L01_002286E8.inc"
};
