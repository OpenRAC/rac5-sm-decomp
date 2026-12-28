/* Movie playback saves the current subtitle reference when it changes. */
u32 movie_current_subtitle[1] = {0}; /* D_L01_001F3E7C */

/* Rectangle used to position and size the subtitle widget. */
MovieBounds movie_subtitle_bounds[1] = {
#include "data_inc/D_L01_001F3E88.inc"
};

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

/* Enables recording the subtitle line after playback. */
u8 movie_record_line[1] = {0}; /* D_L01_001F3ED5 */

u16 D_L01_001F3ED6[1] = {0}; /* D_L01_001F3ED6 */

/* Line within the subtitle section for the current movie. */
s32 movie_subtitle_line[1] = {
#include "data_inc/D_L01_001F3ED8.inc"
};

/* Section passed to the subtitle lookup for each frame. */
s32 movie_subtitle_section[1] = {
#include "data_inc/D_L01_001F3EDC.inc"
};

/* Countdown decremented during movie updates. */
s32 movie_delay_ticks[1] = {0}; /* D_L01_001F3EE0 */

/* Gates closing the file during request cleanup. */
u8 movie_close_pending[1] = {0}; /* D_L01_001F3EE4 */

/* Prevents repeating the callback for an open movie. */
u8 movie_callback_sent[1] = {0}; /* D_L01_001F3EE5 */

u8 movie_cancel_reset_flag[1] = {0}; /* D_L01_001F3EE6 */

/* Stops the open wait when playback becomes inactive or is cancelled. */
u8 movie_wait_cancelled[1] = {0}; /* D_L01_001F3EE7 */

/* Requests another open when playback becomes active again. */
u8 movie_reopen_pending[1] = {0}; /* D_L01_001F3EE8 */

u8 D_L01_001F3EE9[3] = {0}; /* D_L01_001F3EE9 */

/* Saved with the movie request and copied with its callback settings. */
s32 movie_request_argument_f[1] = {
#include "data_inc/D_L01_001F3EEC.inc"
};

/* Set when a requested fade reaches black. */
u8 movie_skipped[1] = {0}; /* D_L01_001F3EF0 */

u8 D_L01_001F3EF1[7] = {0}; /* D_L01_001F3EF1 */

/* The next flag bounds the space available to the movie name. */
char movie_filename[96] = {
#include "data_inc/D_L01_001F3EF8.inc"
};

/* Copy of the flag supplied when opening a movie. */
u8 movie_open_flag[1] = {0}; /* D_L01_001F3F58 */

/* Enables the brightness decrement during playback. */
u8 movie_fade_active[1] = {0}; /* D_L01_001F3F59 */

u16 D_L01_001F3F5A[1] = {0}; /* D_L01_001F3F5A */

/* Grayscale intensity clamped at black during the fade. */
s32 movie_brightness[1] = {
#include "data_inc/D_L01_001F3F5C.inc"
};

/* Brightness subtracted per fade step. */
s32 movie_fade_step[1] = {
#include "data_inc/D_L01_001F3F60.inc"
};

/* Gain applied to each movie audio track. */
f32 movie_track_volume[1] = {
#include "data_inc/D_L01_001F3F64.inc"
};

/* Callback address used after playback. */
u32 movie_completion_callback[1] = {0}; /* D_L01_001F3F68 */

/* Callback address used when the movie is ready. */
u32 movie_ready_callback[1] = {0}; /* D_L01_001F3F6C */

/* Argument passed to both movie callbacks. */
s32 movie_callback_context[1] = {0}; /* D_L01_001F3F70 */

/* Suppresses the input check for skipping a movie. */
s32 movie_skip_blocked[1] = {0}; /* D_L01_001F3F74 */

/* Address compared with the supplied movie name. */
u32 movie_skip_name_address[1] = {
#include "data_inc/D_L01_001F3F78.inc"
};

/* Number of outstanding movie buffer allocations. */
u32 movie_allocation_count[1] = {0}; /* D_L01_001F3F7C */

/* Start address saved on the first movie allocation. */
u32 movie_buffer_base[1] = {0}; /* D_L01_001F3F80 */

/* Upper address checked after each movie allocation. */
u32 movie_buffer_limit[1] = {0}; /* D_L01_001F3F84 */

/* Address returned by the movie decoder on open. */
u32 movie_bink_handle[1] = {0}; /* D_L01_001F3F88 */

/* Set on open and cleared after closing the decoder. */
s32 movie_open_state[1] = {0}; /* D_L01_001F3F8C */

/* Movie playback copies the leading count into the widget loop counter. */
u32 movie_widget_retry_limit[7] = {
#include "data_inc/D_L01_001F3F90.inc"
};

MenuItem options_subtitles_item[1] = {
#include "data_inc/D_L01_001FDB70.inc"
};

/* Cleared before playback and set after the completion callback. */
u8 secondary_movie_complete[1] = {0}; /* D_L01_002003AC */

