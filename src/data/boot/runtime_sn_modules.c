/* Module registration fills vacant entries or extends the checked record count. */
LoadedModuleRegistry SN_LOADED_RELMODS[1] = {
#include "data_inc/D_01EF7E98.inc"
};

/* Selects the notification path on module load and unload. */
s32 notify[1] = {0}; /* D_01EFAEA0 */

/* Module lookup traverses the chain from the leading pointer. */
DllListData dll_list_head[1] = {
#include "data_inc/D_01EFAEA4.inc"
};

/* Reports the loaded module and its table entry. */
char sn_dll_loaded_format[38] = {
#include "data_inc/D_01F20C38.inc"
};
