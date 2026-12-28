/* The bit reader selects a code table by stream index. */
BinkCodeTable bink_code_tables[16] = {
#include "data_inc/D_01EFAFE0.inc"
};

/* Longest code length in bits for each video code table. */
u8 bink_code_lengths[16] = {
#include "data_inc/D_01F21D98.inc"
};

/* Repeat count indexed by the block repeat symbol. */
u8 bink_block_repeat_counts[4] = {
#include "data_inc/D_01F21DA8.inc"
};

/* Masks selecting the second color for four pixels. */
u32 bink_second_color_masks[16] = {
#include "data_inc/D_01F21DB0.inc"
};

/* Masks selecting the first color for four pixels. */
u32 bink_first_color_masks[16] = {
#include "data_inc/D_01F21DF0.inc"
};

/* Masks selecting the second color for pixel pairs. */
u32 bink_second_pair_masks[4] = {
#include "data_inc/D_01F21E30.inc"
};

/* Masks selecting the first color for pixel pairs. */
u32 bink_first_pair_masks[4] = {
#include "data_inc/D_01F21E40.inc"
};

/* Pixel order for each video block pattern. */
BinkPattern patterns[16] = {
#include "data_inc/D_01F23B40.inc"
};

/* One scale per coefficient in each motion block quantizer. */
BinkQuantizer bink_motion_scales[16] = {
#include "data_inc/D_01F24F80.inc"
};