u8 D_L01_002003AD[3] = {0}; /* D_L01_002003AD */

/* Called with the playback context when present. */
u32 secondary_movie_completion[1] = {0}; /* D_L01_002003B0 */

/* Saved and restored around movie playback. */
s32 secondary_movie_saved_subtitle_line[1] = {
#include "data_inc/D_L01_002003B4.inc"
};

/* Saved and restored around movie playback. */
s32 secondary_movie_saved_subtitle_section[1] = {
#include "data_inc/D_L01_002003B8.inc"
};

/* Copies a playback flag when saving the movie state. */
u8 secondary_movie_saved_reopen_flag[1] = {0}; /* D_L01_002003BC */

/* Supplies the first option after the movie path. */
u8 secondary_movie_saved_fade_wait[1] = {0}; /* D_L01_002003BD */

u16 D_L01_002003BE[1] = {0}; /* D_L01_002003BE */

/* Saved callback passed back to movie playback. */
u32 secondary_movie_saved_callback[1] = {0}; /* D_L01_002003C0 */

/* Saved context supplied to movie playback. */
u32 secondary_movie_saved_context[1] = {0}; /* D_L01_002003C4 */

/* Supplies the integer option following the movie context. */
s32 secondary_movie_saved_argument[1] = {
#include "data_inc/D_L01_002003C8.inc"
};

/* Supplies the last option to movie playback. */
u8 secondary_movie_saved_record_line[20] = {
#include "data_inc/D_L01_002003CC.inc"
};

/* The collection scans movie identifiers and reads the matching entry. The trailing bytes are unidentified. */
CollectionMovieList collection_movie_entries[1] = {
#include "data_inc/D_L01_00202E18.inc"
};

/* Multiplies the text length to determine display time. */
f32 subtitle_time_per_character[1] = {
#include "data_inc/D_L01_002067FC.inc"
};

/* Set when the current subtitle is returned in one piece. */
u8 subtitle_show_whole[1] = {0}; /* D_L01_00206800 */

u8 D_L01_00206801[3] = {0}; /* D_L01_00206801 */

/* Address of the last subtitle checked for splitting. */
u32 subtitle_last_record[1] = {0}; /* D_L01_00206804 */

/* Rotates through the temporary text buffers. */
s8 subtitle_buffer_index[1] = {0}; /* D_L01_00206808 */

u8 D_L01_00206809[3] = {0}; /* D_L01_00206809 */

/* Start of the last subtitle piece copied. */
u32 subtitle_piece_start[1] = {0}; /* D_L01_0020680C */

/* First word saves the end of the last subtitle piece. */
u32 subtitle_piece_end[] = {
#include "data_inc/D_L01_00206810.inc"
};

char movie_skip_name[10] = {
#include "data_inc/D_L01_0020CA28.inc"
};

u16 D_L01_0020CA32[3] = {0}; /* D_L01_0020CA32 */

/* Prefix compared when deciding whether playback can be skipped. */
char movie_name_prefix[5] = {
#include "data_inc/D_L01_0020CA38.inc"
};

u8 D_L01_0020CA3D[3] = {0}; /* D_L01_0020CA3D */

/* Format used to assemble the movie filename. */
char movie_path_format[12] = {
#include "data_inc/D_L01_0020CA40.inc"
};

u32 D_L01_0020CA4C[1] = {0}; /* D_L01_0020CA4C */

/* First string argument used to format the movie path. */
char movie_path_base[12] = {
#include "data_inc/D_L01_0020CA50.inc"
};

u32 D_L01_0020CA5C[1] = {0}; /* D_L01_0020CA5C */

/* Format string for a label ending in a letter. */
char movie_level_name_format[7] = {
#include "data_inc/D_L01_0020CA60.inc"
};

u8 D_L01_0020CA67[1] = {0}; /* D_L01_0020CA67 */

/* Source filename passed to the playback assertion. */
char movie_assert_file[21] = {
#include "data_inc/D_L01_0020CA68.inc"
};

u8 D_L01_0020CA7D[3] = {0}; /* D_L01_0020CA7D */

/* Condition text passed to the playback assertion. */
char movie_assert_condition[82] = {
#include "data_inc/D_L01_0020CA80.inc"
};

u16 D_L01_0020CAD2[3] = {0}; /* D_L01_0020CAD2 */

/* Format string used with a repeated argument and a letter. */
char movie_request_format[13] = {
#include "data_inc/D_L01_0020CAD8.inc"
};

/* Amount subtracted from falling speed per update. */
f32 carrier_fall_acceleration[1] = {
#include "data_inc/D_L01_0020DBC4.inc"
};

/* Passed with the first stream index and a runtime value. */
char help_movie_package_path[24] = {
#include "data_inc/D_L01_00212E88.inc"
};

/* Waypoint settings passed with the path and actor. */
u32 luna_cutscene_waypoint_settings[] = {
#include "data_inc/D_L01_00223BE8.inc"
};
