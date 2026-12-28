/* Movie playback draws this string with a shadow. */
u32 movie_overlay_text[1] = {0}; /* D_L01_001F3E80 */

/* Coordinates used for the overlay and its shadow. */
MovieOverlayPosition movie_overlay_position[1] = {
#include "data_inc/D_L01_001F3E98.inc"
};

u16 D_L01_001F3EA6[1] = {0}; /* D_L01_001F3EA6 */

/* Fade stepped before drawing the movie overlay. */
UiColorFade movie_overlay_fade[1] = {
#include "data_inc/D_L01_001F3EA8.inc"
};

/* Quick selection tests this flag alongside layout and page state. */
u8 player_scope_input_blocked[1] = {0}; /* D_L01_001F3FC0 */

/* The loader clears this workspace before loading the HUD resources. */
u8 hud_asset_workspace[18432] = {0}; /* D_L01_001F71D0 */

/* Texture handles indexed by icon code in text. */
u32 hud_icon_textures[46] = {0}; /* D_L01_001FB9D0 */

/* Handle copied from the icon table during loading. */
s32 hud_debug_icon_texture[1] = {0}; /* D_L01_001FBDD8 */

/* Toggles the HUD debug draw routine. */
u8 hud_debug_draw_enabled[1] = {0}; /* D_L01_001FBDE4 */

/* Enables drawing rows of character samples. */
u8 hud_show_glyph_test[1] = {0}; /* D_L01_001FBDE5 */

u16 D_L01_001FBDE6[1] = {0}; /* D_L01_001FBDE6 */

/* Bits set as drawing operations are enabled. */
u32 hud_draw_state_flags[1] = {0}; /* D_L01_001FBDE8 */

/* Bits cleared when drawing state is reapplied. */
u32 hud_draw_reset_flags[1] = {0}; /* D_L01_001FBDEC */

/* First pointer skips the pack header */
u32 hud_pack_data[2] = {0}; /* D_L01_001FBDF8 */

/* Pointer to icon data after the header */
u32 hud_icon_data[1] = {0}; /* D_L01_001FBE00 */

/* Reset during projection setup. */
s32 hud_projection_reset_counter[1] = {0}; /* D_L01_001FBE04 */

/* Cleared when a required HUD file or asset is missing. */
u8 hud_assets_ready[1] = {
#include "data_inc/D_L01_001FBE08.inc"
};

/* Address of the buffer used to read the HUD module. */
u32 hud_module_buffer[1] = {0}; /* D_L01_001FBFC8 */

/* Enables the debug controls for selecting a HUD item. */
u8 hud_debug_input_enabled[1] = {0}; /* D_L01_001FBFD0 */

u8 D_L01_001FBFD1[3] = {0}; /* D_L01_001FBFD1 */

/* Index clamped to the available item range by debug input. */
s32 hud_debug_item[1] = {0}; /* D_L01_001FBFD4 */

/* Color toggled by debug input. */
u32 hud_debug_color[1] = {
#include "data_inc/D_L01_001FBFD8.inc"
};

/* Set after requesting a test texture and cleared before reloading HUD assets. */
u8 hud_reload_pending[1] = {0}; /* D_L01_001FBFDC */

/* Selects the test texture instead of the character grid. */
u8 hud_debug_show_texture[1] = {0}; /* D_L01_001FBFDD */

u16 D_L01_001FBFDE[1] = {0}; /* D_L01_001FBFDE */

/* Texture handle used for the test rectangle. */
s32 hud_debug_texture[1] = {0}; /* D_L01_001FBFE0 */

u32 D_L01_001FBFE4[3] = {0}; /* D_L01_001FBFE4 */

/* Default projection for the alternate aspect ratio. */
Matrix hud_projection_alternate[1] = {
#include "data_inc/D_L01_001FBFF0.inc"
};

/* Default projection for the first aspect ratio. */
Matrix hud_projection_primary[1] = {
#include "data_inc/D_L01_001FC030.inc"
};

/* Projection selected in mode three for the first aspect ratio. */
Matrix hud_projection_mode_three_primary[1] = {
#include "data_inc/D_L01_001FC070.inc"
};

