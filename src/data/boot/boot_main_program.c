/* First word gives the loading image size. */
u8 cdloading_gim_size[13] = {
#include "data_inc/D_01EDD004.inc"
};

/* First byte keeps the main loop running until shutdown. */
u8 g_MainThreadOn[15] = {
#include "data_inc/D_01EDD011.inc"
};

/* Start of the loading image passed with its full size. */
u8 cdloading_gim[12] = {
#include "data_inc/D_01EDD020.inc"
};
