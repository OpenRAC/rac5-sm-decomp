/* Pending bits combined with proxy flags at activation. */
u32 clank_fan_proxy_flags[1] = {
#include "data_inc/D_L09_001F2474.inc"
};

/* Fan update starts playback and retains the voice. */
DataAddress clank_fan_sound[1] = {0}; /* D_L09_001F2484 */

/* Heart update places a point light at this position. */
LightPosition clank_heart_light_position[1] = {
#include "data_inc/D_L09_001F2498.inc"
};

/* Falling pieces use gravity and a collision probe radius. */
FallTuning clank_heart_fall_settings[1] = {
#include "data_inc/D_L09_001F24B0.inc"
};

/* Activation copies this value to the piece record. */
f32 clank_heart_piece_initial_value[1] = {
#include "data_inc/D_L09_001F24C4.inc"
};

u32 D_L09_001F24C8[2] = {0}; /* D_L09_001F24C8 */

/* Carried object event plays the sound referenced at the start. */
u32 clank_carried_sound[4] = {
#include "data_inc/D_L09_001F24D0.inc"
};

/* Pulse update supplies these settings for each ribbon. */
u32 clank_pulse_ribbon_settings[9] = {
#include "data_inc/D_L09_001F24E0.inc"
};

/* Shared handle used to initialize pulse ribbons. */
DataAddress clank_pulse_ribbon_handle[1] = {0}; /* D_L09_001F2504 */

/* Pulse activation plays the sound referenced at the start. */
u32 clank_pulse_sound[7] = {
#include "data_inc/D_L09_001F2508.inc"
};

/* Spoken help line requested by the heart update. */
char clank_heart_help_line[18] = {
#include "data_inc/D_L09_0020BF98.inc"
};

u16 D_L09_0020BFAA[3] = {0}; /* D_L09_0020BFAA */

u32 D_L09_0020C05C[1] = {0}; /* D_L09_0020C05C */

/* Heart count selects a point light size from the first four entries. */
HeartLightSizes clank_heart_light_sizes[1] = {
#include "data_inc/D_L09_0020C060.inc"
};

u16 D_L09_0020C182[3] = {0}; /* D_L09_0020C182 */

/* Distance from the leading point determines whether to push a piece away. */
VectorWithResources clank_heart_repulsion_point[1] = {
#include "data_inc/D_L09_0020C188.inc"
};