/* Projection selected in mode three for the alternate aspect ratio. */
Matrix hud_projection_mode_three_alternate[1] = {
#include "data_inc/D_L01_001FC0B0.inc"
};

/* Address of the matrix shifted for the first aspect ratio. */
u32 hud_primary_projection_address[1] = {
#include "data_inc/D_L01_001FC0F0.inc"
};

/* Address of the matrix shifted for the alternate aspect ratio. */
u32 hud_alternate_projection_address[1] = {
#include "data_inc/D_L01_001FC0F4.inc"
};

/* Prevents repeating matrix setup until reset. */
u8 hud_projection_initialized[1] = {0}; /* D_L01_001FC0F8 */

u8 D_L01_001FC0F9[7] = {0}; /* D_L01_001FC0F9 */

/* Horizontal and vertical shift used without a caller offset. */
f32 hud_projection_default_offset[2] = {0}; /* D_L01_001FC100 */

/* Address of the current horizontal and vertical shifts. */
u32 hud_projection_offset_address[1] = {
#include "data_inc/D_L01_001FC108.inc"
};

u32 D_L01_001FC10C[1] = {0}; /* D_L01_001FC10C */

/* Enables the animated sprite test */
u8 hud_debug_sprite_enabled[1] = {0}; /* D_L01_001FC110 */

/* Cleared before starting the test gauge */
u8 hud_debug_gauge_request[1] = {0}; /* D_L01_001FC111 */

/* Cleared when starting the test countdown */
u8 hud_debug_timer_request[1] = {0}; /* D_L01_001FC112 */

u8 D_L01_001FC113[1] = {0}; /* D_L01_001FC113 */

/* Decremented while the menu test is active */
s32 hud_debug_countdown[1] = {0}; /* D_L01_001FC114 */

/* Single character copied before the text terminator */
u8 hud_debug_character[1] = {
#include "data_inc/D_L01_001FC118.inc"
};

u8 D_L01_001FC119[3] = {0}; /* D_L01_001FC119 */

/* Text identifier looked up for the test panel */
s32 hud_debug_text_id[1] = {0}; /* D_L01_001FC11C */

/* Enables additional test panel setup */
u8 hud_debug_panel_enabled[1] = {0}; /* D_L01_001FC120 */

u8 D_L01_001FC121[3] = {0}; /* D_L01_001FC121 */

/* Number of characters drawn on each test row */
u32 hud_glyph_columns[1] = {
#include "data_inc/D_L01_001FC124.inc"
};

/* Enables a prefix before each test character */
u8 hud_glyph_prefix_enabled[1] = {0}; /* D_L01_001FC128 */

u8 D_L01_001FC129[3] = {0}; /* D_L01_001FC129 */

/* Common horizontal and vertical glyph scale */
f32 hud_glyph_scale[1] = {
#include "data_inc/D_L01_001FC12C.inc"
};

/* Countdown reloaded between sprite movement steps */
s32 hud_sprite_step_delay[1] = {
#include "data_inc/D_L01_001FC130.inc"
};

/* Index into pairs of sprite movement steps */
s32 hud_sprite_move_index[1] = {0}; /* D_L01_001FC134 */

/* Horizontal position advanced by the movement table */
f32 hud_sprite_test_x[1] = {
#include "data_inc/D_L01_001FC138.inc"
};

/* Vertical position advanced by the movement table */
f32 hud_sprite_test_y[1] = {
#include "data_inc/D_L01_001FC13C.inc"
};

/* Scales both components of the movement step */
f32 hud_sprite_move_scale[1] = {
#include "data_inc/D_L01_001FC140.inc"
};

/* Scales the turn table increment */
f32 hud_sprite_turn_scale[1] = {
#include "data_inc/D_L01_001FC144.inc"
};

/* Accumulated rotation of the test sprite */
f32 hud_sprite_test_angle[1] = {0}; /* D_L01_001FC148 */

/* Byte shifted into different color channels */
u8 hud_sprite_color_component[1] = {0}; /* D_L01_001FC14C */

