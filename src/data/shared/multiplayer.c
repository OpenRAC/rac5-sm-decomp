/* Multiplayer setup passes this short string to a helper. */
char D_L01_0020BF28[6] = {
#include "data_inc/D_L01_0020BF28.inc"
};

/* Selects the draw message in place of the winner name. */
u8 mp_result_draw[1] = {0}; /* D_L16_001B8371 */

/* Overrides the winner and draw messages. */
u8 mp_alternate_result_message[1] = {0}; /* D_L16_001B8373 */

/* The update decrements the first word while it is nonzero. */
u32 g_pLevelWadData[3] = {
#include "data_inc/D_L16_001B84EC.inc"
};

/* The first counter advances until input or a timeout. */
s32 D_L16_001B8518[4] = {
#include "data_inc/D_L16_001B8518.inc"
};

/* Icon identifiers shared by several menu captions. */
MatchIconList mp_menu_icons[1] = {
#include "data_inc/D_L16_001B9238.inc"
};

/* Icon list passed with the localized caption. */
MatchIconList D_L16_001B9248[1] = {
#include "data_inc/D_L16_001B9248.inc"
};

/* Icon identifiers drawn with skin menu text. */
MatchIconList mp_skin_page_icons[1] = {
#include "data_inc/D_L16_001B9298.inc"
};

/* Selects the next step of the menu update. */
u32 D_L16_001BA610[1] = {0}; /* D_L16_001BA610 */

/* Points to the menu entries and stores their count. */
MatchMenuCursor mp_profile_menu_cursor[1] = {
#include "data_inc/D_L16_001BAC50.inc"
};

/* Selection and colour state used by the statistics menu. */
MatchMenuState mp_stats_menu[1] = {
#include "data_inc/D_L16_001BBAD0.inc"
};

/* Counts occupied slots during the profile scan. */
s32 mp_used_profile_count[1] = {0}; /* D_L16_001BBB8C */

/* Cleared by the profile scan and tested by the menu. */
s32 D_L16_001BBB90[1] = {0}; /* D_L16_001BBB90 */

/* Display countdown for each score box. */
u32 mp_score_box_ticks[2] = {0}; /* D_L16_001BD4C0 */

/* Prevents repeated initialization in the alternate match mode. */
u8 D_L16_001BD6FC[1] = {0}; /* D_L16_001BD6FC */

/* Formats two localized strings together. */
char D_L16_001CFCA8[6] = {
#include "data_inc/D_L16_001CFCA8.inc"
};

/* Formats numeric settings for menu text. */
char mp_settings_number_format[3] = {
#include "data_inc/D_L16_001D0238.inc"
};

/* Formats localized settings as text. */
char mp_settings_label_format[3] = {
#include "data_inc/D_L16_001D0240.inc"
};

/* Notice used when the event player matches the display player. */
char mp_display_lead_notice[16] = {
#include "data_inc/D_L16_001D3660.inc"
};

/* Substitute text when the event player has no name. */
char mp_missing_display_name[8] = {0}; /* D_L16_001D3670 */

/* Passed with the movement state during the update. */
u32 D_L16_001D73A8[34] = {
#include "data_inc/D_L16_001D73A8.inc"
};
