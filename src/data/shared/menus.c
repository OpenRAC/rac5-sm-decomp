/* Grid setup writes the leading float used to bound distances along both horizontal axes. */
GridDistanceSettings grid_distance_limit[1] = {
#include "data_inc/D_L01_001EF294.inc"
};

/* The selection lookup rejects the index of this empty entry. */
u32 selection_null_entry[8] = {0}; /* D_L01_001F3508 */

/* The lookup accepts nonzero selections. The last word is unidentified. */
SelectionPointers selection_pointers[1] = {
#include "data_inc/D_L01_001F3528.inc"
};

/* Number of set save bits compared with menu entry requirements. */
u32 unlocked_menu_count[1] = {0}; /* D_L01_001F3FBC */

/* Mode changes require a matching owner or an unclaimed slot. */
s32 menu_slot_owner[1] = {
#include "data_inc/D_L01_001F3FC4.inc"
};

/* The optional callback runs before setting or clearing the corresponding status bit. */
MenuCallbackSlot menu_callback_slots[15] = {
#include "data_inc/D_L01_001F4368.inc"
};

/* Rearmed after choosing an eligible slot at random. */
s32 slot_selection_countdown[1] = {0}; /* D_L01_001F4494 */

/* Passed to the beam start routine with the segment endpoints. */
s32 menu_beam_resource[1] = {
#include "data_inc/D_L01_001F4554.inc"
};

/* Passed to the effect routine on the upgrade screen. */
s32 menu_upgrade_resource[1] = {
#include "data_inc/D_L01_001F4558.inc"
};

/* Word offset advanced by the rounded allocation size */
u32 draw_buffer_word_cursor[1] = {0}; /* D_L01_001F6374 */

/* Word offset used to form a packed buffer address */
u32 packed_buffer_word_cursor[1] = {0}; /* D_L01_001F6378 */

/* Scales the camera projection for the current window */
f32 camera_window_scale[1] = {
#include "data_inc/D_L01_001F68B8.inc"
};

/* Color passed to the text renderer for pause menu items. */
u32 pause_menu_draw_color[1] = {
#include "data_inc/D_L01_001FC9F4.inc"
};

/* First byte enables drawing the menu limits. */
u8 pause_menu_draw_limits[12] = {
#include "data_inc/D_L01_001FC9F8.inc"
};

/* Flag cleared by setup and returned by the status query */
u8 menu_setup_check_pending[1] = {0}; /* D_L01_001FCA04 */

/* Enables menu mode processing */
u8 menu_mode_active[1] = {0}; /* D_L01_001FCA05 */

u16 D_L01_001FCA06[1] = {0}; /* D_L01_001FCA06 */

/* Quick selection updates this item before the menu returns control to the player. */
s32 menu_selected_item[1] = {0}; /* D_L01_001FCA08 */

/* Saved float reapplied when leaving the menu */
f32 menu_saved_voice_amplitude[1] = {
#include "data_inc/D_L01_001FCA0C.inc"
};

/* Float read during pause and restored by the menu update */
f32 pause_voice_setting[1] = {
#include "data_inc/D_L01_001FCA10.inc"
};

/* Decremented when the current mode passes the filter */
s32 pause_mode_countdown[1] = {0}; /* D_L01_001FCA14 */

/* Mode allowed to advance the pause countdown */
s32 pause_mode_filter[1] = {0}; /* D_L01_001FCA18 */

u8 menu_blink_phase[1] = {0}; /* D_L01_001FCA24 */

/* Countdown reloaded at each phase change */
u8 menu_blink_timer[1] = {0}; /* D_L01_001FCA25 */

/* Reload value for the blink timer */
u8 menu_blink_period[1] = {
#include "data_inc/D_L01_001FCA26.inc"
};

u8 D_L01_001FCA27[1] = {0}; /* D_L01_001FCA27 */

u32 D_L01_001FCA28[] = {
#include "data_inc/D_L01_001FCA28.inc"
};

u32 D_L01_001FCA2C[] = {
#include "data_inc/D_L01_001FCA2C.inc"
};

/* Animated color used by options and menu pages */
UiColorFade menu_primary_blend[1] = {
#include "data_inc/D_L01_001FCA30.inc"
};

/* Animated color used by list entries and ring slots */
MenuSecondaryBlend menu_secondary_blend[1] = {
#include "data_inc/D_L01_001FCA58.inc"
};

/* Selects the aspect restoration path */
u8 skip_menu_mode_update[1] = {0}; /* D_L01_001FCA8C */

u8 D_L01_001FCA8D[3] = {0}; /* D_L01_001FCA8D */

/* Menu countdown decremented while nonzero */
s32 menu_action_cooldown[1] = {0}; /* D_L01_001FCA90 */

u32 D_L01_001FCA94[1] = {0}; /* D_L01_001FCA94 */

/* First byte receives the low byte of the argument */
u8 D_L01_001FCA98[12] = {
#include "data_inc/D_L01_001FCA98.inc"
};

/* Stage of the cursor movement */
s32 grid_cursor_state[1] = {
#include "data_inc/D_L01_001FCAA4.inc"
};

/* Stage of the page scroll */
s32 grid_scroll_state[1] = {
#include "data_inc/D_L01_001FCAA8.inc"
};

/* Starting coordinate for the smooth cursor move */
f32 grid_cursor_start[1] = {0}; /* D_L01_001FCAAC */

/* Destination coordinate for the smooth cursor move */
f32 grid_cursor_target[1] = {0}; /* D_L01_001FCAB0 */

/* Interpolation fraction shared by cursor and scroll updates */
f32 grid_transition_fraction[1] = {0}; /* D_L01_001FCAB4 */

