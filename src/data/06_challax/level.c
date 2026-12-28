char D_L06_001DE080[8] = {
#include "data_inc/D_L06_001DE080.inc"
};

u32 D_L06_001F6844[1] = {0}; /* D_L06_001F6844 */

u32 D_L06_001F76CC[1] = {0}; /* D_L06_001F76CC */

/* Map cutscene plays this resolved sound. */
DataAddress challax_map_sound[1] = {0}; /* D_L06_001F773C */

/* Saves the type callback for later restoration. */
u32 challax_saved_callback[1] = {0}; /* D_L06_001F7750 */

/* State changes set or clear the owner pointer at the start. */
u32 challax_callback_owner[8] = {
#include "data_inc/D_L06_001F7754.inc"
};

u32 D_L06_001F7B84[1] = {0}; /* D_L06_001F7B84 */

/* Returned after writing the negated horizontal direction. */
HorizontalPositionSettings challax_negated_position_settings[1] = {
#include "data_inc/D_L06_001F7B88.inc"
};

/* Trigger activation starts the idle voice. */
DataAddress sentry_trigger_idle_sound[1] = {0}; /* D_L06_001F7BD4 */

/* Trigger activation uses the first pointer for the alert voice. */
u32 sentry_trigger_alert_sound[5] = {
#include "data_inc/D_L06_001F7BD8.inc"
};

/* Weapon pickup plays the sound referenced at the start. */
u32 challax_weapon_pickup_sound[2] = {
#include "data_inc/D_L06_001F7E6C.inc"
};

u32 D_L06_001FA20C[1] = {
#include "data_inc/D_L06_001FA20C.inc"
};

u32 D_L06_001FA210[58] = {
#include "data_inc/D_L06_001FA210.inc"
};

/* Controller chooses a timer by matching the difficulty. */
DifficultyTimers challax_controller_timers[1] = {
#include "data_inc/D_L06_002110A8.inc"
};

u16 D_L06_00211922[3] = {0}; /* D_L06_00211922 */

/* Map cutscene interpolates toward the position at the start. */
VectorBlock challax_map_target[1] = {
#include "data_inc/D_L06_00211928.inc"
};

u32 D_L06_00211A6C[1] = {0}; /* D_L06_00211A6C */

/* Jump table of a switch in SetCallbackOwnerState. */
u32 switch_set_callback_owner_state[7] = {
#include "data_inc/D_L06_00211A70.inc"
};

u32 D_L06_00211A8C[1] = {0}; /* D_L06_00211A8C */

/* Debris burst chooses randomly among six entries. */
s32 challax_debris_choices[6] = {
#include "data_inc/D_L06_00211C08.inc"
};

char D_L06_00211CB8[128] = {
#include "data_inc/D_L06_00211CB8.inc"
};

u8 D_L06_00211DF3[125] = {
#include "data_inc/D_L06_00211DF3.inc"
};

char D_L06_00211FD8[128] = {
#include "data_inc/D_L06_00211FD8.inc"
};

char D_L06_00212418[128] = {
#include "data_inc/D_L06_00212418.inc"
};

char D_L06_00212510[120] = {
#include "data_inc/D_L06_00212510.inc"
};

u8 D_L06_00212B93[133] = {
#include "data_inc/D_L06_00212B93.inc"
};

u16 D_L06_0021306A[63] = {
#include "data_inc/D_L06_0021306A.inc"
};

u16 D_L06_00214686[61] = {
#include "data_inc/D_L06_00214686.inc"
};

char D_L06_00216530[120] = {
#include "data_inc/D_L06_00216530.inc"
};

/* Pickup activation matches an identifier to a weapon and its dimensions. */
PickupPreset challax_pickup_presets[5] = {
#include "data_inc/D_L06_00216C88.inc"
};

/* Pickup update converts each value to a color. */
f32 challax_pickup_color_inputs[2] = {
#include "data_inc/D_L06_00216CD8.inc"
};

/* First emitter parameter for each pickup effect. */
f32 pickup_emitter_first[2] = {
#include "data_inc/D_L06_00216CE0.inc"
};

/* Lower endpoint used to compute the midpoint and half range. */
f32 pickup_emitter_min[2] = {
#include "data_inc/D_L06_00216CE8.inc"
};

/* Upper endpoint used to compute the midpoint and half range. */
f32 pickup_emitter_max[2] = {
#include "data_inc/D_L06_00216CF0.inc"
};

/* First pair supplies the last parameter of each pickup emitter. */
u32 pickup_emitter_fourth[32] = {
#include "data_inc/D_L06_00216CF8.inc"
};

char D_PAL_L06_001DF600[8] = {
#include "data_inc/D_PAL_L06_001DF600.inc"
};
