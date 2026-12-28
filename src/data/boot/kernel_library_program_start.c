/* System call installed while copying program arguments. */
KernelCallEntry exec_argument_call[1] = {
#include "data_inc/D_01EFF7E0.inc"
};

/* Pointer to the staging area for the program path and arguments. */
u32 _kExecArg[1] = {0}; /* D_01F00338 */
