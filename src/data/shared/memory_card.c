/* Allows a memory card request when leaving for another level. */
u8 level_exit_card_request_enabled[1] = {
#include "data_inc/D_L01_001EF41C.inc"
};

u32 mcpi_mailbox_id[1] = {0}; /* D_L01_001F4358 */

/* Supplies storage for the panel listing available slots. */
u8 slot_panel[4112] = {
#include "data_inc/D_L01_001FF008.inc"
};

/* Selected slot wrapped by save menu navigation. */
s32 save_menu_slot[1] = {0}; /* D_L01_00200B9C */

/* Selects the title and drawing path for the save page. */
s32 save_slot_page_mode[1] = {0}; /* D_L01_00200BA0 */

/* Cleared during save menu reset. */
s32 save_menu_transition_word_0[1] = {0}; /* D_L01_00200BA4 */

/* Cleared during save menu reset. */
s32 save_menu_transition_word_1[1] = {0}; /* D_L01_00200BA8 */

/* Released and cleared when present. */
s32 save_menu_pending_handle[1] = {0}; /* D_L01_00200BAC */

/* Selects a different starting state and card handling path. */
u8 save_menu_alternate_path[1] = {0}; /* D_L01_00200BB0 */

/* Selects the exit callback after the first answer is chosen. */
u8 save_menu_confirmed[1] = {0}; /* D_L01_00200BB1 */

/* Passed to the memory card header mode setter. */
u8 save_header_only[1] = {0}; /* D_L01_00200BB2 */

u8 D_L01_00200BB3[1] = {0}; /* D_L01_00200BB3 */

/* Cleared during save menu cleanup. */
s32 D_L01_00200BB4[1] = {0}; /* D_L01_00200BB4 */

/* Cleared during save menu cleanup. */
s32 D_L01_00200BB8[1] = {0}; /* D_L01_00200BB8 */

/* Called on the flagged exit path before both callbacks are cleared. */
u32 save_menu_first_exit_callback[1] = {0}; /* D_L01_00200BBC */

/* Called on the alternate exit path before both callbacks are cleared. */
u32 save_menu_second_exit_callback[1] = {0}; /* D_L01_00200BC0 */

/* Callback address checked before a memory card request. */
u32 save_menu_card_callback[1] = {0}; /* D_L01_00200BC4 */

/* Cleared on the early return from memory card setup. */
u8 save_menu_skip_setup[1] = {0}; /* D_L01_00200BC8 */

u8 D_L01_00200BC9[7] = {0}; /* D_L01_00200BC9 */

/* Set when a save prompt requests a screen change. */
u8 save_menu_transition_requested[1] = {0}; /* D_L01_00200BD0 */

u8 D_L01_00200BD1[7] = {0}; /* D_L01_00200BD1 */

/* Color blend updated for the save slot display. */
UiColorFade save_slot_fade[1] = {
#include "data_inc/D_L01_00200BD8.inc"
};

/* Address of the question string shown by the card prompt. */
u32 card_prompt_question[1] = {0}; /* D_L01_00200C00 */

/* Address of the first choice shown by the card prompt. */
u32 card_prompt_first_answer[1] = {0}; /* D_L01_00200C04 */

/* Address of the second choice shown by the card prompt. */
u32 card_prompt_second_answer[1] = {0}; /* D_L01_00200C08 */

/* Answer returned by the card prompt. */
s32 card_prompt_selection[1] = {0}; /* D_L01_00200C0C */

/* Enables dismissal when the card disappears. */
u8 card_prompt_guard[1] = {0}; /* D_L01_00200C10 */

u8 D_L01_00200C11[3] = {0}; /* D_L01_00200C11 */

/* Menu state restored after the prompt. */
s32 card_prompt_return_state[1] = {
#include "data_inc/D_L01_00200C14.inc"
};

/* Address passed as the question to the dialog builder. */
u32 card_dialog_question[1] = {0}; /* D_L01_00200C18 */

/* Address passed as the first answer to the dialog builder. */
u32 card_dialog_first_answer[1] = {0}; /* D_L01_00200C1C */

/* Address passed as the second answer to the dialog builder. */
u32 card_dialog_second_answer[1] = {0}; /* D_L01_00200C20 */

/* Address of the notice selected by the slot handler. */
u32 save_slot_notice_text[1] = {0}; /* D_L01_00200C24 */

/* Menu state selected according to whether a save exists. */
s32 save_slot_notice_state[1] = {
#include "data_inc/D_L01_00200C28.inc"
};

/* Passed to the state machine after list input. */
s32 save_menu_next_state[1] = {0}; /* D_L01_00200C2C */

