/* Assigned as the single player title in the card command. */
char memcard_single_title[256] = {
#include "data_inc/D_01EDC208.inc"
};

/* Assigned as the single player save name. */
char memcard_single_save[19] = {
#include "data_inc/D_01EDC308.inc"
};

/* Single player description supplied to the card command. */
char memcard_single_description[256] = {
#include "data_inc/D_01EDC408.inc"
};

/* Converted to Japanese character encoding for the icon title. */
char memcard_icon_title[29] = {
#include "data_inc/D_01EDC508.inc"
};

/* Assigned as the multiplayer save name. */
char memcard_multi_save[18] = {
#include "data_inc/D_01EDC530.inc"
};

/* Multiplayer description supplied to the card command. */
char memcard_multi_description[256] = {
#include "data_inc/D_01EDC630.inc"
};

/* Assembled from the directory and filename before card operations. */
char memcard_path_buffer[37] = {
#include "data_inc/D_01EDC730.inc"
};

/* Used for directory creation and as the save filename. */
char memcard_directory[18] = {
#include "data_inc/D_01EDC770.inc"
};

/* Appended to the directory path for listing entries. */
char memcard_search_pattern[2] = {
#include "data_inc/D_01EDC788.inc"
};

/* Appended for the last file selection step. */
char memcard_last_filename[9] = {
#include "data_inc/D_01EDC790.inc"
};

/* Shared by the normal copy and removal icons. */
char memcard_icon_filename[9] = {
#include "data_inc/D_01EDC7A0.inc"
};

/* Filename pointer copied into the path for a card operation. */
McpStringRef memcard_selected_filename[1] = {
#include "data_inc/D_01EDC7AC.inc"
};

/* Compared with the directory result and incremented for the search limit. */
s32 memcard_expected_entries[1] = {
#include "data_inc/D_01EDC7B0.inc"
};

/* Marks whether the card operation flow has begun. */
u8 memcard_operation_started[1] = {0}; /* D_01EDC7B4 */

/* Points to the active command and its stack of states. */
MemcardClientRef memcard_client_command[1] = {0}; /* D_01EDC7B8 */

/* First word cleared on card initialization. */
u32 D_01EDC7BC[5] = {
#include "data_inc/D_01EDC7BC.inc"
};

/* File opened during memory card initialization. */
char memcard_init_path[19] = {
#include "data_inc/D_01F1BF08.inc"
};

/* Access mode for the file opened during memory card initialization. */
char memcard_init_open_mode[3] = {
#include "data_inc/D_01F1BF20.inc"
};

/* One direction per memory card icon light. */
Vec4 memcard_icon_light_directions[3] = {
#include "data_inc/D_01F1BF30.inc"
};

/* One color per memory card icon light. */
Vec4 memcard_icon_light_colors[3] = {
#include "data_inc/D_01F1BF60.inc"
};

/* Word copied to the head of the system save data. */
u32 memcard_save_header[1] = {
#include "data_inc/D_01F1BF90.inc"
};

/* Directory passed to the free entry query. */
char mc_entry_space_path[2] = {
#include "data_inc/D_01F1BF98.inc"
};
