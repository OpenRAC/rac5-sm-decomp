/* Dispatches the match setup screen update. */
u32 mp_setup_screen_state[1] = {0}; /* D_L16_001BC584 */

/* Restores the previous setup screen state. */
u32 mp_saved_setup_state[1] = {0}; /* D_L16_001BC588 */

/* First fragment of the menu holding the current selection. */
u16 mp_setup_menu[] = {
#include "data_inc/D_L16_001BC858.inc"
};

/* Updated before drawing and queried for the setup screen colour. */
u32 mp_setup_colours[10] = {
#include "data_inc/D_L16_001BC918.inc"
};

/* Localized text passed to the setup dialog. */
MatchMessage mp_setup_prompt[1] = {0}; /* D_L16_001BC940 */

/* First word saves the setup state for a later return. */
u32 D_L16_001BC944[5] = {
#include "data_inc/D_L16_001BC944.inc"
};

/* Formats a value referenced by a statistics row. */
char mp_stat_number_format[3] = {
#include "data_inc/D_L16_001D00D8.inc"
};
