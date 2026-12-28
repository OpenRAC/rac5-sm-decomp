/* Played when the bomb has no active voice. */
u32 acid_bomb_voice_sound[1] = {0}; /* D_L01_002070D4 */

/* Splash radius selected by upgrade state. */
f32 acid_upgrade_splash_radii[2] = {
#include "data_inc/D_L01_0021AE90.inc"
};

/* Splash radius indexed by weapon level. */
f32 acid_level_splash_radii[8] = {
#include "data_inc/D_L01_0021AE98.inc"
};

/* Bomb color by upgrade state. */
u32 acid_bomb_colors[2] = {
#include "data_inc/D_L01_0021AEC8.inc"
};