/* Increment applied during cursor movement */
f32 grid_cursor_step[1] = {
#include "data_inc/D_L01_001FCAB8.inc"
};

/* Step passed to the page scroll interpolator */
f32 grid_scroll_step[1] = {
#include "data_inc/D_L01_001FCABC.inc"
};

/* Interpolated vertical position of the cursor */
s32 grid_cursor_y[1] = {0}; /* D_L01_001FCAC0 */

/* Row index wrapped by vertical movement */
s32 grid_selected_row[1] = {0}; /* D_L01_001FCAC4 */

/* Visible column selected by horizontal movement */
s32 grid_selected_column[1] = {
#include "data_inc/D_L01_001FCAC8.inc"
};

/* Fraction converted to a percentage for display */
s32 grid_percentage[1] = {0}; /* D_L01_001FCACC */

/* Current page scroll coordinate */
s32 grid_scroll_position[1] = {0}; /* D_L01_001FCAD0 */

/* Coordinate saved at the start of a scroll */
s32 grid_scroll_start[1] = {0}; /* D_L01_001FCAD4 */

/* Destination coordinate for a page scroll */
s32 grid_scroll_target[1] = {0}; /* D_L01_001FCAD8 */

/* Added to the visible column to select an entry */
s32 grid_first_column[1] = {0}; /* D_L01_001FCADC */

/* Percentage used to size the selected entry bar */
s32 menu_entry_percentage[1] = {0}; /* D_L01_001FCB54 */

/* Storage passed with its capacity to menu setup */
u8 menu_item_buffer[4096] = {0}; /* D_L01_001FCB58 */

/* First pointer compared with the selected entry */
u32 menu_previous_entry[2] = {
#include "data_inc/D_L01_001FDB5C.inc"
};

/* Set when the user edits an option */
u8 options_changed[1] = {0}; /* D_L01_001FDB64 */

u8 D_L01_001FDB65[3] = {0}; /* D_L01_001FDB65 */

/* Countdown converted to seconds for the confirmation dialog */
u32 options_dialog_timer[1] = {0}; /* D_L01_001FDB68 */

MenuItem level_options_volume_0_item[1] = {
#include "data_inc/D_L01_001FDC58.inc"
};

MenuItem level_options_volume_1_item[1] = {
#include "data_inc/D_L01_001FDD40.inc"
};

MenuItem level_options_help_text_item[1] = {
#include "data_inc/D_L01_001FDE28.inc"
};

MenuItem level_options_help_voice_item[1] = {
#include "data_inc/D_L01_001FDF10.inc"
};

MenuItem level_options_widescreen_item[1] = {
#include "data_inc/D_L01_001FDFF8.inc"
};

MenuItem level_options_sound_mode_item[1] = {
#include "data_inc/D_L01_001FE0E0.inc"
};

MenuItem level_options_progressive_scan_item[1] = {
#include "data_inc/D_L01_001FE1C8.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress options_menu_pointers[8] = {
#include "data_inc/D_L01_001FE2B0.inc"
};

u32 D_L01_001FE2D0[2] = {0}; /* D_L01_001FE2D0 */

/* The options menu reads the selected entry and updates the cursor color. */
PauseMenu options_menu[1] = {
#include "data_inc/D_L01_001FE2D8.inc"
};

/* Selects the progressive display confirmation step */
u32 options_dialog_state[1] = {0}; /* D_L01_001FE380 */

/* Counter tested when an option changes */
u16 options_change_ticks[1] = {0}; /* D_L01_001FE384 */

/* Set when a page option changes */
u8 options_page_changed[1] = {0}; /* D_L01_001FE39C */

u8 D_L01_001FE39D[3] = {0}; /* D_L01_001FE39D */

/* Values selected by the current options column */
s32 options_column_values[2] = {
#include "data_inc/D_L01_001FE3A0.inc"
};

/* Each item contains the nodes drawn together for a single menu row. */
MenuItem caption_page_item_0[1] = {
#include "data_inc/D_L01_001FE3A8.inc"
};

MenuItem caption_page_item_2[1] = {
#include "data_inc/D_L01_001FE490.inc"
};

MenuItem caption_page_item_1[1] = {
#include "data_inc/D_L01_001FE578.inc"
};

MenuItem caption_page_item_4[1] = {
#include "data_inc/D_L01_001FE660.inc"
};

MenuItem caption_page_item_5[1] = {
#include "data_inc/D_L01_001FE748.inc"
};

MenuItem caption_page_item_3[1] = {
#include "data_inc/D_L01_001FE830.inc"
};

MenuItem caption_page_item_6[1] = {
#include "data_inc/D_L01_001FE918.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress caption_page_pointers[8] = {
#include "data_inc/D_L01_001FEA00.inc"
};

PauseMenu options_page[1] = {
#include "data_inc/D_L01_001FEA20.inc"
};

/* Index used to choose a column value */
s32 options_column[1] = {0}; /* D_L01_001FEAC8 */

u32 D_L01_001FEACC[1] = {0}; /* D_L01_001FEACC */

/* Label identifiers indexed by the display setting */
s32 options_row_labels[5] = {
#include "data_inc/D_L01_001FEAD0.inc"
};

/* Item list and current selection used by the input handler */
MenuInputState menu_input_state[1] = {
#include "data_inc/D_L01_001FECC8.inc"
};

InputPageStorage input_page_menu[1] = {
#include "data_inc/D_L01_001FECE8.inc"
};

/* Column index in the selection table */
s32 quick_select_column[1] = {0}; /* D_L01_001FEE58 */

