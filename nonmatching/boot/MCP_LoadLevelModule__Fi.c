/* USA boot 01E672E0.
 * Pinned -O2 -G0 links 160 of 156 bytes with 10 differing words, first at
 * +0x64.
 * The first 100 bytes cover thread setup and all named calls. Retry with a
 * return-flow form that preserves the direct comparison after StartThread.
 */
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
    if (id <= 0)
        return 0;
    return StartThread(id, 0) == g_GameLoadThread;
}
