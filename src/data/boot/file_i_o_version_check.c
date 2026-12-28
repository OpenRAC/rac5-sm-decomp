/* Built in signature compared with file and module service replies. */
u8 iop_builtin_signature[4] = {
#include "data_inc/D_01EFEF3C.inc"
};

/* Alternate signature pointer for file server version checks. */
u32 fs_alternate_signature[1] = {
#include "data_inc/D_01EFEFF0.inc"
};
