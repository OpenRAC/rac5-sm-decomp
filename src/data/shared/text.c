/* The item menu selects a text by row and column and clamps higher rows. */
s32 item_select_text_ids[] = {
#include "data_inc/D_L01_001EF1A8.inc"
};

/* The glyph selector chooses the regular or Hangul texture. */
s32 font_textures[2] = {0}; /* D_L01_001FBDD0 */

/* Maximum signed glyph drop used to size text boxes. */
s32 max_char_drop[1] = {0}; /* D_L01_001FBDDC */

/* Last color saved during string drawing. */
u32 text_saved_color[1] = {0}; /* D_L01_001FBDF0 */

/* Starts the next string with the saved color. */
u8 text_use_saved_color[1] = {0}; /* D_L01_001FBDF4 */

/* Allows embedded codes to change the drawing color. */
u8 text_color_codes_enabled[1] = {
#include "data_inc/D_L01_001FBE10.inc"
};

u8 D_L01_001FBE11[7] = {0}; /* D_L01_001FBE11 */

/* Glyph code indexed by initial consonant. */
u8 hangul_lead_glyph[24] = {
#include "data_inc/D_L01_001FBE18.inc"
};

/* Glyph code indexed by vowel. */
u8 hangul_vowel_glyph[24] = {
#include "data_inc/D_L01_001FBE30.inc"
};

/* Glyph code indexed by final consonant. */
u8 hangul_tail_glyph[32] = {
#include "data_inc/D_L01_001FBE48.inc"
};

/* Layout choices by vowel and number of glyphs. */
HangulVowelLayout hangul_vowel_layouts[21] = {
#include "data_inc/D_L01_001FBE68.inc"
};

/* Texture cell for the first glyph of a syllable. */
u8 hangul_first_cell[32] = {
#include "data_inc/D_L01_001FBF10.inc"
};

/* Texture cell for the second glyph of a syllable. */
u8 hangul_second_cell[56] = {
#include "data_inc/D_L01_001FBF30.inc"
};

/* Texture cell for the third glyph of a syllable. */
u8 hangul_third_cell[32] = {
#include "data_inc/D_L01_001FBF68.inc"
};

/* Packed colors indexed by text control codes. */
u32 text_color_table[16] = {
#include "data_inc/D_L01_001FBF88.inc"
};

/* Address of the default color temporarily changed for blinking text. */
u32 text_color_address[1] = {
#include "data_inc/D_L01_001FBFCC.inc"
};

/* Selects a name and color for the travel overlay */
u32 travel_label_index[1] = {0}; /* D_L01_001FC164 */

/* Text pointer selected for each message slot */
u32 help_slot_text[2] = {0}; /* D_L01_001FC2D8 */

/* Last message identifier compared before queuing */
s32 help_message_id[1] = {0}; /* D_L01_001FC308 */

u32 D_L01_001FC30C[1] = {0}; /* D_L01_001FC30C */

/* Measured text width used to size the help box */
u32 help_text_width[2] = {0}; /* D_L01_001FC310 */

/* Countdown that closes the message slot on expiry */
s32 message_panel_timer[2] = {0}; /* D_L01_001FC7A8 */

/* Selects intermittent display based on the timer */
u8 message_panel_blink[8] = {0}; /* D_L01_001FC7B0 */

/* Blocks a new message while the countdown is nonzero */
s32 message_panel_delay[2] = {0}; /* D_L01_001FC7B8 */

/* Measured text width clamped during panel layout */
u32 message_panel_width[2] = {0}; /* D_L01_001FC828 */

/* Sprite drawn at the left edge of the message panel */
s32 message_panel_left_sprite[2] = {0}; /* D_L01_001FC9C0 */

/* Sprite drawn at the right edge of the message panel */
s32 message_panel_right_sprite[2] = {0}; /* D_L01_001FC9C8 */

/* Frame identifier selected by text width */
s32 message_panel_frame[2] = {0}; /* D_L01_001FC9D0 */

/* Set when the message name changes */
u8 message_panel_refresh[8] = {
#include "data_inc/D_L01_001FC9D8.inc"
};

/* Closing a message marks its slot until the panel is restarted. */
u8 message_panel_closed[8] = {0}; /* D_L01_001FC9E0 */

/* Last name pointer compared for each slot */
s32 message_panel_name[3] = {
#include "data_inc/D_L01_001FC9E8.inc"
};

/* Identifies the active kind of queued message. */
s32 message_screen_kind[1] = {0}; /* D_L01_0020671C */

/* Text key of the active queued message. */
s32 message_screen_key[1] = {0}; /* D_L01_00206720 */

/* Horizontal shift applied to the message rectangle. */
s32 message_offset_x[1] = {0}; /* D_L01_00206724 */

