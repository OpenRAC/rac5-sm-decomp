/* Passed during activation and again by the controller update. */
f32 outpost_controller_initial_value[1] = {
#include "data_inc/D_L05_001F769C.inc"
};

/* Supplied to the second controller transition call. */
f32 outpost_controller_update_value[1] = {
#include "data_inc/D_L05_001F76A0.inc"
};

/* Cleared after checking the camera outside the room. */
u8 outpost_room_hint_pending[1] = {
#include "data_inc/D_L05_001F76A4.inc"
};

/* Played at the actor with the stored volume and pitch. */
ResolvedSoundSlot outpost_controller_actor_sound[1] = {0}; /* D_L05_001F76A8 */

/* Started through the controller voice slot. */
ResolvedSoundSlot outpost_controller_loop_sound[1] = {0}; /* D_L05_001F76AC */

/* Controller displays this line during the timed run. */
char outpost_timer_message[15] = {
#include "data_inc/D_L05_00210750.inc"
};

/* Controller uses this line when the camera leaves the room. */
char outpost_room_hint_message[18] = {
#include "data_inc/D_L05_00210760.inc"
};
