/* Set and cleared by input index in quick select. */
u8 multiplayer_quick_select_flags[2] = {0}; /* D_L16_001AF4A0 */

/* Enables setting the quick select flag for the current input. */
u8 multiplayer_quick_select_enabled[1] = {
#include "data_inc/D_L16_001AF4A2.inc"
};