/* Vertical shift applied to the message rectangle. */
s32 message_offset_y[1] = {0}; /* D_L01_00206728 */

/* Counts down while the message overlay is drawn. */
s32 message_screen_ticks[1] = {0}; /* D_L01_0020672C */

/* Value copied to the message delay on opening. */
s32 message_initial_delay[1] = {
#include "data_inc/D_L01_00206730.inc"
};

/* Counts down before the message can advance. */
s32 message_delay[1] = {0}; /* D_L01_00206734 */

/* Address assigned to the main text widget. */
u32 message_primary_text[1] = {0}; /* D_L01_0020673C */

/* Address of the additional string drawn below the message. */
u32 message_secondary_text[1] = {0}; /* D_L01_00206740 */

/* Set on confirmation and cleared at the start of each message update. */
s32 message_confirm_pressed[1] = {0}; /* D_L01_00206744 */

/* Allows a specific queued message through while busy. */
u8 message_force_display[1] = {0}; /* D_L01_00206748 */

/* Blocks normal messages during options changes. */
u8 message_display_blocked[1] = {0}; /* D_L01_00206749 */

u16 D_L01_0020674A[1] = {0}; /* D_L01_0020674A */

/* Selects the next panel when text exceeds its bounds. */
s32 message_layout_index[1] = {0}; /* D_L01_0020674C */

/* Panel and button handles indexed by message layout. */
MessagePanelLayout message_layouts[6] = {
#include "data_inc/D_L01_00206750.inc"
};

/* Tracks the identifier used to refresh a scripted sequence. */
s32 message_cached_text_id[1] = {0}; /* D_L01_002067E0 */

/* Stores a lookup result used in a later comparison. */
MessageTextStorage script_message_cached_text[1] = {
#include "data_inc/D_L01_002067E4.inc"
};

/* Address returned when a level has no matching text. */
u32 default_level_text[1] = {
#include "data_inc/D_L01_00206F54.inc"
};

/* Text keys selected without level remapping. */
s32 level_text_keys[12] = {
#include "data_inc/D_L01_00206F88.inc"
};

/* Text keys used with the alternate level mapping. */
s32 alternate_level_text_keys[] = {
#include "data_inc/D_L01_00206FB8.inc"
};

/* Text returned for a zero or missing key. */
char missing_text[10] = {
#include "data_inc/D_L01_00206FF0.inc"
};

u16 D_L01_00206FFA[3] = {0}; /* D_L01_00206FFA */

/* Text returned when the table is empty or fails validation. */
char unavailable_text_table[16] = {
#include "data_inc/D_L01_00207000.inc"
};

/* Text returned before the lookup table is ready. */
char uninitialized_text_table[18] = {
#include "data_inc/D_L01_00207010.inc"
};

u16 D_L01_00207022[3] = {0}; /* D_L01_00207022 */

/* Returned by text lookup for nonnegative keys in the alternate mode. */
char invalid_nonnegative_text_key[11] = {
#include "data_inc/D_L01_00207028.inc"
};

u8 D_L01_00207033[5] = {0}; /* D_L01_00207033 */

/* Text returned for a negative key in sign conversion mode. */
char invalid_negative_text_key[11] = {
#include "data_inc/D_L01_00207038.inc"
};

/* Text passed while storing a continue point. */
char continue_point_label[24] = {
#include "data_inc/D_L01_0020BE28.inc"
};

/* Multiplayer setup passes this short string to a helper. */
char level_start_label[6] = {
#include "data_inc/D_L01_0020BF28.inc"
};

/* Notification toggle posts the message at the start of this text block. */
char notification_message[576] = {
#include "data_inc/D_L01_0020C310.inc"
};

/* Item kind selects a pair of references used to look up format strings. */
ItemFormatPair item_format_pairs[20] = {
#include "data_inc/D_L01_0020C7A8.inc"
};

/* Formats a default player name from the slot index. */
char player_option_name_format[7] = {
#include "data_inc/D_L01_0020CC70.inc"
};

u8 D_L01_0020CC77[1] = {0}; /* D_L01_0020CC77 */

/* Joins the directory and path tail. */
char path_join_format[5] = {
#include "data_inc/D_L01_0020CE18.inc"
};

char record_template_reference_text[30] = {
#include "data_inc/D_L01_0020D0D0.inc"
};

/* Message requested during the actor sweep. */
char actor_touch_message[22] = {
#include "data_inc/D_L01_0020E8A8.inc"
};

/* Jump table of a switch in DrawHangulGlyph. */
u32 switch_draw_hangul_glyph[18] = {
#include "data_inc/D_L01_002112B0.inc"
};

u32 D_L01_002112F8[2] = {0}; /* D_L01_002112F8 */

