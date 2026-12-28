/* Contact response emits dust through this handle. */
s32 metalis_contact_dust_handle[1] = {
#include "data_inc/D_L04_00221FFC.inc"
};

/* First word supplies the preset played on contact. */
u32 D_L04_00222000[5] = {
#include "data_inc/D_L04_00222000.inc"
};

/* Contact response sets the burst table to this address. */
u32 D_L04_0023E420[40] = {
#include "data_inc/D_L04_0023E420.inc"
};
