/* Number of registered entries scanned during model preparation */
u32 model_registry_count[1] = {0}; /* D_L01_001F6240 */

/* First asset entry in a range walked by the resolver. */
u32 D_L01_0021A820[1] = {
#include "data_inc/D_L01_0021A820.inc"
};

/* The leading count determines the end of the asset entry range. */
u32 D_L01_0021ACF8[62] = {
#include "data_inc/D_L01_0021ACF8.inc"
};

/* First word sets the number of asset records to visit. */
u32 mp_asset_record_count[62] = {
#include "data_inc/D_L16_001D07D0.inc"
};
