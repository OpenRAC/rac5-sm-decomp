/* Sound checked during the reload countdown. */
u32 ryno_reload_sound[2] = {
#include "data_inc/D_L01_00208BF4.inc"
};

/* Local launch positions indexed by pattern and shot. */
RynoShotPattern ryno_shot_patterns[2] = {
#include "data_inc/D_L01_00225FD8.inc"
};

/* Color arguments for the firing flashes. */
u32 ryno_flash_colors[4] = {
#include "data_inc/D_L01_00226080.inc"
};

/* Local point transformed to position the muzzle. */
LocalPointSlot ryno_muzzle[1] = {
#include "data_inc/D_L01_00226090.inc"
};

/* Shot count and target limit by level. */
u32 ryno_shot_counts[2] = {
#include "data_inc/D_L01_002260A0.inc"
};

/* Settings passed to the target search with the muzzle position. */
u32 ryno_target_settings[40] = {
#include "data_inc/D_L01_002260C0.inc"
};
