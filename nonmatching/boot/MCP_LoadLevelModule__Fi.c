/* USA boot 0x01E672E0, 156 bytes.
 * Measured 12 December 2026: all 156 body bytes are exact on the pinned
 * compiler with the GNU assembler, and every relocation resolves to its
 * retail target. One combined failure test returns zero for a failed
 * CreateThread or StartThread. Rebuilt tools; unaccepted witness.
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
    if (id <= 0 || StartThread(id, 0) != g_GameLoadThread)
        return 0;
    return 1;
}
