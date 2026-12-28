/* Set at frame start and cleared at frame end. */
u8 g_bInFrame[1] = {0}; /* D_01EF5714 */

/* The swap routine uses the front dimensions for screen placement. */
BootRenderTarget gRT_FrontBuffer[1] = {
#include "data_inc/D_01EF69E0.inc"
};

/* Frame effects sample the leading render target and temporarily change its height. */
BackBufferData gRT_BackBuffer[1] = {
#include "data_inc/D_01EF69F8.inc"
};
