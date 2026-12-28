/* Enables movie processing after the open step. */
u8 movie_request_pending[1] = {0}; /* D_L01_001F3ED0 */

/* Set on open and cleared when the movie closes. */
u8 movie_request_active[1] = {0}; /* D_L01_001F3ED1 */

/* Holds playback until the screen fade finishes. */
u8 movie_wait_for_fade[1] = {0}; /* D_L01_001F3ED2 */

/* Selects cached playback when a callback is present. */
u8 movie_use_buffer_cache[1] = {0}; /* D_L01_001F3ED3 */

/* Argument passed back to the movie opener on retry. */
u8 movie_reopen_flag[1] = {0}; /* D_L01_001F3ED4 */

/* Countdown decremented during movie updates. */
s32 movie_delay_ticks[1] = {0}; /* D_L01_001F3EE0 */

/* Prevents repeating the callback for an open movie. */
u8 movie_callback_sent[1] = {0}; /* D_L01_001F3EE5 */

/* Stops the open wait when playback becomes inactive or is cancelled. */
u8 movie_wait_cancelled[1] = {0}; /* D_L01_001F3EE7 */

/* Requests another open when playback becomes active again. */
u8 movie_reopen_pending[1] = {0}; /* D_L01_001F3EE8 */

/* Callback address used after playback. */
u32 movie_completion_callback[1] = {0}; /* D_L01_001F3F68 */

/* Callback address used when the movie is ready. */
u32 movie_ready_callback[1] = {0}; /* D_L01_001F3F6C */

/* Argument passed to both movie callbacks. */
s32 movie_callback_context[1] = {0}; /* D_L01_001F3F70 */

/* Set on open and cleared after closing the decoder. */
s32 movie_open_state[1] = {0}; /* D_L01_001F3F8C */

/* Cleared before playback and set after the completion callback. */
u8 secondary_movie_complete[1] = {0}; /* D_L01_002003AC */
