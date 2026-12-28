/* Controller initialization sets this flag and shutdown clears it. */
u32 pad_initialized[1] = {0}; /* D_01EFAF38 */

/* Enables controller version and transfer failure messages. */
s32 pad_diagnostics[1] = {
#include "data_inc/D_01EFAF3C.inc"
};

/* Installed by the controller callback setter and read on transfer. */
u32 pad_dma_callback[1] = {0}; /* D_01EFAF40 */

/* Controller updates copy the leading state into the suspend field. */
PadSuspendData pad_suspend_flag[1] = {
#include "data_inc/D_01EFAF44.inc"
};
