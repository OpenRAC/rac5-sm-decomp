/* Supplies color for map icons and the player arrow. */
MenuColorBlend map_icon_blend[1] = {
#include "data_inc/D_L01_00200B28.inc"
};

/* Scales map coordinates and drawing offsets. */
f32 map_zoom[1] = {
#include "data_inc/D_L01_00200B78.inc"
};

/* Used for both dimensions of the player arrow. */
u16 map_player_arrow_size[1] = {0}; /* D_L01_00200B90 */
