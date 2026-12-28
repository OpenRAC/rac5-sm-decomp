/* Number of set save bits compared with menu entry requirements. */
u32 unlocked_menu_count[1] = {0}; /* D_L01_001F3FBC */

/* Holds the allocation address supplied to panel setup. */
u32 D_L01_00201C3C[3] = {
#include "data_inc/D_L01_00201C3C.inc"
};

/* The unlock bit selects which row content to display. */
CollectionListItem collection_list_items[25] = {
#include "data_inc/D_L01_00202CD0.inc"
};

/* Holds the adjusted buffer address for the unlock list. */
u32 unlock_list_buffer[1] = {0}; /* D_L01_00202DFC */

/* Start of the movie list indexed by the selected entry. */
s32 collection_movie_entries[2] = {
#include "data_inc/D_L01_00202E18.inc"
};

/* Supplies the column count and row lookup context. */
u32 level_grid_host[1] = {0}; /* D_L01_00204A74 */

/* Cleared before level grid panel setup. */
u32 level_grid_buffer[1] = {0}; /* D_L01_00204A78 */

/* Formats the requirement for each unlock entry. */
char unlock_requirement_format[3] = {
#include "data_inc/D_L01_00214090.inc"
};

/* Starts with menu entries containing labels and unlock requirements. */
u32 D_L01_00214098[90] = {
#include "data_inc/D_L01_00214098.inc"
};
