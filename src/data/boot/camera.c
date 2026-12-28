/* Points to the camera selected by index. */
McpCameraRef camera_current[1] = {
#include "data_inc/D_01EDE330.inc"
};

/* First word bounds the camera reset and update loops. */
s32 camera_initialized_count[4] = {
#include "data_inc/D_01EDE334.inc"
};

/* Camera reset restores the vertical aspect multiplier. */
f32 g_YAspectMultiplier[1] = {
#include "data_inc/D_01EF69D8.inc"
};
