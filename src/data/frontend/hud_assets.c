/* Handle used for the left half of the panel. */
s32 frontend_left_panel_texture[1] = {0}; /* D_FE_0002FDF8 */

/* Handle used for the right half of the panel. */
s32 frontend_right_panel_texture[1] = {0}; /* D_FE_0002FDFC */

/* Addresses of the font assets passed to texture registration. */
u32 frontend_font_sources[2] = {0}; /* D_FE_0002FE08 */

/* Address of packed icon data used to enumerate textures. */
u32 frontend_packed_icons[1] = {0}; /* D_FE_0002FE10 */

/* Skips clearing and loading the packed icons when set. */
u8 frontend_skip_icon_load[1] = {0}; /* D_FE_0003015E */

/* First byte prevents repeating font texture setup. */
u8 frontend_font_load_started[9] = {
#include "data_inc/D_FE_0003015F.inc"
};

/* Packed texture source for the left panel. */
u32 frontend_left_panel_data[] = {
#include "data_inc/D_FE_00032880.inc"
};

/* Packed texture source for the right panel. */
u32 frontend_right_panel_data[] = {
#include "data_inc/D_FE_00076980.inc"
};

/* Text passed with the archive during display asset setup. */
char pal_hud_asset_key[5] = {
#include "data_inc/D_PAL_FE_000BAEC0.inc"
};
