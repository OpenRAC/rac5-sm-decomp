/* The loader takes this byte count for the vignette texture. */
u32 VignetteTexture_Size[1] = {
#include "data_inc/D_01EF1044.inc"
};

/* The vignette pass loads this texture on demand and selects it. */
u32 g_VignetteHandle[1] = {
#include "data_inc/D_01EF1048.inc"
};

/* Passed to the bloom pass with the intensity. */
u8 g_RENDEREFFECT_BLOOM_bFullScreen[1] = {0}; /* D_01EF1056 */

/* Grid points inside this radius receive no edge fade. */
f32 g_RENDEREFFECT_SWIRLY_InnerRadius[1] = {
#include "data_inc/D_01EF105C.inc"
};

/* Scales the distance beyond the inner radius to give edge opacity. */
f32 g_RENDEREFFECT_SWIRLY_InvFalloff[1] = {
#include "data_inc/D_01EF1060.inc"
};

/* Extends each side of the blur grid by this distance. */
f32 swirly_grid_margin[1] = {
#include "data_inc/D_01EF1064.inc"
};

/* Scales the horizontal displacement from the sine table. */
f32 swirly_x_amplitude[1] = {
#include "data_inc/D_01EF1068.inc"
};

/* Scales the vertical displacement from the sine table. */
f32 swirly_y_amplitude[1] = {
#include "data_inc/D_01EF106C.inc"
};

/* Scales the phase of the horizontal wave indexed by column. */
f32 swirly_x_column_phase_rate[1] = {
#include "data_inc/D_01EF1070.inc"
};

/* Advances the horizontal wave phase per column. */
f32 swirly_x_column_step[1] = {
#include "data_inc/D_01EF1074.inc"
};

/* Scales the phase of the horizontal wave indexed by row. */
f32 swirly_x_row_phase_rate[1] = {
#include "data_inc/D_01EF1078.inc"
};

/* Advances the horizontal wave phase per row. */
f32 swirly_x_row_step[1] = {
#include "data_inc/D_01EF107C.inc"
};

/* Scales the phase of the vertical wave indexed by row. */
f32 swirly_y_row_phase_rate[1] = {
#include "data_inc/D_01EF1080.inc"
};

/* Advances the vertical wave phase per row. */
f32 swirly_y_row_step[1] = {
#include "data_inc/D_01EF1084.inc"
};

/* Scales the phase of the vertical wave indexed by column. */
f32 swirly_y_column_phase_rate[1] = {
#include "data_inc/D_01EF1088.inc"
};

/* Advances the vertical wave phase per column. */
f32 swirly_y_column_step[1] = {
#include "data_inc/D_01EF108C.inc"
};

/* Scales grid distance before conversion to a clamped byte. */
f32 swirly_distance_scale[1] = {
#include "data_inc/D_01EF1090.inc"
};

/* Prevents rebuilding the sine and distance tables. */
u8 swirly_tables_ready[1] = {0}; /* D_01EF1094 */

/* Bloom passes this packed color to the blur step. */
u32 bloomColorVal[1] = {
#include "data_inc/D_01EF10A4.inc"
};

/* The final textured rectangle uses this composite color. */
u32 bloomCompositeColor[1] = {
#include "data_inc/D_01EF10A8.inc"
};

/* Gates the entire bloom pass. */
u8 g_bDoBloom[1] = {
#include "data_inc/D_01EF10B8.inc"
};

/* Bloom supplies this alpha when combining smaller targets. */
u32 g_UpscaleAlpha[1] = {
#include "data_inc/D_01EF10BC.inc"
};

/* Selects the bloom display branch. */
u8 g_bShowBloom[1] = {
#include "data_inc/D_01EF10CC.inc"
};

/* The leading flag controls texture flushing during bloom. */
u8 g_bBloomDoTexFlush[7] = {
#include "data_inc/D_01EF10CD.inc"
};

/* The high dynamic range pass fills a rectangle with this color. */
u32 g_HDR_SubColor[1] = {
#include "data_inc/D_01EF10D4.inc"
};

/* The high dynamic range pass uses this color for blur. */
u32 g_HDR_AccumColor[1] = {
#include "data_inc/D_01EF10D8.inc"
};

/* The high dynamic range pass supplies this alpha for upsampling. */
u32 g_HDR_UpscaleAlpha[1] = {
#include "data_inc/D_01EF10DC.inc"
};

/* The leading flag selects the buffer display branch. */
u8 g_HDR_showbuf[8] = {
#include "data_inc/D_01EF10E0.inc"
};

/* The edge blur pass checks this switch before the active flag. */
u8 swirly_enabled[1] = {
#include "data_inc/D_01EF10E8.inc"
};

/* Horizontal grid displacement carried into the next column calculation. */
f32 swirly_x_offset[1] = {
#include "data_inc/D_01EF10EC.inc"
};

/* Vertical grid displacement carried into the next row phase calculation. */
f32 swirly_y_offset[1] = {
#include "data_inc/D_01EF10F0.inc"
};

/* Cleared after generating the initial film noise strands. */
u8 film_noise_init_pending[1] = {
#include "data_inc/D_01EF10F4.inc"
};

/* The vignette pass supplies this address to the texture loader. */
u8 VignetteTexture_Data[12] = {
#include "data_inc/D_01EF1100.inc"
};
