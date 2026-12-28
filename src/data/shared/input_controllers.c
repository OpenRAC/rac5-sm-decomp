/* Address used to access controller input and port state. */
u32 controller_state_address[1] = {
#include "data_inc/D_L01_001F625C.inc"
};

/* Suppresses the controller loss callback */
u8 pad_lost_callback_disabled[1] = {0}; /* D_L01_001F6260 */

/* First word holds the callback for a lost controller */
u32 pad_lost_callback[2] = {
#include "data_inc/D_L01_001F6264.inc"
};
