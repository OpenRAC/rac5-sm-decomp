/* First badge caption when unselected. */
MatchIconList mp_badge_icons[1] = {
#include "data_inc/D_L16_001B9258.inc"
};

/* First badge caption when selected. */
MatchIconList mp_badge_selected_icons[1] = {
#include "data_inc/D_L16_001B9268.inc"
};

/* Second badge caption when unselected. */
MatchIconList mp_badge_alt_icons[1] = {
#include "data_inc/D_L16_001B9278.inc"
};

/* Second badge caption when selected. */
MatchIconList mp_badge_alt_selected_icons[1] = {
#include "data_inc/D_L16_001B9288.inc"
};

/* Sets the duration of the badge scroll in either direction. */
f32 mp_skin_slide_duration[1] = {
#include "data_inc/D_L16_001BBB7C.inc"
};

/* Signed scroll timer that approaches zero. */
f32 mp_skin_slide_timer[1] = {0}; /* D_L16_001BBB84 */

/* Profile selection state passed to the menu handlers. */
s32 mp_profile_menu[3] = {
#include "data_inc/D_L16_001BBF58.inc"
};
