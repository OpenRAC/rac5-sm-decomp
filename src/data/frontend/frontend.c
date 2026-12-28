/* Current state of the startup and menu dispatcher. */
s32 frontend_state[1] = {
#include "data_inc/D_FE_00030574.inc"
};

/* State entered by the continuation step. */
s32 frontend_queued_state[1] = {
#include "data_inc/D_FE_00030578.inc"
};

/* State entered when the fade to black finishes. */
s32 frontend_after_fade_state[1] = {
#include "data_inc/D_FE_0003057C.inc"
};

/* Selects which menu to draw during a fade. */
s32 frontend_fade_draw_state[1] = {0}; /* D_FE_00030580 */

/* Guards setup and cleanup while checking the card. */
u8 frontend_card_check_active[1] = {0}; /* D_FE_00030584 */

/* Color animation sampled for the main menu each frame. */
UiColorFade frontend_primary_fade[1] = {
#include "data_inc/D_FE_000305B8.inc"
};

/* Second color animation advanced by the front end. */
UiColorFade frontend_secondary_fade[1] = {
#include "data_inc/D_FE_000305E0.inc"
};

/* Third color animation advanced by the front end. */
UiColorFade frontend_third_fade[1] = {
#include "data_inc/D_FE_00030608.inc"
};

/* Frames left before the idle action on the main menu. */
s32 frontend_menu_idle_frames[1] = {
#include "data_inc/D_FE_00030630.inc"
};

/* Changes the queued state once after a movie. */
s32 D_FE_00030634[1] = {0}; /* D_FE_00030634 */

/* Menu entry enabled or disabled according to card status. */
u32 frontend_card_menu_entry[58] = {
#include "data_inc/D_FE_00030720.inc"
};

/* Start of the menu holding entry addresses and the selected index. */
u32 frontend_main_menu[1] = {
#include "data_inc/D_FE_000309F0.inc"
};

/* Restarts the idle countdown after input or a state change. */
u8 frontend_reset_idle[1] = {0}; /* D_FE_00030A98 */

/* First word records the state compared at the next update. */
s32 frontend_previous_state[3] = {
#include "data_inc/D_FE_00030A9C.inc"
};

/* Copied into a bounded field during card handling. */
char card_fallback_name[10] = {
#include "data_inc/D_FE_00108A88.inc"
};

/* Card error dialog text. */
char card_error_message[26] = {
#include "data_inc/D_FE_00108A98.inc"
};

/* Prompt to format a card. */
char card_format_prompt[33] = {
#include "data_inc/D_FE_00108AB8.inc"
};

/* Prompt to create a save on the card. */
char card_create_save_prompt[48] = {
#include "data_inc/D_FE_00108AE0.inc"
};

/* Status shown while formatting the card. */
char card_format_status[11] = {
#include "data_inc/D_FE_00108B10.inc"
};

/* Status shown while creating the save. */
char card_create_save_status[19] = {
#include "data_inc/D_FE_00108B20.inc"
};

/* Prompt shown when card space runs out. */
char card_space_prompt[82] = {
#include "data_inc/D_FE_00108B38.inc"
};
