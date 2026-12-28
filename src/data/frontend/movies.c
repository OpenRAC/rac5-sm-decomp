/* Address of the current subtitle string in the movie widget. */
u32 movie_subtitle_text[1] = {0}; /* D_FE_00027D0C */

/* First word limits repeated subtitle layout attempts. */
u32 movie_subtitle_retries[3] = {
#include "data_inc/D_FE_00027E20.inc"
};

/* The language selects a movie entry with a fallback to the first. */
s32 frontend_first_movie_entries[] = {
#include "data_inc/D_FE_00030588.inc"
};

u32 D_FE_0003059C[1] = {0}; /* D_FE_0003059C */

/* The language selects a movie entry with a fallback to the first. */
s32 frontend_second_movie_entries[] = {
#include "data_inc/D_FE_000305A0.inc"
};

char frontend_first_movie_name_0[8] = {
#include "data_inc/D_FE_00108A38.inc"
};

char frontend_first_movie_name_1[8] = {
#include "data_inc/D_FE_00108A40.inc"
};

char frontend_first_movie_name_2[8] = {
#include "data_inc/D_FE_00108A48.inc"
};

char frontend_first_movie_name_3[8] = {
#include "data_inc/D_FE_00108A50.inc"
};

char frontend_first_movie_name_4[8] = {
#include "data_inc/D_FE_00108A58.inc"
};

char frontend_second_movie_name_0[6] = {
#include "data_inc/D_FE_00108A60.inc"
};

u32 D_PAL_FE_0003176C[1] = {0}; /* D_PAL_FE_0003176C */

char frontend_first_movie_name_5[8] = {
#include "data_inc/D_PAL_FE_000C9570.inc"
};

char frontend_first_movie_name_6[8] = {
#include "data_inc/D_PAL_FE_000C9578.inc"
};

char frontend_first_movie_name_7[8] = {
#include "data_inc/D_PAL_FE_000C9580.inc"
};

char frontend_first_movie_name_8[8] = {
#include "data_inc/D_PAL_FE_000C9588.inc"
};

char frontend_first_movie_name_9[8] = {
#include "data_inc/D_PAL_FE_000C9590.inc"
};

char frontend_first_movie_name_10[8] = {
#include "data_inc/D_PAL_FE_000C9598.inc"
};

char frontend_first_movie_name_11[8] = {
#include "data_inc/D_PAL_FE_000C95A0.inc"
};

char frontend_first_movie_name_12[8] = {
#include "data_inc/D_PAL_FE_000C95A8.inc"
};

u16 D_PAL_FE_000C95B6[1] = {0}; /* D_PAL_FE_000C95B6 */

char frontend_second_movie_name_1[9] = {
#include "data_inc/D_PAL_FE_000C95B8.inc"
};

u8 D_PAL_FE_000C95C1[7] = {0}; /* D_PAL_FE_000C95C1 */

char frontend_second_movie_name_2[9] = {
#include "data_inc/D_PAL_FE_000C95C8.inc"
};

u8 D_PAL_FE_000C95D1[7] = {0}; /* D_PAL_FE_000C95D1 */

char frontend_second_movie_name_3[9] = {
#include "data_inc/D_PAL_FE_000C95D8.inc"
};

u8 D_PAL_FE_000C95E1[7] = {0}; /* D_PAL_FE_000C95E1 */

char frontend_second_movie_name_5[9] = {
#include "data_inc/D_PAL_FE_000C95E8.inc"
};

u8 D_PAL_FE_000C95F1[7] = {0}; /* D_PAL_FE_000C95F1 */

char frontend_second_movie_name_6[9] = {
#include "data_inc/D_PAL_FE_000C95F8.inc"
};

u8 D_PAL_FE_000C9601[7] = {0}; /* D_PAL_FE_000C9601 */

char frontend_second_movie_name_11[9] = {
#include "data_inc/D_PAL_FE_000C9608.inc"
};

u8 D_PAL_FE_000C9611[7] = {0}; /* D_PAL_FE_000C9611 */

char frontend_second_movie_name_12[9] = {
#include "data_inc/D_PAL_FE_000C9618.inc"
};
