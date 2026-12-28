/* Allows a memory card request when leaving for another level. */
u8 level_exit_card_request_enabled[1] = {
#include "data_inc/D_L01_001EF41C.inc"
};

/* Set and cleared by the menu frame handlers. */
u8 D_L01_00200CDC[1] = {0}; /* D_L01_00200CDC */

/* Selects transitions in the menu frame update. */
u32 D_L01_00200CE0[1] = {0}; /* D_L01_00200CE0 */

/* Tracks the pending card prompt and its acceptance. */
u32 main_menu_card_confirmation[1] = {0}; /* D_L01_00200CE4 */

/* Tested and reset by the menu frame update. */
s32 D_L01_00200CE8[1] = {0}; /* D_L01_00200CE8 */

/* Enables a conditional path in the menu frame update. */
u8 D_L01_00200CED[1] = {0}; /* D_L01_00200CED */

/* Input checks the current item and updates the menu result. */
MenuInputState main_list_menu[1] = {
#include "data_inc/D_L01_00201190.inc"
};

/* Stores a return value during the menu transition. */
s32 D_L01_00201238[1] = {0}; /* D_L01_00201238 */

/* Overrides the default destination once before being cleared. */
u32 main_menu_return_target[2] = {
#include "data_inc/D_L01_0020123C.inc"
};
