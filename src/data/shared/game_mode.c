/* Display update saves this value and passes it back after processing the mode. */
u32 D_L01_001EF3F4[1] = {0}; /* D_L01_001EF3F4 */

/* Countdown reset on activity. */
u32 frontend_idle_ticks[1] = {
#include "data_inc/D_L01_001EF3FC.inc"
};

/* Set at frame start and cleared before the memory card test. */
u8 D_L01_001EF40D[1] = {0}; /* D_L01_001EF40D */

/* Selects the sound update using the same matrix for both arguments. */
u8 D_L01_001EF40E[1] = {0}; /* D_L01_001EF40E */

/* Frame update counts down to the mode check. */
s32 mode_change_delay[1] = {0}; /* D_L01_001EF410 */

/* Supplied when opening the sound test screen. */
s32 sound_test_argument[1] = {0}; /* D_L01_001EF414 */

/* Cleared after accepting or cancelling the first request. */
u8 confirmation_pending[1] = {0}; /* D_L01_001F4498 */

/* Checked after the first request and cleared on acceptance. */
u8 alternate_confirmation_pending[11] = {
#include "data_inc/D_L01_001F4499.inc"
};

/* Frame timing checks this flag before wrapping the clock. */
u8 D_L01_001F4534[1] = {0}; /* D_L01_001F4534 */

/* Consumed by the timer to suppress one frame step. */
u8 skip_frame_step[26] = {
#include "data_inc/D_L01_001F4535.inc"
};

/* First feedback strength eased toward its target */
f32 option_fade_first[1] = {0}; /* D_L01_001F61EC */

/* Second feedback strength eased toward its target */
f32 option_fade_second[1] = {0}; /* D_L01_001F61F0 */

/* Third feedback strength eased toward its target */
f32 option_fade_third[1] = {0}; /* D_L01_001F61F4 */

/* Fourth feedback strength eased toward its target */
f32 option_fade_fourth[1] = {0}; /* D_L01_001F61F8 */

/* Leading byte toggled during the shadow pass */
u8 D_L01_001F626C[8] = {
#include "data_inc/D_L01_001F626C.inc"
};
