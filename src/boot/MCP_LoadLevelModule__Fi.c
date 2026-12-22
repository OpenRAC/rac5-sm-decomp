/* RAC5 role
 * Symbol: MCP_LoadLevelModule__Fi
 * Name: MCP_LoadLevelModule
 * Kind: recovered
 * Subsystem: Memory card screen / Level loading
 * Confidence: high
 * Behavior: Clears the current game id, records the level to launch, then
 *   creates and starts the thread that loads it. Returns 1 when the thread
 *   runs and 0 when it cannot be created or started.
 * Evidence: The boot symbol table names this address. The thread enters
 *   func_01E67568 on gameLoadThreadStack with priority 44, and
 *   g_GameLoadThread keeps its id.
 * Scope: SCUS_976.15, BOOT 0x01E672E0, one placement
 */

/* USA boot 0x01E672E0, 156 bytes. One combined test covers both failures. */
typedef struct {
    int status;
    void (*entry)(void *);
    void *stack;
    int stack_size;
    void *gp;
    int priority;
    int reserved[6];
} ThreadParam;

extern int g_LevelToLaunch;
extern int g_GameLoadThread;
extern char gameLoadThreadStack[];
extern char _gp[];
extern void MCPI_SetGameId__Fi(int id);
extern void func_01E67568(void *arg);
extern int CreateThread(ThreadParam *param);
extern int StartThread(int id, void *arg);

int MCP_LoadLevelModule__Fi(int level)
{
    ThreadParam param;
    int id;

    MCPI_SetGameId__Fi(-1);
    g_LevelToLaunch = level;
    param.entry = func_01E67568;
    param.stack = gameLoadThreadStack;
    param.stack_size = 0x2000;
    param.gp = _gp;
    param.priority = 44;

    id = CreateThread(&param);
    g_GameLoadThread = id;
    if (id <= 0 || StartThread(id, 0) != g_GameLoadThread)
        return 0;
    return 1;
}
