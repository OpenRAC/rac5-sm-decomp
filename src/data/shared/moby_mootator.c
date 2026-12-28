/* Particle system used for both beam trails. */
u32 mootator_trail_system[1] = {0}; /* D_L01_00208784 */

/* Effect handle passed with particle position and velocity. */
u32 D_L01_00208788[1] = {0}; /* D_L01_00208788 */

/* Shared argument following the width of each beam trail. */
u32 D_L01_0020878C[1] = {
#include "data_inc/D_L01_0020878C.inc"
};

/* Handle passed with both trail records. */
s32 mootator_trail_handle[1] = {0}; /* D_L01_00208790 */

/* Packed word passed with the normalized direction. */
u32 mootator_effect_key[1] = {
#include "data_inc/D_L01_00208794.inc"
};

/* Sound pointer used during weapon update. */
u32 mootator_sound[1] = {0}; /* D_L01_002087A0 */
