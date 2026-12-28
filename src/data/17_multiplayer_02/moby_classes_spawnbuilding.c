/* Played at the exploding building. */
MpSoundRef spawn_building_explosion_sound[1] = {0}; /* D_L17_001B1814 */

/* Announced when the blue building explodes. */
char blue_generator_message[20] = {
#include "data_inc/D_L17_001C9638.inc"
};

/* Announced when the red building explodes. */
char red_generator_message[19] = {
#include "data_inc/D_L17_001C9650.inc"
};

/* Debris kinds emitted for the first building variant. */
u8 spawn_building_first_debris[8] = {
#include "data_inc/D_L17_001C96D0.inc"
};

/* Debris kinds emitted for the other building variant. */
u8 spawn_building_other_debris[136] = {
#include "data_inc/D_L17_001C96D8.inc"
};
