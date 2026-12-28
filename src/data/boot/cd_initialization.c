/* Controls whether the normal command client needs binding. */
s32 cd_ncmd_bind_state[1] = {
#include "data_inc/D_01EFC73C.inc"
};

/* Marks the disc library as initialized. */
s32 _sceCd_CdInit_ON[1] = {0}; /* D_01EFC744 */

/* Reset alongside the command handler state during disc initialization. */
s32 D_01EFC74C[1] = {
#include "data_inc/D_01EFC74C.inc"
};

/* Controls binding of the disc ready client. */
s32 cd_ready_bind_state[1] = {
#include "data_inc/D_01EFC750.inc"
};

/* Controls binding of the special command client. */
s32 cd_scmd_bind_state[1] = {
#include "data_inc/D_01EFC754.inc"
};

/* Reset at startup and cleared on the initialization reply path. */
s32 cd_init_client_state[1] = {
#include "data_inc/D_01EFC758.inc"
};

/* Counter incremented by disc initialization and printed with the result. */
s32 cd_init_count[1] = {0}; /* D_01EFC75C */

/* Reports the initialization result and count. */
char cd_init_result_format[32] = {
#include "data_inc/D_01F264B8.inc"
};

/* Printed before disc callback shutdown. */
char cd_shutdown_message[14] = {
#include "data_inc/D_01F264D8.inc"
};
