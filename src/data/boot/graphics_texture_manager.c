/* Texture selection uses this video memory base for image data. */
u32 g_TextureMemory[1] = {0}; /* D_01EF102C */

/* Texture selection uses this video memory base for palette data. */
u32 g_PaletteMemory[1] = {0}; /* D_01EF1030 */

/* Texture selection compares the requested handle with the leading cached handle. */
u32 g_TEXMGR_LastTex[2] = {
#include "data_inc/D_01EF103C.inc"
};
