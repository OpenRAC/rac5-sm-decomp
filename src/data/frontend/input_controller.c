/* Suppresses the pending controller callback. */
u8 controller_callback_blocked[1] = {0}; /* D_FE_0002AD20 */

/* First word holds the callback address for a port and slot. */
u32 controller_port_callback[7] = {
#include "data_inc/D_FE_0002AD24.inc"
};
