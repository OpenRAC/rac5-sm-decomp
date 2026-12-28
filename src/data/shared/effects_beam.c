/* Ribbon processing saves a segment index in the leading word. */
u32 ribbon_segment_index[3] = {
#include "data_inc/D_L01_001F4A64.inc"
};

/* Leading kind byte of the source passed to beam setup. */
char D_L01_002076D8[2] = {
#include "data_inc/D_L01_002076D8.inc"
};

/* Beam length times the leading float determines the segment count. */
u32 paired_beam_settings[7] = {
#include "data_inc/D_L01_00208D18.inc"
};

/* Effect handle shared by the two beam components. */
s32 D_L01_00208D38[1] = {
#include "data_inc/D_L01_00208D38.inc"
};

/* Parameters used to advance the crab. */
f32 crab_advance_settings[12] = {
#include "data_inc/D_L01_0021E9C8.inc"
};

/* The electric ball particle setup takes the leading parameters. */
u32 D_L01_00220690[] = {
#include "data_inc/D_L01_00220690.inc"
};
