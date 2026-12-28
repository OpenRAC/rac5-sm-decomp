/* Callback address read by the remote sound command routine. */
u32 sd_remote_callback[1] = {0}; /* D_01EFE3D8 */

/* Starts with the global pointer restored for remote sound callbacks. */
u32 sd_remote_callback_context[5] = {
#include "data_inc/D_01EFE3DC.inc"
};

/* Current handler for the first transfer interrupt, returned when replaced. */
s32 _sce_sdr_transIntr0Hdr[1] = {0}; /* D_01EFE3F0 */

/* Current handler for the second transfer interrupt, returned when replaced. */
s32 _sce_sdr_transIntr1Hdr[1] = {0}; /* D_01EFE3F4 */

/* Handler for the sound processor interrupt. */
s32 _sce_sdr_spu2IntrHdr[1] = {0}; /* D_01EFE3F8 */

/* Argument saved for the first transfer interrupt handler. */
s32 _sce_sdr_transIntr0Arg[1] = {0}; /* D_01EFE3FC */

/* Argument saved for the second transfer interrupt handler. */
s32 _sce_sdr_transIntr1Arg[1] = {0}; /* D_01EFE400 */

/* Argument saved for the sound processor interrupt handler. */
s32 _sce_sdr_spu2IntrArg[1] = {0}; /* D_01EFE404 */

/* Global pointer saved for the first transfer interrupt handler. */
u32 _sce_sdr_transIntr0Gp[1] = {0}; /* D_01EFE408 */

/* Global pointer saved for the second transfer interrupt handler. */
u32 _sce_sdr_transIntr1Gp[1] = {0}; /* D_01EFE40C */

/* Starts with the global pointer for the sound processor interrupt handler. */
u32 _sce_sdr_spu2IntrGp[6] = {
#include "data_inc/D_01EFE410.inc"
};