/* Row index in the selection table */
s32 quick_select_row[1] = {0}; /* D_L01_001FEE5C */

/* Column saved before moving the selection */
s32 quick_select_previous_column[1] = {0}; /* D_L01_001FEE60 */

/* Row saved before moving the selection */
s32 quick_select_previous_row[1] = {0}; /* D_L01_001FEE64 */

/* Compared with the selected entry before model lookup */
s32 quick_select_excluded_entry[1] = {0}; /* D_L01_001FEE68 */

/* Toggle that prevents movement while set */
u8 quick_select_locked[1] = {0}; /* D_L01_001FEE6C */

u8 D_L01_001FEE6D[3] = {0}; /* D_L01_001FEE6D */

/* Upper bound for column wraparound */
s32 quick_select_last_column[1] = {
#include "data_inc/D_L01_001FEE70.inc"
};

/* Upper bound for row wraparound */
s32 quick_select_last_row[1] = {
#include "data_inc/D_L01_001FEE74.inc"
};

/* First animated color updated by quick select */
UiColorFade quick_select_first_blend[1] = {
#include "data_inc/D_L01_001FEE78.inc"
};

/* Second animated color updated by quick select */
UiColorFade quick_select_second_blend[1] = {
#include "data_inc/D_L01_001FEEA0.inc"
};

/* Entry identifiers indexed by row and column */
s32 quick_select_entries[8] = {
#include "data_inc/D_L01_001FEEC8.inc"
};

MenuItem first_action_menu_first_item[1] = {
#include "data_inc/D_L01_00200018.inc"
};

MenuItem first_action_menu_second_item[1] = {
#include "data_inc/D_L01_00200100.inc"
};

