/* New objects link to the previous head before replacing it. */
MpObjectRef carried_object_head[1] = {0}; /* D_L19_001BEFEC */

/* Played when returning a carried object. */
MpSoundRef carried_object_return_sound[1] = {0}; /* D_L19_001BEFF4 */

/* Played by the carried object message handler. */
MpSoundRef carried_object_message_sound[1] = {0}; /* D_L19_001BEFF8 */

/* Played when changing the carrier state. */
MpSoundSlot carried_object_state_sound[1] = {
#include "data_inc/D_L19_001BEFFC.inc"
};
