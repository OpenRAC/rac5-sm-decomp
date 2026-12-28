/* Icon identifier shown in the gadget slot */
u32 gadget_panel_icon[2] = {0}; /* D_L01_001FC7D8 */

/* First number in the gadget count text */
u32 gadget_count_first[2] = {0}; /* D_L01_001FC7E8 */

/* Second number which must be positive to show the count */
s32 gadget_count_second[2] = {0}; /* D_L01_001FC7F0 */

/* Fade state for each gadget panel */
HudFadeSlot gadget_panel_slots[2] = {
#include "data_inc/D_L01_001FC830.inc"
};

/* Fill fraction advanced toward full by the fade step */
f32 gadget_panel_fill[2] = {0}; /* D_L01_001FC8A0 */

/* Second ratio used when drawing the gadget bar */
f32 gadget_panel_ratio[2] = {
#include "data_inc/D_L01_001FC8A8.inc"
};

/* Selects the gadget bar display state */
s32 gadget_bar_state[2] = {0}; /* D_L01_001FC8B0 */

/* Formats a pair of counts on the gadget panel. */
char gadget_slot_count_format[6] = {
#include "data_inc/D_L01_00212168.inc"
};
