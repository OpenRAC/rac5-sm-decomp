/* Effect duration is checked against the object timer. */
u32 survival_bot_effect_settings[8] = {
#include "data_inc/D_L04_00222540.inc"
};

/* Emitter setup checks the enable byte after normalising its direction. */
LinkedEmitterSettings survival_bot_emitter_setup[1] = {
#include "data_inc/D_L04_00222560.inc"
};

/* Track setup uses the segment count and texture scale. */
SurvivalBeamSettings survival_bot_track_setup[1] = {
#include "data_inc/D_L04_00222578.inc"
};

/* Added to the vertical coordinate of the target. */
f32 survival_bot_target_height_offset[1] = {
#include "data_inc/D_L04_002419D0.inc"
};
