/* Multiplied by the selected health scale when Mungo activates. */
f32 mungo_base_health[1] = {
#include "data_inc/D_L03_002216DC.inc"
};

/* Copied to boss health and used to compute its reciprocal. */
f32 mungo_starting_health[1] = {
#include "data_inc/D_L03_002216E0.inc"
};

/* Copied to base health on conditional activation. */
f32 mungo_base_health_override[1] = {
#include "data_inc/D_L03_002216E4.inc"
};

/* Selects a health scale and probably counts attempts. */
u32 mungo_health_scale_counter[1] = {0}; /* D_L03_002216EC */

/* Activation hashes a string and saves the result for a later lookup. */
u32 mungo_lookup_key[1] = {0}; /* D_L03_002216F0 */

/* Hashed for the first argument when spawning both sides. */
char mungo_spawn_first_name[11] = {
#include "data_inc/D_L03_0023F308.inc"
};

/* Hashed for the second argument when spawning both sides. */
char mungo_spawn_second_name[6] = {
#include "data_inc/D_L03_0023F318.inc"
};

/* Activation hashes this string into the saved lookup key. */
char mungo_key_name[15] = {
#include "data_inc/D_L03_0023F320.inc"
};

/* Mungo update passes this string with a signed code and mask. */
char D_L03_0023F330[12] = {
#include "data_inc/D_L03_0023F330.inc"
};

/* Initial contact vector copied during the boss update. */
Vec4 mungo_contact_initial[1] = {
#include "data_inc/D_L03_0023F340.inc"
};

/* Side selects the vector supplied to turning and facing tests. */
Vec4 mungo_side_directions[2] = {
#include "data_inc/D_L03_0023F7A8.inc"
};

/* Health multiplier selected by the boss controller. */
f32 mungo_health_scales[4] = {
#include "data_inc/D_L03_0023F7C8.inc"
};

/* Count controls the trail loop and speed is sampled between the bounds. */
MungoBurst mungo_trail_burst[1] = {
#include "data_inc/D_L03_0023F840.inc"
};

/* Passed with the boss mover to the movement test. */
f32 mungo_movement_settings[3] = {
#include "data_inc/D_L03_0023F8A0.inc"
};

/* Turn parameters used with an explicit forward vector. */
f32 mungo_forward_turn_settings[12] = {
#include "data_inc/D_L03_0023F8AC.inc"
};

/* Turn parameters used when testing alignment. */
f32 mungo_turn_settings[9] = {
#include "data_inc/D_L03_0023F8DC.inc"
};
