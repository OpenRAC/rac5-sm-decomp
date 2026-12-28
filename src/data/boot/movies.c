/* Set at frame start and cleared at frame end. */
u8 g_bInFrame[1] = {0}; /* D_01EF5714 */

/* Graphics setup offsets this format index before passing it to display setup. */
s32 g_videoFormat[1] = {
#include "data_inc/D_01EF571C.inc"
};

/* Video initialization passes this heap address to the input output processor. */
s32 bink_iop_addr[1] = {0}; /* D_01EF6A74 */

/* The sound system setter calls this factory with the driver. */
u32 bink_sound_factory[1] = {0}; /* D_01EFAF78 */

/* Movie opening calls this function for selected audio tracks. */
u32 bink_open_sound[1] = {0}; /* D_01EFAF7C */

/* Successful sound opens increment this count which limits driver changes. */
s32 bink_open_sound_count[1] = {0}; /* D_01EFAF80 */

/* Movie operations suspend and resume file callbacks through this handler. */
s32 bink_io_handler[1] = {0}; /* D_01EFAF84 */

/* Movie opening registers sound callbacks with this handler. */
s32 bink_sound_handler[1] = {0}; /* D_01EFAF88 */

/* Movie opening consumes this optional playback rate. */
s32 bink_rate_override[1] = {
#include "data_inc/D_01EFAF8C.inc"
};

/* Movie opening consumes this optional buffer size. */
s32 bink_io_size_override[1] = {
#include "data_inc/D_01EFAF90.inc"
};

/* Movie opening consumes this optional simulation setting. */
s32 bink_simulate_override[1] = {
#include "data_inc/D_01EFAF94.inc"
};

/* Selects how many requested audio track identifiers to match. */
u32 bink_track_count[1] = {
#include "data_inc/D_01EFAF98.inc"
};

u32 D_01EFAF9C[1] = {0}; /* D_01EFAF9C */

/* Movie opening compares requested identifiers with the available tracks. */
s32 bink_track_ids[8] = {0}; /* D_01EFAFA0 */

/* Movie opening consumes and clears the leading file open callback. */
BinkIoOverride bink_io_override[1] = {0}; /* D_01EFAFC0 */

/* The bit reader selects a code table by stream index. */
ByteAddress bink_code_tables[16] = {
#include "data_inc/D_01EFAFE0.inc"
};

/* Luma samples index this conversion table. */
IntegerAddress ytable[1] = {0}; /* D_01EFB040 */

/* The packed pixel loop indexes this table by blue contribution plus luma. */
IntegerAddress clamp_r[1] = {0}; /* D_01EFB044 */

/* The packed pixel loop indexes this table by green contribution plus luma. */
IntegerAddress clamp_g[1] = {0}; /* D_01EFB048 */

/* The packed pixel loop indexes this table by red contribution plus luma. */
IntegerAddress clamp_b[1] = {0}; /* D_01EFB04C */

/* A luma sample selects a row indexed by channel contributions. */
YuvRowPointer clamp_ytable[1] = {0}; /* D_01EFB050 */

/* Conversion setup allocates this clamp table and cleanup frees it. */
IntegerAddress clamptable[1] = {0}; /* D_01EFB054 */

u32 D_01EFB058[2] = {0}; /* D_01EFB058 */

/* Blitting advances destination and input plane pointers in the leading state. */
YuvBlitState S[1] = {0}; /* D_01EFB060 */

/* Each row maps chroma samples to a channel contribution. */
s32 YUVTables[1024] = {0}; /* D_01EFB0A0 */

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

/* Head of the linked list of open sound tracks. */
u32 bink_sound_list[1] = {0}; /* D_01EFC1D0 */

u32 D_01EFC1D4[1] = {0}; /* D_01EFC1D4 */

/* Run lengths in groups of eight coefficients indexed by the run code. */
u8 bink_audio_run_lengths[16] = {
#include "data_inc/D_01EFC1D8.inc"
};

/* Band boundaries compared with half the sample rate. */
u32 bink_audio_band_frequencies[25] = {
#include "data_inc/D_01EFC1E8.inc"
};

u32 D_01EFC24C[1] = {0}; /* D_01EFC24C */

/* Band scales indexed by the code read from the audio stream. */
f32 bink_audio_band_scales[256] = {
#include "data_inc/D_01EFC250.inc"
};

/* Audio decoding indexes powers of two here and file operations address controls inside the same range. */
AudioScaleAndFileControls bink_audio_scales_and_file_controls[1] = {
#include "data_inc/D_01EFC650.inc"
};

/* Longest code length in bits for each video code table. */
u8 bink_code_lengths[16] = {
#include "data_inc/D_01F21D98.inc"
};

/* Repeat count indexed by the block repeat symbol. */
u8 bink_block_repeat_counts[4] = {
#include "data_inc/D_01F21DA8.inc"
};

u32 D_01F21DAC[1] = {0}; /* D_01F21DAC */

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

u32 D_01F21E50[4] = {0}; /* D_01F21E50 */

/* Pixel order for each video block pattern. */
u8 patterns[1024] = {
#include "data_inc/D_01F23B40.inc"
};

u32 D_01F23F40[8] = {0}; /* D_01F23F40 */

/* Quality selects a row of integer scales for the inverse transform. */
u32 bink_idct_quality_tables[1032] = {
#include "data_inc/D_01F23F60.inc"
};

/* One scale per coefficient in each motion block quantizer. */
s32 bink_motion_scales[1024] = {
#include "data_inc/D_01F24F80.inc"
};