/* Jump table of a switch in DrawHangulGlyphScaled. */
u32 switch_draw_hangul_glyph_scaled[18] = {
#include "data_inc/D_L01_00211300.inc"
};

/* Formats the current screen index. */
char screen_number_format[11] = {
#include "data_inc/D_L01_00211380.inc"
};

u8 D_L01_0021138B[5] = {0}; /* D_L01_0021138B */

/* Formats the name looked up for the current screen. */
char screen_name_format[9] = {
#include "data_inc/D_L01_00211390.inc"
};

u8 D_L01_00211399[7] = {0}; /* D_L01_00211399 */

/* Formats the screen count. */
char screen_count_format[23] = {
#include "data_inc/D_L01_002113A0.inc"
};

u8 D_L01_002113B7[1] = {0}; /* D_L01_002113B7 */

/* Shown when no screen data is available. */
char screen_missing_message[25] = {
#include "data_inc/D_L01_002113B8.inc"
};

u8 D_L01_002113D1[7] = {0}; /* D_L01_002113D1 */

/* The message formatter copies the first byte as the default for unused arguments. */
u8 message_default_argument[] = {
#include "data_inc/D_L01_002113D8.inc"
};

/* Address assigned to the texture field of the draw request. */
char debug_panel_sample_text[180] = {
#include "data_inc/D_L01_00211408.inc"
};

/* Formats the fractional part in hundredths. */
char travel_fraction_format[5] = {
#include "data_inc/D_L01_002115B8.inc"
};

/* Formats the whole part of the overlay number. */
char travel_integer_format[3] = {
#include "data_inc/D_L01_002115C8.inc"
};

u8 D_L01_002115CB[21] = {
#include "data_inc/D_L01_002115CB.inc"
};

/* Selects the localized travel label. */
s32 travel_label_ids[4] = {
#include "data_inc/D_L01_002115E0.inc"
};

/* Travel label colors before the overlay alpha is applied. */
u32 travel_label_colors[4] = {
#include "data_inc/D_L01_002115F0.inc"
};

/* Formats the minutes of the countdown. */
char countdown_minutes_format[3] = {
#include "data_inc/D_L01_00212020.inc"
};

/* Formats whole seconds and hundredths. */
char countdown_digits_format[5] = {
#include "data_inc/D_L01_00212030.inc"
};

/* Formats the capped counter display. */
char counter_limit_format[4] = {
#include "data_inc/D_L01_00212150.inc"
};

u32 D_L01_00212154[1] = {0}; /* D_L01_00212154 */

/* Formats an indexed counter value. */
char counter_value_format[3] = {
#include "data_inc/D_L01_00212158.inc"
};

u8 D_L01_0021215B[5] = {0}; /* D_L01_0021215B */

/* Formats the count on the counter panel. */
char counter_count_format[4] = {
#include "data_inc/D_L01_00212160.inc"
};

/* Formats completed and total counts for level selection. */
char level_select_progress_format[6] = {
#include "data_inc/D_L01_00212CB8.inc"
};

u16 D_L01_00212CBE[1] = {0}; /* D_L01_00212CBE */

/* Alternate text selected by the level menu. */
char level_select_alt_text[4] = {
#include "data_inc/D_L01_00212CC0.inc"
};

/* Formats a numeric field into a small buffer. */
char list_value_format[3] = {
#include "data_inc/D_L01_00213E90.inc"
};

/* Formats the collection count and total. */
char collection_progress_format[6] = {
#include "data_inc/D_L01_00214308.inc"
};

/* Formats the money display on the weapon mod page. */
char mod_page_money_format[6] = {
#include "data_inc/D_L01_00214500.inc"
};

/* Formats a label and ammunition counts. */
char weapon_collection_ammo_format[9] = {
#include "data_inc/D_L01_002145B8.inc"
};

/* Formats elapsed seconds as minutes and seconds. */
char mission_time_format[11] = {
#include "data_inc/D_L01_00214718.inc"
};

/* Supplied for all three message arguments. */
char frontend_message_placeholder[13] = {
#include "data_inc/D_L01_002148C0.inc"
};

/* Formats the selected ring entry with a label. */
char ring_entry_value_format[6] = {
#include "data_inc/D_L01_00214BE8.inc"
};

/* Reads a signed configuration value. */
char config_signed_format[3] = {
#include "data_inc/D_L01_00217710.inc"
};

u8 D_L01_00217713[5] = {0}; /* D_L01_00217713 */

/* Reads an unsigned configuration value. */
char config_unsigned_format[3] = {
#include "data_inc/D_L01_00217718.inc"
};

u8 D_L01_0021771B[5] = {0}; /* D_L01_0021771B */