/* Increment added to the cycling color component */
u8 hud_sprite_color_step[1] = {
#include "data_inc/D_L01_001FC14D.inc"
};

/* Controls clearing the HUD buffer on load */
u8 skip_hud_icon_load[1] = {0}; /* D_L01_001FC14E */

/* Leading byte prevents repeated pack setup */
u8 hud_pack_loaded[5] = {
#include "data_inc/D_L01_001FC14F.inc"
};

/* Countdown controlling the direction of the overlay fade */
u32 travel_overlay_timer[1] = {0}; /* D_L01_001FC154 */

/* Flag tested when drawing the travel overlay */
u8 travel_gauge_solid_fill[1] = {0}; /* D_L01_001FC158 */

u8 D_L01_001FC159[3] = {0}; /* D_L01_001FC159 */

/* Numerator of the travel gauge fill percentage */
f32 travel_gauge_value[1] = {0}; /* D_L01_001FC15C */

/* Divisor for the travel gauge fill percentage */
f32 travel_gauge_maximum[1] = {
#include "data_inc/D_L01_001FC168.inc"
};

/* Clamped opacity of the travel overlay */
s32 travel_overlay_alpha[1] = {0}; /* D_L01_001FC17C */

/* Image handle checked before querying its dimensions */
u32 travel_overlay_image[1] = {
#include "data_inc/D_L01_001FC180.inc"
};

/* Countdown controlling the gauge fade */
u32 blink_gauge_timer[1] = {0}; /* D_L01_001FC194 */

/* Divisor for the gauge fill width */
f32 blink_gauge_maximum[1] = {
#include "data_inc/D_L01_001FC198.inc"
};

/* Numerator for the gauge fill width */
f32 blink_gauge_value[1] = {
#include "data_inc/D_L01_001FC19C.inc"
};

/* Clamped opacity of the blinking gauge */
s32 blink_gauge_alpha[1] = {0}; /* D_L01_001FC1A0 */

/* Interpolation weight for the fill color */
f32 blink_gauge_mix[1] = {0}; /* D_L01_001FC1A4 */

/* Address selected with the gauge blend factor */
f32 gauge_spring_velocity[1] = {0}; /* D_L01_001FC1A8 */

/* Selects the alternate fill color */
u8 blink_gauge_color_flag[1] = {0}; /* D_L01_001FC1AC */

/* First byte wrapped during the gauge update */
u8 gauge_blink_counter[7] = {
#include "data_inc/D_L01_001FC1AD.inc"
};

/* Countdown controlling the target gauge fade */
u32 target_gauge_timer[1] = {0}; /* D_L01_001FC1B4 */

/* Enables drawing the secondary bar */
s32 target_gauge_secondary_enabled[1] = {0}; /* D_L01_001FC1B8 */

/* Text identifier for the target gauge label */
s32 target_gauge_label_id[1] = {0}; /* D_L01_001FC1BC */

/* Divisor for the main bar width */
f32 target_gauge_maximum[1] = {
#include "data_inc/D_L01_001FC1C0.inc"
};

/* Numerator for the main bar width */
f32 target_gauge_value[1] = {
#include "data_inc/D_L01_001FC1C4.inc"
};

/* Divisor for the secondary bar width */
f32 target_gauge_secondary_maximum[1] = {
#include "data_inc/D_L01_001FC1C8.inc"
};

/* Numerator for the secondary bar width */
f32 target_gauge_secondary_value[1] = {
#include "data_inc/D_L01_001FC1CC.inc"
};

/* Clamped opacity of the target gauge */
s32 target_gauge_alpha[1] = {0}; /* D_L01_001FC1D0 */

u32 D_L01_001FC1D4[1] = {0}; /* D_L01_001FC1D4 */

/* Custom label drawn below the gauge */
char target_gauge_text[128] = {0}; /* D_L01_001FC1D8 */

/* Selects the text buffer instead of a label identifier */
u8 target_gauge_custom_label[1] = {0}; /* D_L01_001FC258 */

u8 D_L01_001FC259[3] = {0}; /* D_L01_001FC259 */

