/* Animation buffer usage sampled during a front end frame. */
s32 frontend_anim_buffer_used[1] = {0}; /* D_FE_00027E2C */

/* Cleared each frame and set by the front end update. */
u8 frontend_frame_updated[1] = {0}; /* D_FE_00027E44 */

/* Start of the first movie name table indexed by language. */
s32 frontend_first_movie_entries[1] = {
#include "data_inc/D_FE_00030588.inc"
};

/* Start of the second movie name table indexed by language. */
s32 frontend_second_movie_entries[1] = {
#include "data_inc/D_FE_000305A0.inc"
};

/* Description keys indexed by level number. */
s32 level_description_keys[12] = {
#include "data_inc/D_FE_00032780.inc"
};

/* Drawn above the developer level selection. */
char cheat_level_select_prompt[45] = {
#include "data_inc/D_FE_00108E50.inc"
};

/* File passed to the frontend localization loader. */
char frontend_localization_path[25] = {
#include "data_inc/D_FE_00109BC8.inc"
};

/* Menu setup copies the empty description and uses its first byte to clear text. */
char menu_empty_text[184] = {
#include "data_inc/D_FE_00109BE8.inc"
};
