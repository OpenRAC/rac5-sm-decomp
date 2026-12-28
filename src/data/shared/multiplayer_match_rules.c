/* Stops further leader changes after the result message starts. */
u8 mp_result_started[1] = {0}; /* D_L16_001B8350 */

/* Cleared when the message starts and set by the match rules. */
u8 mp_result_ready[1] = {0}; /* D_L16_001B8351 */

/* Match updates count down the delay set with the result message. */
s32 mp_result_message_ticks[1] = {0}; /* D_L16_001B835C */

/* Stops all sounds once as the result countdown expires. */
u8 mp_result_sounds_stopped[1] = {0}; /* D_L16_001B8360 */

/* Compared with elapsed time to end the round and announce time left. */
s32 mp_time_limit[1] = {0}; /* D_L16_001B8364 */

/* Prevents a repeat below ten seconds. */
u8 mp_ten_second_warning_sent[1] = {0}; /* D_L16_001B8374 */

/* Prevents a repeat below thirty seconds. */
u8 mp_thirty_second_warning_sent[1] = {0}; /* D_L16_001B8375 */

/* Message passed for each screen during the match update. */
char D_L16_001CF8D8[17] = {
#include "data_inc/D_L16_001CF8D8.inc"
};

/* Hint used for the thirty second warning. */
char mp_thirty_second_hint[18] = {
#include "data_inc/D_L16_001CF958.inc"
};

/* Hint used for the ten second warning. */
char mp_ten_second_hint[18] = {
#include "data_inc/D_L16_001CF970.inc"
};
