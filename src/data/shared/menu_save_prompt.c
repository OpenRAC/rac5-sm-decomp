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

/* Caps the prompt opacity. */
s32 save_prompt_max_alpha[1] = {
#include "data_inc/D_L01_0020682C.inc"
};

/* Advances each update and is passed to the drawing call. */
f32 save_prompt_phase[1] = {0}; /* D_L01_00206830 */

/* Counts down before the prompt polls the save state. */
u32 save_prompt_start_delay[29] = {
#include "data_inc/D_L01_00206848.inc"
};
