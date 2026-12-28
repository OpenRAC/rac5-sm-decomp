/* Widescreen setting shared by the level and memory card code. */
u8 MCP_WideScreenMaster[1] = {0}; /* D_01EDDA98 */

/* First byte records whether to skip the card check on return. */
u8 MCP_BypassMemcardCheckOnComingBack[10] = {
#include "data_inc/D_01EDDA9A.inc"
};
