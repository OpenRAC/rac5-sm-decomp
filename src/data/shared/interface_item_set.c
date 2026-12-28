/* Selects the transition phase and suppresses preview drawing during the change. */
s32 item_set_transition_state[1] = {0}; /* D_L01_00202C48 */

/* Updated by both fade directions. */
f32 item_set_fade[1] = {
#include "data_inc/D_L01_00202C4C.inc"
};

/* Caches the current item across a transition. */
u32 item_set_current_entry[1] = {0}; /* D_L01_00202C50 */

/* Supplies the translation components of the model matrix. */
Vec3 armor_preview_translation[1] = {
#include "data_inc/D_L01_00202C88.inc"
};
