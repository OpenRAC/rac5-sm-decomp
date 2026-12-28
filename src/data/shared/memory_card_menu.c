/* Selected slot wrapped by save menu navigation. */
s32 save_menu_slot[1] = {0}; /* D_L01_00200B9C */

/* Selects a different starting state and card handling path. */
u8 save_menu_alternate_path[1] = {0}; /* D_L01_00200BB0 */

/* Cleared on the early return from memory card setup. */
u8 save_menu_skip_setup[1] = {0}; /* D_L01_00200BC8 */

/* Set when a save prompt requests a screen change. */
u8 save_menu_transition_requested[1] = {0}; /* D_L01_00200BD0 */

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

/* Address of the notice selected by the slot handler. */
u32 save_slot_notice_text[1] = {0}; /* D_L01_00200C24 */

/* Menu state selected according to whether a save exists. */
s32 save_slot_notice_state[1] = {
#include "data_inc/D_L01_00200C28.inc"
};

/* Card status bit selecting the warning text and subsequent menu state. */
u8 save_prompt_card_flag[1] = {0}; /* D_L01_00200C30 */

/* Set after the card request and tested by the next state. */
u8 save_menu_card_requested[1] = {0}; /* D_L01_00200C32 */

/* First byte enables reporting card status through message boxes. */
u8 memory_card_messages_enabled[12] = {
#include "data_inc/D_L01_00207058.inc"
};