/* Card status bit selecting the warning text and subsequent menu state. */
u8 save_prompt_card_flag[1] = {0}; /* D_L01_00200C30 */

/* Cleared at the start of the buffer. */
u8 D_L01_00200C31[1] = {0}; /* D_L01_00200C31 */

/* Set after the card request and tested by the next state. */
u8 save_menu_card_requested[1] = {0}; /* D_L01_00200C32 */

u8 D_L01_00200C33[5] = {0}; /* D_L01_00200C33 */

/* Passed by address during save menu setup. */
s32 save_menu_word_list[1] = {
#include "data_inc/D_L01_00200C38.inc"
};

u32 D_L01_00200C3C[1] = {
#include "data_inc/D_L01_00200C3C.inc"
};

u32 D_L01_00200C40[1] = {
#include "data_inc/D_L01_00200C40.inc"
};

u32 D_L01_00200C44[1] = {
#include "data_inc/D_L01_00200C44.inc"
};

u32 D_L01_00200C48[1] = {
#include "data_inc/D_L01_00200C48.inc"
};

u32 D_L01_00200C4C[1] = {
#include "data_inc/D_L01_00200C4C.inc"
};

u32 D_L01_00200C50[1] = {
#include "data_inc/D_L01_00200C50.inc"
};

u32 D_L01_00200C54[1] = {
#include "data_inc/D_L01_00200C54.inc"
};

u32 D_L01_00200C58[1] = {
#include "data_inc/D_L01_00200C58.inc"
};

u32 D_L01_00200C5C[1] = {
#include "data_inc/D_L01_00200C5C.inc"
};

u32 D_L01_00200C60[1] = {
#include "data_inc/D_L01_00200C60.inc"
};

u32 D_L01_00200C64[1] = {
#include "data_inc/D_L01_00200C64.inc"
};

u32 D_L01_00200C68[1] = {
#include "data_inc/D_L01_00200C68.inc"
};

u32 D_L01_00200C6C[1] = {
#include "data_inc/D_L01_00200C6C.inc"
};

u32 D_L01_00200C70[1] = {
#include "data_inc/D_L01_00200C70.inc"
};

u32 D_L01_00200C74[1] = {
#include "data_inc/D_L01_00200C74.inc"
};

u32 D_L01_00200C78[1] = {
#include "data_inc/D_L01_00200C78.inc"
};

u32 D_L01_00200C7C[1] = {
#include "data_inc/D_L01_00200C7C.inc"
};

u32 D_L01_00200C80[1] = {
#include "data_inc/D_L01_00200C80.inc"
};

u32 D_L01_00200C84[1] = {
#include "data_inc/D_L01_00200C84.inc"
};

u32 D_L01_00200C88[1] = {
#include "data_inc/D_L01_00200C88.inc"
};

u32 D_L01_00200C8C[1] = {
#include "data_inc/D_L01_00200C8C.inc"
};

u32 D_L01_00200C90[1] = {
#include "data_inc/D_L01_00200C90.inc"
};

u32 D_L01_00200C94[1] = {
#include "data_inc/D_L01_00200C94.inc"
};

u32 D_L01_00200C98[1] = {
#include "data_inc/D_L01_00200C98.inc"
};

u32 D_L01_00200C9C[1] = {
#include "data_inc/D_L01_00200C9C.inc"
};

u32 D_L01_00200CA0[1] = {
#include "data_inc/D_L01_00200CA0.inc"
};

u32 D_L01_00200CA4[1] = {
#include "data_inc/D_L01_00200CA4.inc"
};

u32 D_L01_00200CA8[1] = {
#include "data_inc/D_L01_00200CA8.inc"
};

u32 D_L01_00200CAC[1] = {
#include "data_inc/D_L01_00200CAC.inc"
};

u32 D_L01_00200CB0[1] = {
#include "data_inc/D_L01_00200CB0.inc"
};

u32 D_L01_00200CB4[1] = {
#include "data_inc/D_L01_00200CB4.inc"
};

u32 D_L01_00200CB8[1] = {
#include "data_inc/D_L01_00200CB8.inc"
};

u32 D_L01_00200CBC[1] = {0}; /* D_L01_00200CBC */

/* Set during memory card setup and cleared on exit. */
u8 save_menu_active[12] = {
#include "data_inc/D_L01_00200CC0.inc"
};

/* Set and cleared by the menu frame handlers. */
u8 main_menu_save_pending[1] = {0}; /* D_L01_00200CDC */

/* Tracks the pending card prompt and its acceptance. */
u32 main_menu_card_confirmation[1] = {0}; /* D_L01_00200CE4 */

