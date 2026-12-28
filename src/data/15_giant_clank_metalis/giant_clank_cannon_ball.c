/* Sound index selects pitch ranges and volume. */
GiantClankSound giant_clank_sounds[3] = {
#include "data_inc/D_L15_0015D5C8.inc"
};

/* Model reference used by cannon ball initialization. */
u32 giant_clank_cannon_ball_model[12] = {
#include "data_inc/D_L15_0016FF20.inc"
};

/* Flyer state callbacks and their count. */
GiantStateList giant_clank_flyer_states[1] = {
#include "data_inc/D_L15_0016FF50.inc"
};
