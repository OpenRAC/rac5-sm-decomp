/* The texture loader returns this handle on fallback. */
u32 g_TEXMGR_DefaultTexture[1] = {0}; /* D_01EF1024 */

/* The loader advances this index when adding a texture. */
s32 g_TEXMGR_NextTexture[1] = {0}; /* D_01EF1038 */

/* Source name for texture upload allocations. */
char texture_upload_source[34] = {
#include "data_inc/D_01F1EDB8.inc"
};