/* Smoothed width of the main bar */
f32 target_gauge_width[1] = {0}; /* D_L01_001FC25C */

/* First float tracks the smoothed secondary bar width */
GaugeWidth target_gauge_secondary_width[1] = {
#include "data_inc/D_L01_001FC260.inc"
};

/* Values passed to the indexed setup routine */
s32 hud_slot_start_values[5] = {
#include "data_inc/D_L01_001FC270.inc"
};

/* Countdown decremented before updating opacity */
s32 hud_fade_countdown[1] = {0}; /* D_L01_001FC284 */

/* Opacity stepped toward the upper or lower limit */
s32 hud_fade_alpha[1] = {0}; /* D_L01_001FC288 */

/* First word selects an overlay drawing case */
s32 hud_fade_display_mode[8] = {
#include "data_inc/D_L01_001FC28C.inc"
};

/* First word selects the slot setup case */
s32 hud_slot_pair_mode[3] = {
#include "data_inc/D_L01_001FC2AC.inc"
};

/* Fade level used to form the text alpha */
s32 help_slot_alpha[2] = {0}; /* D_L01_001FC2C0 */

/* Uniform scale applied to the help box */
f32 help_slot_scale[2] = {
#include "data_inc/D_L01_001FC2E0.inc"
};

/* Active byte for each help message slot */
u8 help_slot_active[8] = {
#include "data_inc/D_L01_001FC2F8.inc"
};

/* Flag set on queue and consumed by the help update */
u8 help_slot_pending[8] = {0}; /* D_L01_001FC300 */

/* First color receives the new alpha before drawing a rectangle */
u32 gauge_segment_color[2] = {
#include "data_inc/D_L01_001FC35C.inc"
};

/* Countdown controlling a fade */
u32 pause_overlay_fade_timer[1] = {0}; /* D_L01_001FC364 */

/* Opacity stepped according to the countdown */
s32 pause_overlay_alpha[1] = {0}; /* D_L01_001FC368 */

u32 D_L01_001FC36C[1] = {0}; /* D_L01_001FC36C */

/* Selects a bank of HUD offsets */
u32 hud_offset_bank[1] = {0}; /* D_L01_001FC370 */

u32 D_L01_001FC374[1] = {0}; /* D_L01_001FC374 */

/* The display selects a bank and an entry within it. The number of used banks is unknown. */
u8 hud_offset_data[] = {
#include "data_inc/D_L01_001FC378.inc"
};

/* First short table initialized for an overlay slot */
s16 hud_slot_center_x[4] = {
#include "data_inc/D_L01_001FC658.inc"
};

/* Second short table initialized for an overlay slot */
s16 hud_slot_center_y[4] = {
#include "data_inc/D_L01_001FC660.inc"
};

/* Remaining display time for each overlay slot */
s32 overlay_slot_timer[2] = {0}; /* D_L01_001FC668 */

/* Chooses which input actions the slot accepts */
u32 overlay_input_state[2] = {
#include "data_inc/D_L01_001FC670.inc"
};

/* Delay copied into the slot when initialized */
s32 overlay_initial_delay[2] = {0}; /* D_L01_001FC678 */

/* Countdown before slot input is accepted */
s32 overlay_input_delay[2] = {0}; /* D_L01_001FC680 */

/* Set on first use of a text slot */
s32 overlay_slot_initialized[2] = {0}; /* D_L01_001FC688 */

/* Text pointer saved when a slot opens */
u32 overlay_slot_text[2] = {0}; /* D_L01_001FC690 */

/* Result code returned for each overlay slot */
s32 overlay_input_result[2] = {0}; /* D_L01_001FC698 */

/* Halved to size the overlay text box */
u32 overlay_text_width[4] = {
#include "data_inc/D_L01_001FC6A0.inc"
};

/* Fade countdown by slot */
s32 player_overlay_fade_timer[2] = {0}; /* D_L01_001FC6B0 */

/* Fade level by slot */
s32 player_overlay_fade_level[3] = {
#include "data_inc/D_L01_001FC6B8.inc"
};

