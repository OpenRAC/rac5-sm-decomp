/* Luma samples index this conversion table. */
YuvTablePointer ytable[1] = {0}; /* D_01EFB040 */

/* The packed pixel loop indexes this table by blue contribution plus luma. */
YuvTablePointer clamp_r[1] = {0}; /* D_01EFB044 */

/* The packed pixel loop indexes this table by green contribution plus luma. */
YuvTablePointer clamp_g[1] = {0}; /* D_01EFB048 */

/* The packed pixel loop indexes this table by red contribution plus luma. */
YuvTablePointer clamp_b[1] = {0}; /* D_01EFB04C */

/* A luma sample selects a row indexed by channel contributions. */
YuvRowPointer clamp_ytable[1] = {0}; /* D_01EFB050 */

/* Conversion setup allocates this clamp table and cleanup frees it. */
YuvTablePointer clamptable[1] = {0}; /* D_01EFB054 */

/* Blitting advances destination and input plane pointers in the leading state. */
YuvBlitState S[1] = {0}; /* D_01EFB060 */

/* Each row maps chroma samples to a channel contribution. */
YuvChromaRow YUVTables[4] = {0}; /* D_01EFB0A0 */

/* Clamp generation uses separate input and output shifts for each channel. */
YuvChannelShift RGBshift[6] = {0}; /* D_01EFC0A0 */

/* Tracks whether the chroma table pairs have been exchanged. */
s32 yuv_chroma_swapped[1] = {0}; /* D_01EFC0D0 */

/* A change triggers rebuilding the packed channel tables. */
s32 yuv_color_key[1] = {
#include "data_inc/D_01EFC0D4.inc"
};

/* A change triggers rebuilding the luma clamp tables. */
s32 yuv_luma_key[1] = {
#include "data_inc/D_01EFC0D8.inc"
};

/* Prevents rebuilding the chroma contribution tables. */
s32 yuv_tables_ready[1] = {0}; /* D_01EFC0DC */

/* Opaque full word blits pass this format to the converter. */
YuvBlitFormat yuv_format_32bpp[1] = {
#include "data_inc/D_01EFC0E0.inc"
};

/* Full word blits with alpha pass this format to the converter. */
YuvBlitFormat yuv_format_32abpp[1] = {
#include "data_inc/D_01EFC100.inc"
};

/* Opaque halfword blits pass this format to the converter. */
YuvBlitFormat yuv_format_16bpp[1] = {
#include "data_inc/D_01EFC120.inc"
};

/* Halfword blits with an alpha bit pass this format to the converter. */
YuvBlitFormat yuv_format_16a1bpp[1] = {
#include "data_inc/D_01EFC140.inc"
};
