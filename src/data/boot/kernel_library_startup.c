/* Address derived from the positions of two system call handlers. */
u32 kernel_syscall_table[1] = {0}; /* D_01EFF000 */

/* System calls installed while locating the kernel call table. */
KernelCallEntry kernel_probe_calls[2] = {
#include "data_inc/D_01EFF008.inc"
};
