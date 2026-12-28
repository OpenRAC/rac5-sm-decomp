/* Converted to the turn timer when computing a turn angle. */
u32 hero_turn_duration[1] = {
#include "data_inc/D_L01_001F4790.inc"
};

/* Turn angle converted from degrees to radians. */
f32 held_turn_degrees[1] = {
#include "data_inc/D_L01_001F4794.inc"
};

/* Sets the offset length between the held object and the grip. */
f32 held_grip_distance[1] = {
#include "data_inc/D_L01_001F4798.inc"
};

/* Elapsed time divided by this duration gives turn progress. */
f32 held_turn_duration[1] = {
#include "data_inc/D_L01_001F479C.inc"
};

/* The leading float sets an elapsed time threshold during the turn. */
FloatSettingBlock D_L01_001F47A0[1] = {
#include "data_inc/D_L01_001F47A0.inc"
};

/* The mode update copies this value to player height. */
f32 D_L01_001F4994[1] = {
#include "data_inc/D_L01_001F4994.inc"
};

/* The animation selector reads three consecutive ranges starting here. */
MovementAnimationRange mode_motion_ranges[1] = {
#include "data_inc/D_L01_001F4998.inc"
};

/* The first speed in this range applies before blending finishes. */
MovementAnimationRange mode_blend_range[1] = {
#include "data_inc/D_L01_001F49B4.inc"
};

/* The first speed in this range applies after blending finishes. */
MovementAnimationRange mode_full_range[1] = {
#include "data_inc/D_L01_001F49D0.inc"
};
