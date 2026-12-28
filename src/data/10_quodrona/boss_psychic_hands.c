/* Raised and capped while the hands update. */
u32 psychic_hands_glow_level[8] = {
#include "data_inc/D_L10_00211940.inc"
};

/* Transformed by the hand matrix to find the hit center. */
Vec3 psychic_hand_local_point[1] = {
#include "data_inc/D_L10_0022EFB8.inc"
};

/* Damage passed to the target callback. */
f32 psychic_hand_damage[2] = {
#include "data_inc/D_L10_0022EFD0.inc"
};

/* Settings used to spawn the hand effect at the raised position. */
u32 psychic_hands_matrix_settings[8] = {
#include "data_inc/D_L10_0022EFD8.inc"
};
