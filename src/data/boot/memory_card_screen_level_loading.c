/* Selects the local module name table when set. */
u32 g_UseLocalRelFiles[1] = {0}; /* D_01EDD9C0 */

/* Local module filenames indexed by level. */
McpStringRef localLevelExecs[26] = {
#include "data_inc/D_01EDD9C8.inc"
};

/* Default module filenames indexed by level. */
McpStringRef levelExecs[26] = {
#include "data_inc/D_01EDDA30.inc"
};

/* Level index used to choose the module filename. */
s32 g_LevelToLaunch[1] = {
#include "data_inc/D_01EDDAE4.inc"
};

/* Thread identifier recorded when starting a level load. */
s32 g_GameLoadThread[1] = {0}; /* D_01EDDAE8 */

/* Cleared by the level loading thread. */
s32 g_LevelLauncherState[1] = {0}; /* D_01EDDAEC */
