/* Five sound keys resolved during vehicle setup. */
u32 bot_flinger_sound_hashes[5] = {
#include "data_inc/D_L01_0020DAB8.inc"
};

/* Sound resolved at initialization and played on a body state change. */
u32 bot_flinger_state_sound_a[1] = {0}; /* D_L02_0020922C */

/* Second sound played by the body state routine. */
u32 bot_flinger_state_sound_b[1] = {0}; /* D_L02_00209230 */

/* Sound started through the steering voice slot. */
u32 bot_flinger_turn_sound[1] = {0}; /* D_L02_00209234 */

/* Indexed sound handles including the firing sound. */
u32 bot_flinger_sounds[5] = {0}; /* D_L02_00209238 */

/* Start of the table of effect rows selected by object variant. */
char bot_flinger_effect_rows[2] = {
#include "data_inc/D_L02_00209250.inc"
};

/* First byte guards initialization of the sounds and effect rows. */
u8 bot_flinger_effects_initialized[22] = {
#include "data_inc/D_L02_00209580.inc"
};
