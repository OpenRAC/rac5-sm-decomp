/* Selected for playback when the player is out of water. */
ResolvedSoundSlot player_land_state_sound[1] = {0}; /* D_L01_001F45FC */

/* State entry plays this sound through the player model. */
ResolvedSoundSlot D_L01_001F4604[1] = {0}; /* D_L01_001F4604 */

/* Player state entry plays this cached sound. */
ResolvedSoundSlot D_L01_001F4618[1] = {0}; /* D_L01_001F4618 */

/* State entry copies this value before computing vertical velocity. */
f32 D_L01_001F472C[1] = {
#include "data_inc/D_L01_001F472C.inc"
};

/* Divided by squared time in the gravity calculation. */
f32 player_gravity_numerator[1] = {
#include "data_inc/D_L01_001F4730.inc"
};

/* Scales gravity after initial vertical velocity is set. */
f32 player_gravity_scale[1] = {
#include "data_inc/D_L01_001F4734.inc"
};

/* Sets the time used for vertical velocity and gravity. */
f32 player_vertical_motion_time[1] = {
#include "data_inc/D_L01_001F4738.inc"
};

/* Time argument for the state animation. */
f32 player_state_animation_time[1] = {
#include "data_inc/D_L01_001F473C.inc"
};

/* Blend argument for the state animation. */
f32 player_state_animation_blend[1] = {
#include "data_inc/D_L01_001F4740.inc"
};
