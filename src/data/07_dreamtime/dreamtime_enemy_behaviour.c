/* State change increments this counter and later tests thresholds. */
s32 dropship_state_count[1] = {
#include "data_inc/D_L07_0021B9D8.inc"
};

/* Initial health also used to test the half health threshold. */
f32 dropship_initial_health[1] = {
#include "data_inc/D_L07_0021B9DC.inc"
};

/* Dropship activation tests the leading byte. */
u8 dropship_activation_flag[19] = {
#include "data_inc/D_L07_0021BA11.inc"
};

/* Beam attack starts this effect on the cargo. */
u32 dreamtime_cargo_effect[2] = {
#include "data_inc/D_L07_00234BB0.inc"
};

/* Beam attack compares the timer with the leading float. */
f32 dreamtime_beam_delay[6] = {
#include "data_inc/D_L07_00234BB8.inc"
};
