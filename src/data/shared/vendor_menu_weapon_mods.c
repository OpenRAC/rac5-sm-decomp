/* Cached part used to detect selection changes. */
s32 weapon_mod_last_part[1] = {0}; /* D_L01_002045EC */

/* Checked for completion before drawing the current entry. */
f32 weapon_mod_transition_fraction[1] = {0}; /* D_L01_002045F0 */

/* Cached entry used to detect selection changes. */
u32 weapon_mod_last_entry[4] = {
#include "data_inc/D_L01_00204700.inc"
};

/* Formats the money display on the weapon mod page. */
char mod_page_money_format[6] = {
#include "data_inc/D_L01_00214500.inc"
};
