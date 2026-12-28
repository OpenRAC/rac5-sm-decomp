/* Prevents repeated remote call initialization. */
s32 sif_rpc_initialized[1] = {0}; /* D_01EFEF54 */

/* Semaphore name used when binding a remote service. */
char sif_bind_sema_name[14] = {
#include "data_inc/D_01F277A0.inc"
};

/* Semaphore name used when calling a remote service. */
char sif_call_sema_name[14] = {
#include "data_inc/D_01F277B0.inc"
};