/* Image handle used to draw the scope background */
u32 scope_overlay_image[1] = {
#include "data_inc/D_L01_001FC6C4.inc"
};

/* Image handle drawn repeatedly along the scope edge */
u32 scope_tick_image[1] = {
#include "data_inc/D_L01_001FC6C8.inc"
};

u32 D_L01_001FC6CC[1] = {0}; /* D_L01_001FC6CC */

/* Per player countdown used by the fade update */
s32 scope_fade_timer[2] = {0}; /* D_L01_001FC6D0 */

/* Per player opacity packed into the high color byte */
s32 scope_alpha[2] = {0}; /* D_L01_001FC6D8 */

/* Fraction determining the number of scope marks */
f32 scope_fill[2] = {0}; /* D_L01_001FC6E0 */

/* Base color combined with opacity for the crosshair */
s32 scope_cross_color[5] = {
#include "data_inc/D_L01_001FC6E8.inc"
};

/* Countdown controlling the timer fade */
u32 hud_countdown_fade_timer[1] = {0}; /* D_L01_001FC6FC */

/* Identifier looked up for the countdown label */
s32 hud_countdown_label_id[1] = {0}; /* D_L01_001FC700 */

/* Remaining time split into minutes seconds and hundredths */
f32 hud_countdown_seconds[1] = {
#include "data_inc/D_L01_001FC704.inc"
};

/* Opacity of the countdown display */
s32 hud_countdown_alpha[1] = {0}; /* D_L01_001FC708 */

/* Horizontal origin of the countdown label */
s32 hud_countdown_x[1] = {
#include "data_inc/D_L01_001FC70C.inc"
};

/* Vertical origin of the countdown label */
s32 hud_countdown_y[1] = {
#include "data_inc/D_L01_001FC710.inc"
};

u32 D_L01_001FC714[1] = {0}; /* D_L01_001FC714 */

/* Custom countdown label buffer */
char hud_countdown_text[128] = {0}; /* D_L01_001FC718 */

/* First byte selects the custom countdown label */
u8 hud_countdown_custom_label[16] = {
#include "data_inc/D_L01_001FC798.inc"
};

/* Number formatted by the progress panel */
s32 progress_panel_number[2] = {0}; /* D_L01_001FC7C8 */

/* Number formatted beside the counter icon */
s32 counter_panel_value[2] = {0}; /* D_L01_001FC7E0 */

/* Maximum amount shown in the first gauge */
f32 progress_panel_maximum[2] = {
#include "data_inc/D_L01_001FC7F8.inc"
};

/* Current amount rounded up for display */
f32 progress_panel_current[2] = {0}; /* D_L01_001FC800 */

/* Lower bound for the second gauge */
s32 progress_panel_lower[2] = {0}; /* D_L01_001FC808 */

/* Upper bound for the second gauge */
s32 progress_panel_upper[2] = {
#include "data_inc/D_L01_001FC810.inc"
};

/* Value measured between the gauge bounds */
s32 progress_panel_points[2] = {
#include "data_inc/D_L01_001FC818.inc"
};

/* Fill color for the second gauge */
u32 progress_panel_color[2] = {
#include "data_inc/D_L01_001FC820.inc"
};

/* Fade state for each counter panel */
HudFadeSlot counter_panel_slots[2] = {
#include "data_inc/D_L01_001FC8B8.inc"
};

/* Fade state for each progress panel */
HudFadeSlot progress_panel_slots[2] = {
#include "data_inc/D_L01_001FC928.inc"
};

/* Last observed health for each player */
f32 hud_previous_health[2] = {0}; /* D_L01_001FC9B0 */

/* Last observed maximum health for each player */
f32 hud_previous_max_health[2] = {
#include "data_inc/D_L01_001FC9B8.inc"
};

/* Set while a message is displayed and cleared on dismissal. */
s32 message_box_active[1] = {0}; /* D_L01_00206738 */

/* Path used to open the HUD typeface. */
char hud_typeface_path[47] = {
#include "data_inc/D_L01_00211348.inc"
};

u8 D_L01_00211377[1] = {0}; /* D_L01_00211377 */

