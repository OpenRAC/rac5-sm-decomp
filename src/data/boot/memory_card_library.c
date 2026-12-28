/* Operation code returned and cleared on memory card synchronization. */
s32 mc_pending_command[1] = {0}; /* D_01EFE2C8 */

/* Semaphore polled before issuing a memory card operation. */
s32 mc_command_sema[1] = {
#include "data_inc/D_01EFE2CC.inc"
};

/* Semaphore signalled on completion and waited on by memory card sync. */
s32 mc_sync_sema[1] = {
#include "data_inc/D_01EFE2D0.inc"
};
