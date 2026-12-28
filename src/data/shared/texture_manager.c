/* First texture handle created at texture manager setup. */
s32 texmgr_default_texture[1] = {0}; /* D_L01_001F6894 */

/* Next texture index and upper bound for texture searches. */
s32 texmgr_next_texture[1] = {0}; /* D_L01_001F68A0 */

/* Source file passed when allocating texture tags. */
char texture_manager_alloc_source[34] = {
#include "data_inc/D_L01_00210F98.inc"
};
