/* Selects the initial page of the save slot list. */
s32 save_menu_page_mode[1] = {0}; /* D_FE_00030428 */

/* Passed to the memory card header write mode setter. */
u8 save_menu_header_only[1] = {0}; /* D_FE_0003043A */

u8 D_FE_0003043B[1] = {0}; /* D_FE_0003043B */

/* Cleared when leaving the memory card menu. */
s32 frontend_card_cleanup_word_0[1] = {0}; /* D_FE_0003043C */

/* Cleared when leaving the memory card menu. */
s32 frontend_card_cleanup_word_1[1] = {0}; /* D_FE_00030440 */

/* Callback address used on exit after confirmation. */
u32 save_menu_confirm_callback[1] = {0}; /* D_FE_00030444 */

/* Callback address used on exit without confirmation. */
u32 save_menu_other_callback[1] = {0}; /* D_FE_00030448 */

/* Current page used by slot navigation and drawing. */
s32 save_slot_page[1] = {0}; /* D_FE_000304AC */

/* Set and cleared by the save menu handlers. */
u8 frontend_card_prompt_reset_flag[1] = {0}; /* D_FE_000304B1 */

u8 D_FE_000304B3[5] = {0}; /* D_FE_000304B3 */

/* The save menu scans these pointers to the null entry. */
DataAddress save_menu_state_list[34] = {
#include "data_inc/D_FE_000304B8.inc"
};

/* First byte set on menu entry and cleared on exit. */
u8 title_save_menu_active[52] = {
#include "data_inc/D_FE_00030540.inc"
};

/* Guards setup and cleanup while checking the card. */
u8 frontend_card_check_active[1] = {0}; /* D_FE_00030584 */

/* Menu entry enabled or disabled according to card status. */
u32 frontend_card_menu_entry[58] = {
#include "data_inc/D_FE_00030720.inc"
};

/* Copied into a bounded field during card handling. */
char card_fallback_name[10] = {
#include "data_inc/D_FE_00108A88.inc"
};

u16 D_FE_00108A92[3] = {0}; /* D_FE_00108A92 */

/* Card error dialog text. */
char card_error_message[26] = {
#include "data_inc/D_FE_00108A98.inc"
};

u16 D_FE_00108AB2[3] = {0}; /* D_FE_00108AB2 */

/* Prompt to format a card. */
char card_format_prompt[33] = {
#include "data_inc/D_FE_00108AB8.inc"
};

u8 D_FE_00108AD9[7] = {0}; /* D_FE_00108AD9 */

/* Prompt to create a save on the card. */
char card_create_save_prompt[48] = {
#include "data_inc/D_FE_00108AE0.inc"
};

/* Status shown while formatting the card. */
char card_format_status[11] = {
#include "data_inc/D_FE_00108B10.inc"
};

u8 D_FE_00108B1B[5] = {0}; /* D_FE_00108B1B */

/* Status shown while creating the save. */
char card_create_save_status[19] = {
#include "data_inc/D_FE_00108B20.inc"
};

u8 D_FE_00108B33[5] = {0}; /* D_FE_00108B33 */

/* Prompt shown when card space runs out. */
char card_space_prompt[82] = {
#include "data_inc/D_FE_00108B38.inc"
};

u16 D_FE_00108B8A[3] = {0}; /* D_FE_00108B8A */

u32 D_FE_00108B90[54] = {
#include "data_inc/D_FE_00108B90.inc"
};

u32 D_FE_00108C68[2] = {0}; /* D_FE_00108C68 */
