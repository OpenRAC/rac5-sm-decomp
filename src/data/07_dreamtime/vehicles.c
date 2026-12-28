/* Dropship update plays this resolved sound. */
DataAddress dreamtime_dropship_sound[1] = {0}; /* D_L07_0021B9D0 */

/* State change increments this counter and later tests thresholds. */
s32 dropship_state_count[1] = {
#include "data_inc/D_L07_0021B9D8.inc"
};

/* Initial health also used to test the half health threshold. */
f32 dropship_initial_health[1] = {
#include "data_inc/D_L07_0021B9DC.inc"
};

/* Dropship activation sets the particle color. */
u32 dropship_particle_color[1] = {
#include "data_inc/D_L07_0021B9E0.inc"
};

/* Dropship activation sets the end color of the motion. */
u32 dropship_end_color[1] = {
#include "data_inc/D_L07_0021B9E4.inc"
};

/* Enables the input check during arrival. */
u8 dropship_arrival_enabled[1] = {0}; /* D_L07_0021BA10 */

/* Dropship activation tests the leading byte. */
u8 dropship_activation_flag[19] = {
#include "data_inc/D_L07_0021BA11.inc"
};

/* Laser update reads the packed flags patched at setup. */
u32 dreamtime_laser_flags[1] = {
#include "data_inc/D_L07_0021BA2C.inc"
};

/* First emitter used for a laser burst. */
DataAddress dreamtime_laser_emitter_a[1] = {
#include "data_inc/D_L07_0021BA30.inc"
};

/* Packed word used to create the first laser emitter. */
u32 dreamtime_laser_texture_a[1] = {
#include "data_inc/D_L07_0021BA34.inc"
};

EffectGradientKey dreamtime_laser_keys_a[4] = {
#include "data_inc/D_L07_0021BA38.inc"
};

GradientCurve dreamtime_laser_curve_a[1] = {
#include "data_inc/D_L07_0021BAC8.inc"
};

/* Second emitter used for a laser burst. */
DataAddress dreamtime_laser_emitter_b[1] = {
#include "data_inc/D_L07_0021BAE8.inc"
};

/* Packed word used to create the second laser emitter. */
u32 dreamtime_laser_texture_b[1] = {
#include "data_inc/D_L07_0021BAEC.inc"
};

ShortGradientKeys dreamtime_laser_keys_b[1] = {
#include "data_inc/D_L07_0021BAF0.inc"
};

GradientCurve dreamtime_laser_curve_b[1] = {
#include "data_inc/D_L07_0021BB60.inc"
};

/* Motion settings passed with the laser burst. */
u32 dreamtime_laser_motion[4] = {
#include "data_inc/D_L07_0021BB80.inc"
};

/* Tiny car update plays this sound. */
DataAddress dreamtime_tiny_car_sound[1] = {0}; /* D_L07_0021D0A4 */

/* Five normalized directions used to throw pieces. */
PieceDirections riot_car_piece_directions[1] = {
#include "data_inc/D_L07_0021D810.inc"
};

/* Five successive object keys paired with throw directions. */
s32 riot_car_piece_keys[6] = {
#include "data_inc/D_L07_0021D858.inc"
};

/* Stored in each piece after the throw starts. */
u32 riot_car_piece_motion[6] = {
#include "data_inc/D_L07_0021D870.inc"
};

/* Random launch ranges for the five pieces. */
DebrisLaunch riot_car_piece_launch[1] = {
#include "data_inc/D_L07_0021D888.inc"
};

/* First of two sound pointers used by the riot car. */
u32 riot_car_sounds_start[1] = {0}; /* D_L07_0021D8A0 */

/* Jump table of a switch in DropshipC_Update. */
u32 switch_dropship_c_update[9] = {
#include "data_inc/D_L07_002349E0.inc"
};

u32 D_L07_00234A04[3] = {0}; /* D_L07_00234A04 */

/* Jump table of a switch in SetDropshipState. */
u32 switch_set_dropship_state[9] = {
#include "data_inc/D_L07_00234A10.inc"
};

u32 D_L07_00234A34[1] = {0}; /* D_L07_00234A34 */

/* Selector chooses the joint for the attachment transform. */
s32 dropship_attachment_joints[2] = {
#include "data_inc/D_L07_00234AC8.inc"
};

/* Arrival sequence copies this point into its state. */
Vec4 dropship_arrival_point[1] = {
#include "data_inc/D_L07_00234B50.inc"
};

/* Passed to channel setup during dropship activation. */
u32 dropship_channel_settings[8] = {
#include "data_inc/D_L07_00234B90.inc"
};

/* Spring used to steer the forward vector during arrival. */
MotionSpring dropship_forward_spring[1] = {
#include "data_inc/D_L07_00234BD0.inc"
};

u32 D_L07_00234BDC[1] = {0}; /* D_L07_00234BDC */

/* Jump table of a switch in update. */
u32 switch_update_flying_car[5] = {
#include "data_inc/D_L07_002368F0.inc"
};

u32 D_L07_00236904[1] = {0}; /* D_L07_00236904 */

u32 D_L07_00239E54[1] = {0}; /* D_L07_00239E54 */

/* State change copies the position into the car transform. */
VectorSlot tiny_car_start_position[1] = {
#include "data_inc/D_L07_00239E58.inc"
};

/* Car update selects an effect kind by index. */
f32 tiny_car_effect_kinds[2] = {
#include "data_inc/D_L07_00239E88.inc"
};

/* First emitter parameter for each car effect. */
f32 tiny_car_emitter_first[2] = {
#include "data_inc/D_L07_00239E90.inc"
};

/* Lower endpoint used to compute the midpoint and half range. */
f32 tiny_car_emitter_min[2] = {
#include "data_inc/D_L07_00239E98.inc"
};

/* Upper endpoint used to compute the midpoint and half range. */
f32 tiny_car_emitter_max[2] = {
#include "data_inc/D_L07_00239EA0.inc"
};

/* First pair supplies the last parameter of each car emitter. */
u32 tiny_car_emitter_fourth[32] = {
#include "data_inc/D_L07_00239EA8.inc"
};

u8 D_L07_0023C7ED[3] = {0}; /* D_L07_0023C7ED */

/* Spring for turning the car toward a direction. */
MotionSpring riot_car_turn_spring[1] = {
#include "data_inc/D_L07_0023C7F0.inc"
};

u32 D_L07_0023C7FC[1] = {0}; /* D_L07_0023C7FC */

/* Horizontal spring for drift toward the point ahead. */
MotionSpring riot_car_drift_spring[1] = {
#include "data_inc/D_L07_0023C800.inc"
};

u32 D_L07_0023C80C[1] = {0}; /* D_L07_0023C80C */

/* Spring that aligns the car with the leader. */
MotionSpring riot_car_leader_spring[1] = {
#include "data_inc/D_L07_0023C810.inc"
};

u32 D_L07_0023C81C[1] = {0}; /* D_L07_0023C81C */

/* Right and forward offsets for each mirrored attachment. */
HorizontalDistances riot_car_attachment_offsets[4] = {
#include "data_inc/D_L07_0023C820.inc"
};

/* Shared settings for drifting effects moving downward. */
DriftSettings riot_car_drift_settings[1] = {
#include "data_inc/D_L07_0023C840.inc"
};

/* First starting point for a downward effect. */
VectorSlot riot_car_drift_origin_a[1] = {
#include "data_inc/D_L07_0023C860.inc"
};

/* Second starting point for a downward effect. */
PositionBlock riot_car_drift_origin_b[1] = {
#include "data_inc/D_L07_0023C870.inc"
};
