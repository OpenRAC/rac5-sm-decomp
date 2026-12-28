/* Initialized before use in the bolt flash call. */
u32 bolt_flash_settings[4] = {
#include "data_inc/D_L01_002073B8.inc"
};

/* Initialized before use in the bolt trail call. */
u32 bolt_trail_settings[13] = {
#include "data_inc/D_L01_002073C8.inc"
};

/* Advances through the bolt list and wraps at its count. */
s32 bolt_update_cursor[2] = {
#include "data_inc/D_L01_002073FC.inc"
};

/* Passed with the direction when starting a bolt fall. */
u32 bolt_fall_settings[4] = {
#include "data_inc/D_L01_0021D380.inc"
};