/* Read mode used for HUD files. */
char hud_file_read_mode[2] = {
#include "data_inc/D_L01_00211378.inc"
};

/* First string in the HUD message request. */
char hud_message_first_string[11] = {
#include "data_inc/D_L01_002113E0.inc"
};

u8 D_L01_002113EB[5] = {0}; /* D_L01_002113EB */

/* Second string in the HUD message request. */
char hud_message_second_string[20] = {
#include "data_inc/D_L01_002113F0.inc"
};

/* Scene file opened by HUD setup. */
char hud_main_scene_path[24] = {
#include "data_inc/D_L01_002114C0.inc"
};

/* Source file passed to the HUD allocator. */
char hud_alloc_source[12] = {
#include "data_inc/D_L01_002114D8.inc"
};

/* Formats the points in each value slot. */
char hud_points_format[5] = {
#include "data_inc/D_L01_002117C8.inc"
};

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_cancel_blip_key[14] = {
#include "data_inc/D_L01_00211EB0.inc"
};

u16 D_L01_00211EBE[1] = {0}; /* D_L01_00211EBE */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_confirm_blip_key[15] = {
#include "data_inc/D_L01_00211EC0.inc"
};

u8 D_L01_00211ECF[1] = {0}; /* D_L01_00211ECF */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_help_close_key[13] = {
#include "data_inc/D_L01_00211ED0.inc"
};

u8 D_L01_00211EDD[3] = {0}; /* D_L01_00211EDD */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_help_open_key[12] = {
#include "data_inc/D_L01_00211EE0.inc"
};

u32 D_L01_00211EEC[1] = {0}; /* D_L01_00211EEC */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_level_up_close_key[16] = {
#include "data_inc/D_L01_00211EF0.inc"
};

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_level_up_open_key[16] = {
#include "data_inc/D_L01_00211F00.inc"
};

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_screen_open_key[14] = {
#include "data_inc/D_L01_00211F10.inc"
};

u16 D_L01_00211F1E[1] = {0}; /* D_L01_00211F1E */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_screen_close_key[15] = {
#include "data_inc/D_L01_00211F20.inc"
};

u8 D_L01_00211F2F[1] = {0}; /* D_L01_00211F2F */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_navigation_blip_key[11] = {
#include "data_inc/D_L01_00211F30.inc"
};

u8 D_L01_00211F3B[5] = {0}; /* D_L01_00211F3B */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_one_liner_close_key[17] = {
#include "data_inc/D_L01_00211F40.inc"
};

u8 D_L01_00211F51[7] = {0}; /* D_L01_00211F51 */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_one_liner_open_key[16] = {
#include "data_inc/D_L01_00211F58.inc"
};

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_toggle_blip_key[14] = {
#include "data_inc/D_L01_00211F68.inc"
};

u16 D_L01_00211F76[1] = {0}; /* D_L01_00211F76 */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_wrong_buzz_key[13] = {
#include "data_inc/D_L01_00211F78.inc"
};

u8 D_L01_00211F85[3] = {0}; /* D_L01_00211F85 */

/* Menu setup stores the signature of this HUD resource in page order. */
char hud_processing_key[14] = {
#include "data_inc/D_L01_00211F88.inc"
};

/* Measured and drawn after the minutes. */
char countdown_minutes_separator[2] = {
#include "data_inc/D_L01_00212028.inc"
};

/* Drawn before the fractional digits. */
char countdown_fraction_separator[2] = {
#include "data_inc/D_L01_00212038.inc"
};

u16 D_L01_0021203A[3] = {0}; /* D_L01_0021203A */

/* Starts with countdown bands holding limits periods and alternating colors. */
CountdownBandStorage hud_countdown_bands[1] = {
#include "data_inc/D_L01_00212040.inc"
};

/* Jump table of a switch in UpdateOverlayScreens. */
u32 switch_update_overlay_screens[56] = {
#include "data_inc/D_L16_001C7060.inc"
};

/* Formats two fields for the message panel. */
char pal_hud_message_format[5] = {
#include "data_inc/D_PAL_L01_00215E10.inc"
};
