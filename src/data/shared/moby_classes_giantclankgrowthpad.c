/* Lookup result used when emitting from the growth pad. */
s32 growth_pad_emission_handle[1] = {
#include "data_inc/D_L04_002211FC.inc"
};

/* Position follows the pad with an upward offset before emission. */
GrowthPadEmitter growth_pad_emitter[1] = {
#include "data_inc/D_L04_00221200.inc"
};

/* Initialised during setup and attached to the emission source. */
u32 growth_pad_emission_style[14] = {
#include "data_inc/D_L04_00221218.inc"
};

/* Configuration selects the text identifier to look up. */
s32 growth_pad_text_ids[3] = {
#include "data_inc/D_L04_00221250.inc"
};
