/* Skin choice for each player column. */
u32 mp_selected_skins[2] = {0}; /* D_L16_001BC908 */

/* Signed animation time remaining for each player column. */
f32 mp_column_timers[2] = {0}; /* D_L16_001BC910 */

/* Duration of a skin change in either direction. */
f32 mp_column_slide_duration[1] = {
#include "data_inc/D_L16_001BC9A0.inc"
};

/* Text bounds selected by column. */
s32 mp_column_regions[2] = {
#include "data_inc/D_L16_001BC9B8.inc"
};
