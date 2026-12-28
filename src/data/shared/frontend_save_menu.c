/* Color blend updated for the save slot display. */
UiColorFade save_slot_fade[1] = {
#include "data_inc/D_L01_00200BD8.inc"
};

/* Menu state restored after the prompt. */
s32 card_prompt_return_state[1] = {
#include "data_inc/D_L01_00200C14.inc"
};

/* Passed to the state machine after list input. */
s32 save_menu_next_state[1] = {0}; /* D_L01_00200C2C */
