/* First part of the kernel extension copied during translation buffer setup. */
u8 tlb_extension_start[64] = {
#include "data_inc/D_01EFFFC0.inc"
};

/* Starts with the system call entries used by translation buffer setup. */
TlbCallStorage tlb_call_storage[1] = {
#include "data_inc/D_01F00340.inc"
};