MenuItem first_action_menu_third_item[1] = {
#include "data_inc/D_L01_002001E8.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress first_action_menu_pointers[4] = {
#include "data_inc/D_L01_002002D0.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. The trailing bytes are unidentified. */
PauseMenuStorage first_action_menu[1] = {
#include "data_inc/D_L01_002002E0.inc"
};

/* Holds the buffer address passed to panel setup. */
DataAddress action_menu_draw_buffer[1] = {0}; /* D_L01_0020038C */

/* Caches the active entry to detect selection changes. */
u32 menu_last_marked_entry[3] = {
#include "data_inc/D_L01_00200390.inc"
};

/* Tracks the selection whose title was last refreshed. */
s32 menu_description_selection[3] = {
#include "data_inc/D_L01_002003A0.inc"
};

/* The menu toggles this entry through its enable byte. */
MenuItem toggle_menu_first_item[1] = {
#include "data_inc/D_L01_002003E0.inc"
};

/* The menu toggles this entry through its enable byte. */
MenuItem toggle_menu_second_item[1] = {
#include "data_inc/D_L01_002004C8.inc"
};

/* The menu toggles this entry through its enable byte. */
MenuItem toggle_menu_third_item[1] = {
#include "data_inc/D_L01_002005B0.inc"
};

/* The menu toggles this entry through its enable byte. */
MenuItem toggle_menu_fourth_item[1] = {
#include "data_inc/D_L01_00200698.inc"
};

/* The menu toggles this entry through its enable byte. */
MenuItem toggle_menu_fifth_item[1] = {
#include "data_inc/D_L01_00200780.inc"
};

MenuItem toggle_menu_sixth_item[1] = {
#include "data_inc/D_L01_00200868.inc"
};

MenuItem toggle_menu_seventh_item[1] = {
#include "data_inc/D_L01_00200950.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress toggle_menu_pointers[8] = {
#include "data_inc/D_L01_00200A38.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. The trailing bytes are unidentified. */
PauseMenuStorage toggle_menu[1] = {
#include "data_inc/D_L01_00200A58.inc"
};

/* Holds the buffer address used to draw queued entries. */
DataAddress pause_panel_draw_buffer[1] = {0}; /* D_L01_00200B04 */

/* Menu buttons cycle the selection between two entries. */
s32 pause_panel_page[1] = {
#include "data_inc/D_L01_00200B08.inc"
};

/* Detects changes to the entry displayed by the pause panel. */
u32 pause_panel_last_entry[2] = {
#include "data_inc/D_L01_00200B0C.inc"
};

/* Callback tested before invoking the confirmation action. */
u32 menu_confirm_condition[1] = {0}; /* D_L01_00200CCC */

/* Callback executed when the condition succeeds. */
u32 menu_confirm_action[3] = {
#include "data_inc/D_L01_00200CD0.inc"
};

/* Selects transitions in the menu frame update. */
u32 main_menu_transition_state[1] = {0}; /* D_L01_00200CE0 */

/* Tested and reset by the menu frame update. */
s32 main_menu_confirmation_state[1] = {0}; /* D_L01_00200CE8 */

/* Enables a conditional path in the menu frame update. */
u8 main_menu_pending_action[1] = {0}; /* D_L01_00200CED */

u16 D_L01_00200CEE[1] = {0}; /* D_L01_00200CEE */

MenuItem main_list_menu_first_item[1] = {
#include "data_inc/D_L01_00200CF0.inc"
};

MenuItem main_list_menu_second_item[1] = {
#include "data_inc/D_L01_00200DD8.inc"
};

MenuItem main_list_menu_third_item[1] = {
#include "data_inc/D_L01_00200EC0.inc"
};

MenuItem main_list_menu_fourth_item[1] = {
#include "data_inc/D_L01_00200FA8.inc"
};

MenuItem main_list_menu_fifth_item[1] = {
#include "data_inc/D_L01_00201090.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress main_list_menu_pointers[6] = {
#include "data_inc/D_L01_00201178.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. */
PauseMenu main_list_menu[1] = {
#include "data_inc/D_L01_00201190.inc"
};

/* Overrides the default destination once before being cleared. */
u32 main_menu_return_target[2] = {
#include "data_inc/D_L01_0020123C.inc"
};

/* A returned pointer is passed back and cleared. */
u32 race_dialog_saved_mask[2] = {
#include "data_inc/D_L01_00201244.inc"
};

/* Message pointer passed to the race dialog. */
u32 race_dialog_text[1] = {0}; /* D_L01_0020124C */

/* Option text pointer passed to the race dialog. */
u32 race_dialog_option[1] = {0}; /* D_L01_00201250 */

/* Gates the dialog call and is cleared on setup. */
s32 race_dialog_enabled[1] = {0}; /* D_L01_00201254 */

/* Index into the per player menu slots. */
u32 quick_select_player[1] = {0}; /* D_L01_00201264 */

/* Default destination by selection and direction. */
s32 quick_select_neighbors[36] = {
#include "data_inc/D_L01_00201268.inc"
};

/* Destination by selection and direction in the first alternate mode. */
s32 quick_select_mode_one_neighbors[20] = {
#include "data_inc/D_L01_002012F8.inc"
};

/* Destination by selection and direction in the second alternate mode. */
s32 quick_select_mode_two_neighbors[20] = {
#include "data_inc/D_L01_00201348.inc"
};

/* Image drawn for each entry in the first alternate mode. */
s32 quick_select_mode_one_icons[4] = {
#include "data_inc/D_L01_00201398.inc"
};

/* Text identifier for the selected entry in the first alternate mode. */
s32 quick_select_mode_one_text[4] = {
#include "data_inc/D_L01_002013A8.inc"
};

/* Image drawn for each entry in the second alternate mode. */
s32 quick_select_mode_two_icons[4] = {
#include "data_inc/D_L01_002013B8.inc"
};

/* Text identifier for the selected entry in the second alternate mode. */
s32 quick_select_mode_two_text[4] = {
#include "data_inc/D_L01_002013C8.inc"
};

/* Each player has pages with an item list and a selected entry. */
QuickSelectPage quick_select_pages[8] = {
#include "data_inc/D_L01_002013D8.inc"
};

/* Each player slot ends with a pointer to the active quick select page. */
QuickSelectSlot quick_select_slots[2] = {
#include "data_inc/D_L01_00201518.inc"
};

/* Quick select drawing checks the visibility byte for the current player. */
u8 quick_select_visible[2] = {0}; /* D_L01_002015F0 */

/* Tested on an alternate quick select input path. */
u8 quick_select_mask_override[1] = {
#include "data_inc/D_L01_002015F2.inc"
};

u8 D_L01_002015F3[5] = {0}; /* D_L01_002015F3 */

/* Per player flag set and consumed by quick select input. */
u8 quick_select_player_flags[12] = {
#include "data_inc/D_L01_002015F8.inc"
};

MenuItem alternate_action_menu_first_item[1] = {
#include "data_inc/D_L01_002016F0.inc"
};

MenuItem alternate_action_menu_second_item[1] = {
#include "data_inc/D_L01_002017D8.inc"
};

MenuItem alternate_action_menu_third_item[1] = {
#include "data_inc/D_L01_002018C0.inc"
};

MenuItem alternate_action_menu_fourth_item[1] = {
#include "data_inc/D_L01_002019A8.inc"
};

MenuItem alternate_action_menu_fifth_item[1] = {
#include "data_inc/D_L01_00201A90.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress alternate_action_menu_pointers[6] = {
#include "data_inc/D_L01_00201B78.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. The trailing bytes are unidentified. */
PauseMenuStorage alternate_action_menu[1] = {
#include "data_inc/D_L01_00201B90.inc"
};

/* Supplies the buffer for menu setup. */
u8 armor_menu_draw_buffer[4096] = {0}; /* D_L01_00201C48 */

/* Caches the current item across a transition. */
u32 item_set_current_entry[1] = {0}; /* D_L01_00202C50 */

/* Switches input from the item list to the purchase question. */
s32 item_set_confirming[1] = {0}; /* D_L01_00202C54 */

/* The unlock bit selects which row content to display. */
CollectionListItem collection_list_items[25] = {
#include "data_inc/D_L01_00202CD0.inc"
};

/* Holds the adjusted buffer address for the unlock list. */
u32 unlock_list_buffer[1] = {0}; /* D_L01_00202DFC */

/* Remembers the previous row to detect a change. */
u32 collection_last_row[3] = {
#include "data_inc/D_L01_00202E00.inc"
};

/* Tested as an additional condition by the list handler. */
u8 collection_show_all_icons[1] = {0}; /* D_L01_00202E0C */

/* Returned when no object or matching entry is found. */
VendorLookupEntry vendor_lookup_fallback[1] = {
#include "data_inc/D_L01_00203080.inc"
};

/* Searched by object key and also used to index the parallel table. */
VendorLookupEntry vendor_lookup_entries[17] = {
#include "data_inc/D_L01_00203098.inc"
};

/* Returned by position after a key match in the main table. */
VendorLookupEntry vendor_lookup_alternates[13] = {
#include "data_inc/D_L01_00203230.inc"
};

/* Searched for either an empty key or the object key. */
VendorLookupEntry vendor_lookup_special[12] = {
#include "data_inc/D_L01_00203368.inc"
};

/* Selects the opening and closing transitions of the shop panel. */
s32 vendor_panel_state[1] = {0}; /* D_L01_00203488 */

/* Requires enough funds and an available offer before confirmation. */
u8 vendor_can_purchase[1] = {0}; /* D_L01_0020348C */

u8 D_L01_0020348D[3] = {0}; /* D_L01_0020348D */

/* Checked against available funds and deducted on purchase. */
u32 vendor_purchase_cost[1] = {0}; /* D_L01_00203490 */

/* Adjusted by input and clamped to the purchase limit. */
s32 vendor_purchase_quantity[1] = {0}; /* D_L01_00203494 */

/* Set while filling the list and tested before purchase. */
u8 vendor_has_offers[1] = {0}; /* D_L01_00203498 */

/* Set and cleared during shop updates. */
u8 vendor_action_latch[1] = {0}; /* D_L01_00203499 */

/* Set when adding offers and tested when drawing the vendor menu. */
u8 vendor_purchase_prompt_enabled[1] = {0}; /* D_L01_0020349A */

/* Gates insertion of qualifying offers into the list. */
u8 vendor_include_optional_offers[1] = {
#include "data_inc/D_L01_0020349B.inc"
};

/* Ramps between the endpoints during shop transitions. */
f32 vendor_transition_fraction[1] = {0}; /* D_L01_0020349C */

/* Skips preview key selection when the object key matches. */
u32 vendor_excluded_key[1] = {0}; /* D_L01_002034A0 */

u32 D_L01_002034A4[1] = {0}; /* D_L01_002034A4 */

/* Holds the formatted text supplied to the vendor prompt. */
char vendor_prompt_text[256] = {0}; /* D_L01_002034A8 */

/* Buffer passed to list setup before adding offers. */
u8 vendor_list[4096] = {0}; /* D_L01_002035A8 */

/* Selects the input path and the displayed action label. */
u32 vendor_menu_state[1] = {0}; /* D_L01_002045A8 */

/* Horizontal sprite position also used to set the clipping edge. */
f32 vendor_sprite_x[1] = {0}; /* D_L01_002045AC */

/* Detects changes to the selected vendor entry. */
u32 vendor_last_entry[1] = {0}; /* D_L01_002045B0 */

/* Compared with the selected grid value and cleared on reset. */
DataAddress part_grid_last_entry[1] = {0}; /* D_L01_002049B4 */

/* Supplies the column count and row lookup context. */
u32 level_grid_host[1] = {0}; /* D_L01_00204A74 */

/* Cleared before level grid panel setup. */
u32 level_grid_buffer[1] = {0}; /* D_L01_00204A78 */

/* Remembers the object used to draw the selection text. */
s32 selection_text_last_object[3] = {
#include "data_inc/D_L01_00204A7C.inc"
};

/* Receives the icon for the first slot. */
SlotMenuItem slot_menu_first_item[1] = {
#include "data_inc/D_L01_00204A88.inc"
};

/* Receives the icon for the second slot. */
SlotMenuItem slot_menu_second_item[1] = {
#include "data_inc/D_L01_00204B70.inc"
};

/* Receives the icon for the third slot. */
SlotMenuItem slot_menu_third_item[1] = {
#include "data_inc/D_L01_00204C58.inc"
};

/* Receives the icon for the fourth slot. */
SlotMenuItem slot_menu_fourth_item[1] = {
#include "data_inc/D_L01_00204D40.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress mission_menu_pointers[4] = {
#include "data_inc/D_L01_00204E28.inc"
};

u32 D_L01_00204E38[2] = {0}; /* D_L01_00204E38 */

/* The mission menu uses the item count and selected index. */
PauseMenu mission_menu[1] = {
#include "data_inc/D_L01_00204E40.inc"
};

/* Cached pointer used to detect a different mission row. */
u32 mission_menu_last_entry[3] = {
#include "data_inc/D_L01_00204EE8.inc"
};

/* Checked first when the player accepts the options prompt. */
u8 options_primary_pending[1] = {0}; /* D_L01_00204EF4 */

/* Checked when the player accepts with the primary flag clear. */
u8 options_secondary_pending[1] = {0}; /* D_L01_00204EF5 */

u16 D_L01_00204EF6[1] = {0}; /* D_L01_00204EF6 */

MenuItem options_input_menu_first_item[1] = {
#include "data_inc/D_L01_00204EF8.inc"
};

MenuItem options_input_menu_second_item[1] = {
#include "data_inc/D_L01_00204FE0.inc"
};

MenuItem options_input_menu_third_item[1] = {
#include "data_inc/D_L01_002050C8.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress options_input_menu_pointers[4] = {
#include "data_inc/D_L01_002051B0.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. The trailing bytes are unidentified. */
PauseMenuStorage options_input_menu[1] = {
#include "data_inc/D_L01_002051C0.inc"
};

/* Selects the action taken when the pause choice is accepted. */
u8 pause_choice_alternate_handler[1] = {0}; /* D_L01_0020526C */

u8 D_L01_0020526D[3] = {0}; /* D_L01_0020526D */

MenuItem pause_choice_menu_first_item[1] = {
#include "data_inc/D_L01_00205270.inc"
};

MenuItem pause_choice_menu_second_item[1] = {
#include "data_inc/D_L01_00205358.inc"
};

MenuItem pause_choice_menu_third_item[1] = {
#include "data_inc/D_L01_00205440.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress pause_choice_menu_pointers[4] = {
#include "data_inc/D_L01_00205528.inc"
};

/* The renderer reads the items and selection together with the scroll and cursor settings. The trailing bytes are unidentified. */
SelectionMenuStorage pause_choice_menu[1] = {
#include "data_inc/D_L01_00205538.inc"
};

/* Supplies the buffer for the selection list. */
u8 pause_choice_draw_buffer[4096] = {0}; /* D_L01_002055E8 */

/* Copied to the input mask and then cleared. */
s32 menu_pending_buttons[1] = {0}; /* D_L01_002065E8 */

u32 D_L01_002065EC[1] = {0}; /* D_L01_002065EC */

/* The menu filters pairs by the second word. The last word is unidentified. */
SelectionList selection_pairs[1] = {
#include "data_inc/D_L01_002065F0.inc"
};

/* Horizontal shift from the rectangle center to the requested position. */
s32 prompt_offset_x[1] = {0}; /* D_L01_0020664C */

/* Vertical shift from the rectangle center to the requested position. */
s32 prompt_offset_y[1] = {0}; /* D_L01_00206650 */

/* Remaining display time before the prompt closes. */
s32 prompt_display_ticks[1] = {0}; /* D_L01_00206654 */

/* Selects the layout used to draw the prompt strings. */
s32 prompt_display_mode[1] = {
#include "data_inc/D_L01_00206658.inc"
};

/* Style used when laying out the window. */
u32 prompt_window_style[1] = {
#include "data_inc/D_L01_0020665C.inc"
};

/* Countdown that temporarily hides text while the system is busy. */
s32 prompt_busy_delay[1] = {0}; /* D_L01_00206660 */

/* Saved and cleared when closing a window. */
s32 prompt_window_enabled[1] = {0}; /* D_L01_00206664 */

/* Address of the first string drawn in the prompt. */
u32 prompt_first_line[1] = {0}; /* D_L01_00206668 */

/* Address of the second string drawn in the prompt. */
u32 prompt_second_line[1] = {0}; /* D_L01_0020666C */

/* Selection result cleared before processing prompt input. */
s32 prompt_result[1] = {0}; /* D_L01_00206670 */

/* Countdown before the prompt begins processing input. */
s32 prompt_start_delay[1] = {0}; /* D_L01_00206674 */

/* Index stored for the next window layout. */
u32 prompt_pending_index[1] = {0}; /* D_L01_00206678 */

/* Enables the short delay when the system is busy. */
u8 prompt_delay_when_busy[1] = {
#include "data_inc/D_L01_0020667C.inc"
};

u8 D_L01_0020667D[3] = {0}; /* D_L01_0020667D */

/* Selects the active panel and its text anchors. */
s32 prompt_layout_index[1] = {0}; /* D_L01_00206680 */

u32 D_L01_00206684[1] = {0}; /* D_L01_00206684 */

/* Panel records indexed to draw the frame and locate text. */
u32 prompt_layouts[] = {
#include "data_inc/D_L01_00206688.inc"
};

/* Supplies cell lists and records for surface queries. */
u32 collision_surface_grid[1] = {0}; /* D_L01_00206DA8 */

/* Advances through the bolt list and wraps at its count. */
s32 bolt_update_cursor[2] = {
#include "data_inc/D_L01_002073FC.inc"
};

/* Vendor update sets and clears the leading flag. */
u8 vendor_update_latch[] = {
#include "data_inc/D_L01_00208F74.inc"
};

/* Diagnostic text passed by the entry condition evaluator. */
char unlock_condition_help[18] = {
#include "data_inc/D_L01_0020B4E8.inc"
};

u16 D_L01_0020B4FA[3] = {0}; /* D_L01_0020B4FA */

/* Table of records used by the unlock checks. */
UnlockConditionEntry unlock_conditions[28] = {
#include "data_inc/D_L01_0020B500.inc"
};

/* Returns a record at a stride of three words. */
UnlockCue unlock_cues[14] = {
#include "data_inc/D_L01_0020B768.inc"
};

/* Jump table of a switch in ParseLaunchOptions. */
u32 switch_parse_launch_options[21] = {
#include "data_inc/D_L01_0020BB50.inc"
};

/* Style used by the inner menu beams. */
MenuBeamStyle menu_beam_style[1] = {
#include "data_inc/D_L01_0020D580.inc"
};

/* Indexed styles used by the outer menu beams. */
MenuBeamStyle menu_beam_styles[8] = {
#include "data_inc/D_L01_0020D598.inc"
};

/* Base position for both endpoints of each menu beam. */
Vec3 menu_beam_origin[1] = {
#include "data_inc/D_L01_0020D658.inc"
};

/* Allocation site shared by several arrays. */
char animation_cursor_pool_alloc_source[21] = {
#include "data_inc/D_L01_0020FEB8.inc"
};

/* First fixed line below the optional heading. */
char debug_pause_line_0[20] = {
#include "data_inc/D_L01_00212278.inc"
};

u32 D_L01_0021228C[1] = {0}; /* D_L01_0021228C */

/* Second fixed line below the optional heading. */
char debug_pause_line_1[24] = {
#include "data_inc/D_L01_00212290.inc"
};

/* Third fixed line below the optional heading. */
char debug_pause_line_2[41] = {
#include "data_inc/D_L01_002122A8.inc"
};

u8 D_L01_002122D1[7] = {0}; /* D_L01_002122D1 */

/* Fourth fixed line below the optional heading. */
char debug_pause_line_3[28] = {
#include "data_inc/D_L01_002122D8.inc"
};

u32 D_L01_002122F4[1] = {0}; /* D_L01_002122F4 */

/* Fifth fixed line below the optional heading. */
char debug_pause_line_4[34] = {
#include "data_inc/D_L01_002122F8.inc"
};

/* Jump table of a switch in UpdateMenuMode. */
u32 switch_update_menu_mode[56] = {
#include "data_inc/D_L01_00212400.inc"
};

/* Jump table of a switch in CloseMenuMode. */
u32 switch_close_menu_mode[56] = {
#include "data_inc/D_L01_002124E0.inc"
};

/* Jump table of a switch in OpenMenuMode. */
u32 switch_open_menu_mode[56] = {
#include "data_inc/D_L01_002125C0.inc"
};

/* The item selection menu reads identifiers by row. */
ItemRowStorage item_select_row_ids[1] = {
#include "data_inc/D_L01_002127B0.inc"
};

/* Jump table of a switch in UpdateOptionsMenu. */
u32 switch_update_options_menu[] = {
#include "data_inc/D_L01_00212880.inc"
};

/* Jump table of a switch in UpdateOptionsPage. */
u32 switch_update_options_page[6] = {
#include "data_inc/D_L01_00212950.inc"
};

/* Pause menu selection reads a word by entry index. */
PauseSlotStorage pause_slot_order[1] = {
#include "data_inc/D_L01_00213180.inc"
};

/* Jump table of a switch in ConsumeMenuSlotState. */
u32 switch_consume_menu_slot_state[10] = {
#include "data_inc/D_L01_00213E30.inc"
};

u32 D_L01_00213E58[2] = {0}; /* D_L01_00213E58 */

/* Jump table of a switch in UpdateSelectedMenuSlot. */
u32 switch_update_selected_menu_slot[11] = {
#include "data_inc/D_L01_00213E60.inc"
};

s32 quick_select_second_page_items[4] = {0}; /* D_L01_00213E98 */

s32 quick_select_third_page_items[4] = {0}; /* D_L01_00213EA8 */

u32 quick_select_fourth_page[] = {
#include "data_inc/D_L01_00213EB8.inc"
};

/* Passed with the saved value when selecting a stream. */
char unlock_menu_package_path[23] = {
#include "data_inc/D_L01_00214078.inc"
};

u8 D_L01_0021408F[1] = {0}; /* D_L01_0021408F */

/* Formats the requirement for each unlock entry. */
char unlock_requirement_format[3] = {
#include "data_inc/D_L01_00214090.inc"
};

u8 D_L01_00214093[5] = {0}; /* D_L01_00214093 */

/* Starts with menu entries containing labels and unlock requirements. */
MenuUnlockStorage unlock_menu_entries[1] = {
#include "data_inc/D_L01_00214098.inc"
};

/* Formats a value from the selected shop row. */
char shop_row_value_format[3] = {
#include "data_inc/D_L01_00214200.inc"
};

u8 D_L01_00214203[5] = {0}; /* D_L01_00214203 */

/* Formats a localized shop label. */
char shop_label_format[4] = {
#include "data_inc/D_L01_00214208.inc"
};

u32 D_L01_0021420C[1] = {0}; /* D_L01_0021420C */

/* The selected shop row supplies the purchase price. */
ShopPageStorage shop_page_entries[1] = {
#include "data_inc/D_L01_00214210.inc"
};

/* Used with the first table when opening the unlock list. */
char unlock_list_stream_name[25] = {
#include "data_inc/D_L01_00214310.inc"
};

/* Passed as a byte string with the first stream index. */
char cinematic_menu_package_path[25] = {
#include "data_inc/D_L01_002143B8.inc"
};

/* Formats a localized label and the calculated total. */
char vendor_total_format[6] = {
#include "data_inc/D_L01_00214460.inc"
};

/* Passed on opening the mod shop. */
char mod_shop_stream_name[24] = {
#include "data_inc/D_L01_00214508.inc"
};

/* Starts with three name entries copied into the mod shop panel. */
ModNameStorage mod_shop_default_names[1] = {
#include "data_inc/D_L01_00214520.inc"
};

/* Formats a localized label and the selected value. */
char selection_value_format[6] = {
#include "data_inc/D_L01_00214650.inc"
};

u16 D_L01_00214656[1] = {0}; /* D_L01_00214656 */

/* Shared by two stream calls with different buffer offsets. */
char challenge_menu_package_path[25] = {
#include "data_inc/D_L01_00214658.inc"
};

/* Formats a localized label and a slot value. */
char slot_menu_value_format[6] = {
#include "data_inc/D_L01_00214700.inc"
};

u16 D_L01_00214706[1] = {0}; /* D_L01_00214706 */

/* Formats menu text into a buffer. */
char slot_menu_text_format[3] = {
#include "data_inc/D_L01_00214708.inc"
};

u8 D_L01_0021470B[5] = {0}; /* D_L01_0021470B */

/* Passed as text to the slot menu formatter. */
char slot_menu_default_text[4] = {
#include "data_inc/D_L01_00214710.inc"
};

char level_menu_text_0[8] = {
#include "data_inc/D_L01_002148D0.inc"
};

char level_menu_text_1[8] = {
#include "data_inc/D_L01_002148D8.inc"
};

char level_menu_text_2[8] = {
#include "data_inc/D_L01_002148E0.inc"
};

char level_menu_text_3[8] = {
#include "data_inc/D_L01_002148E8.inc"
};

char level_menu_text_5[8] = {
#include "data_inc/D_L01_002148F0.inc"
};

char level_menu_text_6[8] = {
#include "data_inc/D_L01_002148F8.inc"
};

char level_menu_text_7[8] = {
#include "data_inc/D_L01_00214900.inc"
};

char level_menu_text_9[8] = {
#include "data_inc/D_L01_00214908.inc"
};

char level_menu_text_10[8] = {
#include "data_inc/D_L01_00214910.inc"
};

char level_menu_text_11[9] = {
#include "data_inc/D_L01_00214918.inc"
};

u8 D_L01_00214921[7] = {0}; /* D_L01_00214921 */

char level_menu_text_12[20] = {
#include "data_inc/D_L01_00214928.inc"
};

u32 D_L01_0021493C[1] = {0}; /* D_L01_0021493C */

/* Starts with a rectangle copied as eight short values. */
SelectionRectStorage selection_scene_rect[1] = {
#include "data_inc/D_L01_00214940.inc"
};

/* Jump table of a switch in UpdatePrompt. */
u32 switch_update_prompt_2[7] = {
#include "data_inc/D_L01_002149E0.inc"
};

u32 D_L01_002149FC[1] = {0}; /* D_L01_002149FC */

/* Initial nearest value for the downward grid query. */
u32 grid_nearest_initial_height[1] = {
#include "data_inc/D_L01_002176F0.inc"
};

/* Initial crossing and best distances for grid tracing. */
u32 grid_trace_initial_distances[3] = {
#include "data_inc/D_L01_002176F4.inc"
};

/* Compared with the input header before the version check. */
char grid_header_magic[5] = {
#include "data_inc/D_L01_00217700.inc"
};

u8 D_L01_00217705[3] = {0}; /* D_L01_00217705 */

/* Initial next crossing for the grid walk. */
u32 grid_walk_initial_distance[1] = {
#include "data_inc/D_L01_00217708.inc"
};

/* Jump table of a switch in ReadLineOptions. */
u32 switch_read_line_options[10] = {
#include "data_inc/D_L01_00217780.inc"
};

/* Secondary trace option by shot level. */
s32 blitz_trace_options[2] = {
#include "data_inc/D_L01_0021D1C0.inc"
};

/* Flash options indexed by shot level and flash layer. */
s32 blitz_flash_options[6] = {
#include "data_inc/D_L01_0021D1C8.inc"
};

/* Resource names follow the settings. */
CrateDefaults crate_grid_config_a[1] = {
#include "data_inc/D_L01_0021F390.inc"
};

/* Resource names follow the settings. */
CrateDefaults crate_grid_config_b[1] = {
#include "data_inc/D_L01_0021F558.inc"
};

/* Particle options for the shrapnel update. */
DebrisMotion head_shrapnel_options[1] = {
#include "data_inc/D_L01_002220F8.inc"
};

/* Allocation label for the item grid. */
char item_grid_allocation_name[31] = {
#include "data_inc/D_L01_0022A410.inc"
};

/* Sound played through the grid object voice slot. */
u32 grid_object_sound_a[1] = {0}; /* D_L02_0021C45C */

/* Alternate sound played through the grid object voice slot. */
u32 grid_object_sound_b[] = {
#include "data_inc/D_L02_0021C460.inc"
};

/* Jump table of a switch in SetGridObjectState. */
u32 switch_set_grid_object_state[10] = {
#include "data_inc/D_L02_002331D0.inc"
};

/* Particle update cursor in one module and a sound pointer in another. */
ParticleHeadingCursor particle_heading_cursor[1] = {
#include "data_inc/D_L03_002200DC.inc"
};

char kalidon_vendor_resource_strings[129] = {
#include "data_inc/D_L03_002449A7.inc"
};

/* Jump table of a switch in CloseMenuMode. */
u32 switch_close_menu_mode_2[56] = {
#include "data_inc/D_L16_001C7220.inc"
};

/* Jump table of a switch in OpenMenuMode. */
u32 switch_open_menu_mode_2[56] = {
#include "data_inc/D_L16_001C7300.inc"
};

/* Jump table of a switch in UpdateOptionsMenu. */
u32 switch_update_options_menu_2[] = {
#include "data_inc/D_L16_001C75C0.inc"
};

/* Jump table of a switch in UpdateControlsMenu. */
u32 switch_update_controls_menu[6] = {
#include "data_inc/D_L16_001C7690.inc"
};

/* Jump table of a switch in ConsumeMenuSlotState. */
u32 switch_consume_menu_slot_state_2[10] = {
#include "data_inc/D_L16_001C8C30.inc"
};

u32 D_L16_001C8C58[2] = {0}; /* D_L16_001C8C58 */

/* Jump table of a switch in UpdateCurrentMenuSlot. */
u32 switch_update_current_menu_slot[11] = {
#include "data_inc/D_L16_001C8C60.inc"
};

/* Jump table of a switch in RunProfileMenu. */
u32 switch_run_profile_menu[16] = {
#include "data_inc/D_L16_001D0170.inc"
};

MenuItem pal_level_options_volume_0_item[1] = {
#include "data_inc/D_PAL_L01_001FF0D8.inc"
};

MenuItem pal_level_options_volume_1_item[1] = {
#include "data_inc/D_PAL_L01_001FF1C0.inc"
};

MenuItem pal_level_options_help_text_item[1] = {
#include "data_inc/D_PAL_L01_001FF2A8.inc"
};

MenuItem pal_level_options_help_voice_item[1] = {
#include "data_inc/D_PAL_L01_001FF390.inc"
};

MenuItem pal_level_options_widescreen_item[1] = {
#include "data_inc/D_PAL_L01_001FF478.inc"
};

MenuItem pal_level_options_sound_mode_item[1] = {
#include "data_inc/D_PAL_L01_001FF560.inc"
};

DataAddress pal_prompt_switch[7] = {
#include "data_inc/D_PAL_L01_00215DF0.inc"
};

DataAddress pal_window_switch[7] = {
#include "data_inc/D_PAL_L01_00215E20.inc"
};
