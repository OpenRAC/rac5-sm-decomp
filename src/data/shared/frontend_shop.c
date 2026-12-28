/* Switches input from the item list to the purchase question. */
s32 item_set_confirming[1] = {0}; /* D_L01_00202C54 */

/* Counts updates between fading out and replacing the current item. */
u32 item_set_transition_ticks[1] = {0}; /* D_L01_00202C58 */

/* Triggers the item request when the transition counter reaches it. */
u32 item_set_load_tick[1] = {
#include "data_inc/D_L01_00202C5C.inc"
};

/* Passed to both fade helpers. */
f32 item_set_fade_step[1] = {
#include "data_inc/D_L01_00202C94.inc"
};

/* Input rotates the preview and wraps the angle in radians. */
f32 shop_preview_angle[1] = {0}; /* D_L01_00202C98 */

/* Selects the opening and closing transitions of the shop panel. */
s32 vendor_panel_state[1] = {0}; /* D_L01_00203488 */

/* Set and cleared during shop updates. */
u8 D_L01_00203499[1] = {0}; /* D_L01_00203499 */

/* Ramps between the endpoints during shop transitions. */
f32 vendor_transition_fraction[1] = {0}; /* D_L01_0020349C */

/* Holds the formatted text supplied to the vendor prompt. */
char vendor_prompt_text[256] = {0}; /* D_L01_002034A8 */

/* Horizontal sprite position also used to set the clipping edge. */
f32 vendor_sprite_x[1] = {0}; /* D_L01_002045AC */

/* Set when building the panel and checked before purchase. */
u8 weapon_mod_available[1] = {0}; /* D_L01_002045E8 */

/* Set and cleared by mod shop handlers. */
u8 D_L01_002045E9[1] = {0}; /* D_L01_002045E9 */

/* Set by the panel builder and tested with availability. */
u8 D_L01_002045EA[1] = {0}; /* D_L01_002045EA */

/* Holds the formatted prompt for the selected item. */
char weapon_mod_prompt_text[256] = {0}; /* D_L01_002045F8 */

/* Allocation passed to the mod panel builder. */
u32 weapon_mod_panel_storage[1] = {0}; /* D_L01_002046F8 */

/* Stores the confirmed selection for the request handler. */
s32 weapon_mod_choice[1] = {0}; /* D_L01_002046FC */

/* Formats a value from the selected shop row. */
char shop_row_value_format[3] = {
#include "data_inc/D_L01_00214200.inc"
};

/* Formats a localized shop label. */
char shop_label_format[4] = {
#include "data_inc/D_L01_00214208.inc"
};

/* The selected shop row supplies the purchase price. */
u32 D_L01_00214210[62] = {
#include "data_inc/D_L01_00214210.inc"
};

/* Passed on opening the mod shop. */
char mod_shop_stream_name[24] = {
#include "data_inc/D_L01_00214508.inc"
};

/* Starts with three name entries copied into the mod shop panel. */
u32 D_L01_00214520[38] = {
#include "data_inc/D_L01_00214520.inc"
};