/* Stores a return value during the menu transition. */
u32 main_menu_card_snapshot[1] = {0}; /* D_L01_00201238 */

/* Caches the localized string address for the prompt. */
u32 save_prompt_text[1] = {0}; /* D_L01_0020681C */

/* Counts down until the prompt starts fading out. */
u32 save_prompt_ticks[1] = {0}; /* D_L01_00206820 */

/* Supplies the alpha channel of the prompt colors. */
u32 save_prompt_alpha[1] = {0}; /* D_L01_00206824 */

/* Subtracted from alpha when the countdown ends. */
u8 save_prompt_fade_out_step[1] = {
#include "data_inc/D_L01_00206828.inc"
};

/* Added to alpha while the countdown runs. */
u8 save_prompt_fade_in_step[1] = {
#include "data_inc/D_L01_00206829.inc"
};

u16 D_L01_0020682A[1] = {0}; /* D_L01_0020682A */

/* Caps the prompt opacity. */
s32 save_prompt_max_alpha[1] = {
#include "data_inc/D_L01_0020682C.inc"
};

/* Advances each update and is passed to the drawing call. */
f32 save_prompt_phase[1] = {0}; /* D_L01_00206830 */

u32 D_L01_00206834[1] = {0}; /* D_L01_00206834 */

/* Supplies the two rectangle identifiers used for the overlay. */
s32 save_prompt_rectangles[4] = {
#include "data_inc/D_L01_00206838.inc"
};

/* Counts down before the prompt polls the save state. */
u32 save_prompt_start_delay[29] = {
#include "data_inc/D_L01_00206848.inc"
};

/* Address of the state holding card activity and request data. */
u32 memory_card_state_address[1] = {0}; /* D_L01_0020704C */

/* Enables queuing a request for later processing. */
u8 memory_card_defer_requests[1] = {0}; /* D_L01_00207050 */

/* Prevents queuing a second deferred request. */
u8 memory_card_request_pending[1] = {0}; /* D_L01_00207051 */

u16 D_L01_00207052[1] = {0}; /* D_L01_00207052 */

/* Argument saved for the deferred request. */
s32 memory_card_request_argument[1] = {0}; /* D_L01_00207054 */

/* First byte enables reporting card status through message boxes. */
u8 memory_card_messages_enabled[12] = {
#include "data_inc/D_L01_00207058.inc"
};

/* Submitted with the inner quad. */
u32 blaster_card_inner_descriptor[1] = {
#include "data_inc/D_L01_0020721C.inc"
};

/* Submitted with the white quad. */
u32 blaster_card_white_descriptor[1] = {
#include "data_inc/D_L01_00207220.inc"
};

/* Jump table of a switch in RequestSaveSlotPictures. */
u32 switch_request_save_slot_pictures[10] = {
#include "data_inc/D_L01_002132B0.inc"
};

/* Formats the label with hours and minutes. */
char save_time_format[12] = {
#include "data_inc/D_L01_002132D8.inc"
};

u32 D_L01_002132E4[1] = {0}; /* D_L01_002132E4 */

/* Formats a labelled date with three fields. */
char save_date_format[17] = {
#include "data_inc/D_L01_002132E8.inc"
};

u8 D_L01_002132F9[7] = {0}; /* D_L01_002132F9 */

/* Copies a localized label into the save line. */
char save_label_format[3] = {
#include "data_inc/D_L01_00213300.inc"
};

u8 D_L01_00213303[5] = {0}; /* D_L01_00213303 */

/* Inserts a space in the save details. */
char save_detail_space[2] = {
#include "data_inc/D_L01_00213308.inc"
};

u16 D_L01_0021330A[3] = {0}; /* D_L01_0021330A */

/* Formats a label and challenge count. */
char save_challenge_format[6] = {
#include "data_inc/D_L01_00213310.inc"
};

u16 D_L01_00213316[1] = {0}; /* D_L01_00213316 */

/* Formats the bolt count before its label. */
char save_bolts_format[5] = {
#include "data_inc/D_L01_00213318.inc"
};

u8 D_L01_0021331D[3] = {0}; /* D_L01_0021331D */

/* Package path passed to both slot loads. */
char save_slot_package_path[24] = {
#include "data_inc/D_L01_00213320.inc"
};

/* Jump table of a switch in UpdateSaveDialog. */
u32 switch_update_save_dialog[11] = {
#include "data_inc/D_L16_001C8950.inc"
};

/* Jump table of a switch in UpdateSaveScreen. */
u32 switch_update_save_screen[5] = {
#include "data_inc/D_L16_001D0030.inc"
};
