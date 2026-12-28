/* Movie playback saves the current subtitle reference when it changes. */
u32 movie_current_subtitle[1] = {0}; /* D_L01_001F3E7C */

/* Movie playback draws this string with a shadow. */
u32 movie_overlay_text[1] = {0}; /* D_L01_001F3E80 */

/* Rectangle used to position and size the subtitle widget. */
MovieBounds movie_subtitle_bounds[1] = {
#include "data_inc/D_L01_001F3E88.inc"
};

/* Coordinates used for the overlay and its shadow. */
MovieOverlayPosition movie_overlay_position[1] = {
#include "data_inc/D_L01_001F3E98.inc"
};

/* Fade stepped before drawing the movie overlay. */
UiColorFade movie_overlay_fade[1] = {
#include "data_inc/D_L01_001F3EA8.inc"
};

/* Line within the subtitle section for the current movie. */
s32 movie_subtitle_line[1] = {
#include "data_inc/D_L01_001F3ED8.inc"
};

/* Section passed to the subtitle lookup for each frame. */
s32 movie_subtitle_section[1] = {
#include "data_inc/D_L01_001F3EDC.inc"
};

/* Name copied on open and used to build the playback path. */
char movie_filename[5] = {
#include "data_inc/D_L01_001F3EF8.inc"
};

/* Enables the brightness decrement during playback. */
u8 movie_fade_active[1] = {0}; /* D_L01_001F3F59 */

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

/* Address returned by the movie decoder on open. */
u32 movie_bink_handle[1] = {0}; /* D_L01_001F3F88 */

/* Movie playback copies the leading count into the widget loop counter. */
u32 D_L01_001F3F90[7] = {
#include "data_inc/D_L01_001F3F90.inc"
};

/* Format used to assemble the movie filename. */
char movie_path_format[12] = {
#include "data_inc/D_L01_0020CA40.inc"
};

/* First string argument used to format the movie path. */
char movie_path_base[12] = {
#include "data_inc/D_L01_0020CA50.inc"
};

/* Source filename passed to the playback assertion. */
char movie_assert_file[21] = {
#include "data_inc/D_L01_0020CA68.inc"
};

/* Condition text passed to the playback assertion. */
char movie_assert_condition[82] = {
#include "data_inc/D_L01_0020CA80.inc"
};
