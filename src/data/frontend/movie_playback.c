/* Address of the current subtitle string in the movie widget. */
u32 movie_subtitle_text[1] = {0}; /* D_FE_00027D0C */

/* Address of the extra text drawn twice with a shadow. */
u32 title_movie_overlay_text[1] = {0}; /* D_FE_00027D10 */

/* First word limits repeated subtitle layout attempts. */
u32 movie_subtitle_retries[3] = {
#include "data_inc/D_FE_00027E20.inc"
};
