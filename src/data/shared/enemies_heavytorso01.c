/* Normal path settings selected when fast movement is off. */
f32 heavy_torso_path_speed[3] = {
#include "data_inc/D_L06_001F6848.inc"
};

/* Forward alignment uses the initial acceleration damping and limit. */
TurnBlock heavy_torso_forward_spring[1] = {
#include "data_inc/D_L06_001F6854.inc"
};

/* Path settings selected for fast movement. */
f32 heavy_torso_fast_path_speed[3] = {
#include "data_inc/D_L06_001F6878.inc"
};

/* Turning toward the configured direction uses the leading spring. */
DirectionBlock heavy_torso_direction_spring[1] = {
#include "data_inc/D_L06_001F6884.inc"
};

/* Color passed to the path follower. */
ColorBytes heavy_torso_path_color[1] = {
#include "data_inc/D_L06_0020FF30.inc"
};
