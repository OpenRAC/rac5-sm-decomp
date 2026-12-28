/* Cached class used to walk the statue areas. */
ResourceSlot dreamtime_statue_class[1] = {0}; /* D_L07_0021D094 */

/* Falling statue tracks playback in its sound slot. */
SoundPointer falling_statue_sound[1] = {0}; /* D_L07_0021D098 */

/* Weights applied to the forward or side axis to form the target. */
f32 falling_statue_axis_weights[4] = {
#include "data_inc/D_L07_00239B70.inc"
};

/* Three rows of weights sampled during the fall. */
CurveRow falling_statue_curves[3] = {
#include "data_inc/D_L07_00239B80.inc"
};
