/* Icon identifiers drawn on the unlock page. */
MatchIconList mp_unlock_page_icons[1] = {
#include "data_inc/D_L16_001B92B8.inc"
};

/* Unlock icons and drawing regions ending at an empty icon. */
MatchUnlockSlot mp_unlock_slots[9] = {
#include "data_inc/D_L16_001BC9D0.inc"
};

/* Selection and colour state shared by settings and unlock input. */
u32 mp_settings_menu[8] = {
#include "data_inc/D_L16_001BCEA0.inc"
};

/* First word selects an icon in the two rows of options. */
u32 mp_option_cursor[4] = {
#include "data_inc/D_L16_001BCF48.inc"
};
