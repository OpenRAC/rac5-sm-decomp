/* Frames left before the idle action on the main menu. */
s32 frontend_menu_idle_frames[1] = {
#include "data_inc/D_FE_00030630.inc"
};

/* Changes the queued state once after a movie. */
s32 frontend_second_title_pending[1] = {0}; /* D_FE_00030634 */

MenuItem frontend_main_menu_item_1[1] = {
#include "data_inc/D_FE_00030638.inc"
};

MenuItem frontend_main_menu_item_2[1] = {
#include "data_inc/D_FE_00030808.inc"
};

MenuItem frontend_main_menu_item_3[1] = {
#include "data_inc/D_FE_000308F0.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress frontend_main_menu_pointers[4] = {
#include "data_inc/D_FE_000309D8.inc"
};

u32 D_FE_000309E8[2] = {0}; /* D_FE_000309E8 */

/* The main menu uses the selected item to dispatch an action. */
PauseMenu frontend_main_menu[1] = {
#include "data_inc/D_FE_000309F0.inc"
};

/* Restarts the idle countdown after input or a state change. */
u8 frontend_reset_idle[1] = {0}; /* D_FE_00030A98 */

MenuItem frontend_selection_menu_item_0[1] = {
#include "data_inc/D_FE_00030AA8.inc"
};

MenuItem frontend_selection_menu_item_1[1] = {
#include "data_inc/D_FE_00030B90.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress frontend_selection_menu_pointers[2] = {
#include "data_inc/D_FE_00030C78.inc"
};

u32 D_FE_00030C80[2] = {0}; /* D_FE_00030C80 */

/* The selection menu renders its scroll bar and cursor. The last bytes are unidentified. */
SelectionMenuStorage frontend_selection_menu[1] = {
#include "data_inc/D_FE_00030C88.inc"
};

/* Storage supplied when building the level selection menu. */
u8 frontend_level_menu_buffer[4096] = {0}; /* D_FE_00030D38 */

/* Message key formatted once and then cleared. */
s32 frontend_level_menu_text_key[1] = {0}; /* D_FE_00031D38 */

u32 D_FE_00031D3C[1] = {0}; /* D_FE_00031D3C */

/* The level menu walks pairs of words. The trailing bytes are unidentified. */
LevelMenuList frontend_level_menu_entries[1] = {
#include "data_inc/D_FE_00031D40.inc"
};

MenuItem frontend_options_volume_0_item[1] = {
#include "data_inc/D_FE_00031EA8.inc"
};

MenuItem frontend_options_volume_1_item[1] = {
#include "data_inc/D_FE_00031F90.inc"
};

MenuItem frontend_options_help_text_item[1] = {
#include "data_inc/D_FE_00032078.inc"
};

MenuItem frontend_options_help_voice_item[1] = {
#include "data_inc/D_FE_00032160.inc"
};

MenuItem frontend_options_widescreen_item[1] = {
#include "data_inc/D_FE_00032248.inc"
};

MenuItem frontend_options_progressive_scan_item[1] = {
#include "data_inc/D_FE_00032330.inc"
};

MenuItem frontend_options_sound_mode_item[1] = {
#include "data_inc/D_FE_00032418.inc"
};

/* Selects the active dialog during option changes. */
u32 title_options_dialog_state[1] = {0}; /* D_FE_000325D0 */

/* Countdown converted to seconds for the confirmation text. */
u32 options_dialog_ticks[1] = {0}; /* D_FE_000325D4 */

/* Ticks since the last volume preview. */
u16 options_volume_ticks[1] = {0}; /* D_FE_000325D8 */

u16 D_FE_000325DA[3] = {0}; /* D_FE_000325DA */

/* Jump table of a switch in UpdatePrompt. */
u32 switch_update_prompt[7] = {
#include "data_inc/D_FE_00107B50.inc"
};

u32 D_FE_00107B6C[1] = {0}; /* D_FE_00107B6C */

u8 D_FE_00108E4D[3] = {0}; /* D_FE_00108E4D */

/* Drawn above the developer level selection. */
char cheat_level_select_prompt[45] = {
#include "data_inc/D_FE_00108E50.inc"
};

u8 D_FE_00108E7D[3] = {0}; /* D_FE_00108E7D */

char level_menu_text_4[19] = {
#include "data_inc/D_FE_00108EA0.inc"
};

u8 D_FE_00108EB3[5] = {0}; /* D_FE_00108EB3 */

char level_menu_text_8[19] = {
#include "data_inc/D_FE_00108ED0.inc"
};

u8 D_FE_00108EE3[5] = {0}; /* D_FE_00108EE3 */

u32 D_FE_00108F1C[1] = {0}; /* D_FE_00108F1C */

char level_menu_text_13[32] = {
#include "data_inc/D_FE_00108F20.inc"
};

char level_menu_text_14[25] = {
#include "data_inc/D_FE_00108F40.inc"
};

/* Jump table of a switch in UpdateOptionsScreen. */
u32 switch_update_options_screen[] = {
#include "data_inc/D_FE_00109000.inc"
};

/* Menu setup copies the empty description and uses its first byte to clear text. */
char menu_empty_text[184] = {
#include "data_inc/D_FE_00109BE8.inc"
};

MenuItem pal_frontend_options_volume_0_item[1] = {
#include "data_inc/D_PAL_FE_00033098.inc"
};

MenuItem pal_frontend_options_volume_1_item[1] = {
#include "data_inc/D_PAL_FE_00033180.inc"
};

MenuItem pal_frontend_options_help_text_item[1] = {
#include "data_inc/D_PAL_FE_00033268.inc"
};

MenuItem pal_frontend_options_help_voice_item[1] = {
#include "data_inc/D_PAL_FE_00033350.inc"
};

MenuItem pal_frontend_options_widescreen_item[1] = {
#include "data_inc/D_PAL_FE_00033438.inc"
};

MenuItem pal_frontend_options_sound_mode_item[1] = {
#include "data_inc/D_PAL_FE_00033520.inc"
};

DataAddress pal_frontend_prompt_switch[7] = {
#include "data_inc/D_PAL_FE_000C85D0.inc"
};

u32 D_PAL_FE_000C85EC[1] = {0}; /* D_PAL_FE_000C85EC */

/* Formats two fields before measuring the menu entry width. */
char pal_menu_entry_format[5] = {
#include "data_inc/D_PAL_FE_000C85F0.inc"
};

u8 D_PAL_FE_000C85F5[11] = {0}; /* D_PAL_FE_000C85F5 */

DataAddress pal_frontend_window_switch[7] = {
#include "data_inc/D_PAL_FE_000C8600.inc"
};

u32 D_PAL_FE_000C9BFC[1] = {0}; /* D_PAL_FE_000C9BFC */
