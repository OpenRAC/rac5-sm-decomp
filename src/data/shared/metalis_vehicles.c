/* Local box extents tested against the contact point and radius. */
VehicleBoxExtents metalis_carrier_hit_test[1] = {
#include "data_inc/D_L04_00239968.inc"
};

/* Third float gives the delay converted to ticks at the release rate. */
PairedParticleSettings metalis_carrier_effect_settings[1] = {
#include "data_inc/D_L04_00239970.inc"
};

/* Link initialisation tests an enable byte after normalising the direction. */
u32 D_L04_00239990[36] = {
#include "data_inc/D_L04_00239990.inc"
};

/* Local box extents tested against the contact point and radius. */
VehicleBoxExtents metalis_pickup_hit_test[1] = {
#include "data_inc/D_L04_00239AA0.inc"
};

/* Delay converted to ticks for the pickup timer. */
PairedParticleSettings metalis_pickup_effect_settings[1] = {
#include "data_inc/D_L04_00239AA8.inc"
};

/* Link initialisation tests an enable byte after normalising the direction. */
u32 D_L04_00239AC8[40] = {
#include "data_inc/D_L04_00239AC8.inc"
};
