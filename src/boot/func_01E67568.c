/* RAC5 role
 * Symbol: func_01E67568
 * Name: LoadLevelModuleThread
 * Kind: descriptive
 * Subsystem: Memory card screen / Level loading
 * Confidence: high
 * Behavior: Thread body that loads the level module. It prepares the player
 *   data for the level, picks the module path, and tries to load the module
 *   every 8 milliseconds until it succeeds, holding the power lock during each
 *   try. It stores the module id as the game id, or 0 when the preparation
 *   fails, then clears the thread id and ends the thread. The argument is not
 *   read.
 * Evidence: MCP_LoadLevelModule__Fi starts a thread at this address. The
 *   path comes from levelExecs, or from localLevelExecs when
 *   g_UseLocalRelFiles is set, and MODULE_LoadModule__FPCc returns the id
 *   given to MCPI_SetGameId__Fi.
 * Scope: SCUS_976.15, BOOT 0x01E67568, one placement
 */

/* USA boot 0x01E67568, 220 bytes. */
extern int g_LevelToLaunch;
extern int g_GameLoadThread;
extern int g_LevelLauncherState;
extern int g_UseLocalRelFiles;
extern char *levelExecs[];
extern char *localLevelExecs[];

extern int MCP_UpdateRCPMLoadState__Fi(int state);
extern void MEM_PrintMemoryMap__FPc(char *name);
extern void MCPI_PowerLock__Fv(void);
extern void MCPI_PowerUnlock__Fv(void);
extern int MODULE_LoadModule__FPCc(const char *name);
extern void MCPI_SetGameId__Fi(int id);
extern void DelayThread(unsigned int microseconds);
extern void ExitDeleteThread(void);

void func_01E67568(void *arg)
{
    g_LevelLauncherState = 0;
    if (MCP_UpdateRCPMLoadState__Fi(g_LevelToLaunch)) {
        char *name = levelExecs[g_LevelToLaunch];
        int id;

        if (g_UseLocalRelFiles)
            name = localLevelExecs[g_LevelToLaunch];
        MEM_PrintMemoryMap__FPc(name);
        id = 0;
        while (id <= 0) {
            MCPI_PowerLock__Fv();
            id = MODULE_LoadModule__FPCc(name);
            MCPI_PowerUnlock__Fv();
            if (id <= 0)
                DelayThread(8000);
        }
        MCPI_SetGameId__Fi(id);
    } else {
        MCPI_SetGameId__Fi(0);
    }
    g_GameLoadThread = 0;
    ExitDeleteThread();
}
