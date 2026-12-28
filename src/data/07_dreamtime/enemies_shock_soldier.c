/* Movement settings also used for turning. */
PathMotion shock_soldier_turn_path[1] = {
#include "data_inc/D_L07_0023D608.inc"
};

/* Turning settings for facing the path points. */
f32 shock_soldier_point_turn[4] = {
#include "data_inc/D_L07_0023D638.inc"
};

/* Turning uses the start and damage code indexes the second half by level. */
f32 D_L07_0023D648[8] = {
#include "data_inc/D_L07_0023D648.inc"
};
