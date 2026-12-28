/* Toggles the HUD debug draw routine. */
u8 hud_debug_draw_enabled[1] = {0}; /* D_L01_001FBDE4 */

/* Enables drawing rows of character samples. */
u8 hud_show_glyph_test[1] = {0}; /* D_L01_001FBDE5 */

/* Enables the debug controls for selecting a HUD item. */
u8 hud_debug_input_enabled[1] = {0}; /* D_L01_001FBFD0 */

/* Enables the animated sprite test */
u8 hud_debug_sprite_enabled[1] = {0}; /* D_L01_001FC110 */

/* Cleared before starting the test gauge */
u8 hud_debug_gauge_request[1] = {0}; /* D_L01_001FC111 */

/* Cleared when starting the test countdown */
u8 hud_debug_timer_request[1] = {0}; /* D_L01_001FC112 */

/* Decremented while the menu test is active */
s32 hud_debug_countdown[1] = {0}; /* D_L01_001FC114 */

/* Countdown controlling the direction of the overlay fade */
u32 travel_overlay_timer[1] = {0}; /* D_L01_001FC154 */

/* Index advanced when appending a marker */
s32 travel_marker_count[1] = {0}; /* D_L01_001FC184 */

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

/* Selects the alternate fill color */
u8 blink_gauge_color_flag[1] = {0}; /* D_L01_001FC1AC */

/* First byte wrapped during the gauge update */
u8 D_L01_001FC1AD[7] = {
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

/* Custom label drawn below the gauge */
char target_gauge_text[128] = {0}; /* D_L01_001FC1D8 */

/* Selects the text buffer instead of a label identifier */
u8 target_gauge_custom_label[1] = {0}; /* D_L01_001FC258 */

/* Smoothed width of the main bar */
f32 target_gauge_width[1] = {0}; /* D_L01_001FC25C */

/* First float tracks the smoothed secondary bar width */
GaugeWidth target_gauge_secondary_width[1] = {
#include "data_inc/D_L01_001FC260.inc"
};

/* Countdown decremented before updating opacity */
u32 D_L01_001FC284[1] = {0}; /* D_L01_001FC284 */

/* Opacity stepped toward the upper or lower limit */
s32 D_L01_001FC288[1] = {0}; /* D_L01_001FC288 */

/* Countdown controlling a fade */
u32 pause_overlay_fade_timer[1] = {0}; /* D_L01_001FC364 */

/* Opacity stepped according to the countdown */
s32 pause_overlay_alpha[1] = {0}; /* D_L01_001FC368 */

/* Fade countdown by slot */
s32 player_overlay_fade_timer[2] = {0}; /* D_L01_001FC6B0 */

/* Fade level by slot */
s32 player_overlay_fade_level[3] = {
#include "data_inc/D_L01_001FC6B8.inc"
};

/* Countdown controlling the timer fade */
u32 hud_countdown_fade_timer[1] = {0}; /* D_L01_001FC6FC */

/* Blocks a new message while the countdown is nonzero */
s32 message_panel_delay[2] = {0}; /* D_L01_001FC7B8 */

/* Global sound pointer resolved on first use. */
u32 D_L01_00208960[1] = {0}; /* D_L01_00208960 */

/* First string in the HUD message request. */
char hud_message_first_string[11] = {
#include "data_inc/D_L01_002113E0.inc"
};

/* Second string in the HUD message request. */
char hud_message_second_string[20] = {
#include "data_inc/D_L01_002113F0.inc"
};

/* First word controls how long the counter remains visible. */
u32 mp_counter_ticks[4] = {
#include "data_inc/D_L16_001BD4B0.inc"
};
