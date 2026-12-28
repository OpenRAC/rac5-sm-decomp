/* Guards graphics setup and frame rendering. */
u8 mcp_graphics_ready[1] = {0}; /* D_01EDDAAC */

/* Incremented during rendering and passed to positional sound playback. */
u32 g_mcpFrameCount[1] = {0}; /* D_01EDDAD0 */

/* Accumulated fade level used to compute overlay opacity. */
s32 g_FadeLevel[1] = {0}; /* D_01EDDAD4 */

/* Amount added to the fade level each frame. */
u32 g_FadeInRate[1] = {
#include "data_inc/D_01EDDAD8.inc"
};