/* Reads a floating point configuration value. */
char config_float_format[3] = {
#include "data_inc/D_L01_00217720.inc"
};

/* Formats the entry name before its values. */
char config_entry_name_format[5] = {
#include "data_inc/D_L01_002177F0.inc"
};

u8 D_L01_002177F5[3] = {0}; /* D_L01_002177F5 */

/* Formats an integer from the value array. */
char config_integer_format[3] = {
#include "data_inc/D_L01_002177F8.inc"
};

u8 D_L01_002177FB[5] = {0}; /* D_L01_002177FB */

/* Quotes a string from the value array. */
char config_string_format[5] = {
#include "data_inc/D_L01_00217800.inc"
};

/* Builds the first level file path. */
char level_first_path_format[21] = {
#include "data_inc/D_L01_00217FF8.inc"
};

u8 D_L01_0021800D[3] = {0}; /* D_L01_0021800D */

/* Builds the second level file path. */
char level_second_path_format[21] = {
#include "data_inc/D_L01_00218010.inc"
};

/* Jump table of a switch in GetLevelText. */
u32 switch_get_level_text[10] = {
#include "data_inc/D_L01_0021A160.inc"
};

/* Compared with the start of localization data. */
char localization_header_tag[9] = {
#include "data_inc/D_L01_0021A228.inc"
};

u8 D_L01_0021A231[7] = {0}; /* D_L01_0021A231 */

/* Labels the localization state dump on entry. */
char localization_entry_trace[46] = {
#include "data_inc/D_L01_0021A238.inc"
};

u16 D_L01_0021A266[1] = {0}; /* D_L01_0021A266 */

/* Binary read mode for the localization file. */
char localization_read_mode[3] = {
#include "data_inc/D_L01_0021A268.inc"
};

u8 D_L01_0021A26B[5] = {0}; /* D_L01_0021A26B */

/* Labels the state dump before the file check. */
char localization_open_trace[33] = {
#include "data_inc/D_L01_0021A270.inc"
};

u8 D_L01_0021A291[7] = {0}; /* D_L01_0021A291 */

/* Labels the dump after header parsing. */
char localization_header_trace[58] = {
#include "data_inc/D_L01_0021A298.inc"
};

u16 D_L01_0021A2D2[3] = {0}; /* D_L01_0021A2D2 */

/* Labels the dump after language setup. */
char localization_language_trace[78] = {
#include "data_inc/D_L01_0021A2D8.inc"
};

u16 D_L01_0021A326[1] = {0}; /* D_L01_0021A326 */

/* Spacer passed to the localization dump routine. */
char localization_trace_space[2] = {
#include "data_inc/D_L01_0021A328.inc"
};

u16 D_L01_0021A32A[3] = {0}; /* D_L01_0021A32A */

/* Labels the final localization state dump. */
char localization_ready_trace[40] = {
#include "data_inc/D_L01_0021A330.inc"
};

/* Jump table of a switch in GetStateTextId. */
u32 switch_get_state_text_id[6] = {
#include "data_inc/D_L01_0021A420.inc"
};

/* Requested by the box breaker help update. */
char box_breaker_help_message[14] = {
#include "data_inc/D_L01_0021DC48.inc"
};

/* Converted to a record key during initialization. */
char enemy_controller_setup_key_text[23] = {
#include "data_inc/D_L01_002209E8.inc"
};

/* Text passed to the message routine by level skill checks. */
char skill_point_message[21] = {
#include "data_inc/D_L01_00227218.inc"
};

/* Text displayed when a titanium bolt is collected. */
char titanium_bolt_message[22] = {
#include "data_inc/D_L01_00228610.inc"
};

/* Stores the result of an initialization call. */
s32 kalidon_stage_message_result[1] = {0}; /* D_L03_0021F824 */

/* Configuration selects the text identifier to look up. */
s32 growth_pad_text_ids[3] = {
#include "data_inc/D_L04_00221250.inc"
};

/* Shared allocation label for the animated object pool. */
char animated_pool_allocation_label[29] = {
#include "data_inc/D_L08_00279370.inc"
};

/* Formats the remaining countdown in whole seconds. */
char race_countdown_format[3] = {
#include "data_inc/D_L22_0017B650.inc"
};

/* Vertical adjustment added to the top of a glyph. */
f32 pal_glyph_y_offset[1] = {0}; /* D_PAL_L01_001F7D28 */

/* Vertical adjustment selected for the smallest text scale range. */
f32 pal_glyph_small_offset[1] = {
#include "data_inc/D_PAL_L01_001F7D2C.inc"
};

/* Vertical adjustment selected for the intermediate reduced text scale range. */
f32 pal_glyph_medium_offset[1] = {
#include "data_inc/D_PAL_L01_001F7D30.inc"
};
