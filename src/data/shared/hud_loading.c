/* Storage cleared before loading packed HUD resources. */
u8 hud_asset_workspace[SIZE_D_L01_001F71D0] = {0}; /* D_L01_001F71D0 */

/* Handle copied from the icon table during loading. */
s32 hud_debug_icon_texture[1] = {0}; /* D_L01_001FBDD8 */

/* First pointer skips the pack header */
u32 hud_pack_data[2] = {0}; /* D_L01_001FBDF8 */

/* Pointer to icon data after the header */
u32 hud_icon_data[1] = {0}; /* D_L01_001FBE00 */

/* Cleared when a required HUD file or asset is missing. */
u8 hud_assets_ready[1] = {
#include "data_inc/D_L01_001FBE08.inc"
};

/* Address of the buffer used to read the HUD module. */
u32 hud_module_buffer[1] = {0}; /* D_L01_001FBFC8 */

/* Controls clearing the HUD buffer on load */
u8 D_L01_001FC14E[1] = {0}; /* D_L01_001FC14E */

/* Leading byte prevents repeated pack setup */
u8 hud_pack_loaded[5] = {
#include "data_inc/D_L01_001FC14F.inc"
};

/* Read mode used for HUD files. */
char hud_file_read_mode[2] = {
#include "data_inc/D_L01_00211378.inc"
};

/* Scene file opened by HUD setup. */
char hud_main_scene_path[24] = {
#include "data_inc/D_L01_002114C0.inc"
};

/* Source file passed to the HUD allocator. */
char hud_alloc_source[12] = {
#include "data_inc/D_L01_002114D8.inc"
};
