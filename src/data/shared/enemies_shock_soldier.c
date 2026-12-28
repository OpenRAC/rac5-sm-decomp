/* Controls the chance and appearance of sparks along bones. */
BoneSparkSettings actor_bone_spark_settings[1] = {
#include "data_inc/D_L01_0020F360.inc"
};

/* Path settings used to advance toward the goal. */
PathMotion shock_soldier_path[1] = {
#include "data_inc/D_L07_0023D5D8.inc"
};

/* Effect shape passed with the reference vector. */
u32 shock_soldier_effect_shape[72] = {
#include "data_inc/D_L07_0023FE30.inc"
};

/* Used for movement checks during the soldier update. */
f32 shock_soldier_motion_settings[3] = {
#include "data_inc/D_L09_0020F660.inc"
};

/* Passed with both heading components to the turn routine. */
f32 shock_soldier_heading_settings[9] = {
#include "data_inc/D_L09_0020F66C.inc"
};
