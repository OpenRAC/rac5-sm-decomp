/* RAC5 role
 * Symbol: sceRename
 * Name: sceRename
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Copies the old and the new path, each limited to 1024 bytes with
 *   a forced terminator, into the shared request record and sends it to the
 *   I/O processor as command 0x11. Waits on a private semaphore for the
 *   completion and returns the server's result, or -11 when the call fails or
 *   the server refuses the request.
 * Evidence: The boot symbol table names this address and the semaphore is
 *   called SceStdioRenameSema. F_lock, F_call_rpc and the request record are
 *   shared with sceClose and the other file calls.
 * Scope: SCUS_976.15, BOOT 0x01ED7240, one placement
 */

/* USA boot 0x01ED7240, 520 bytes. */
struct FsRenameCall {
    int sema;
    int *result;
    int result_size;
    char from[0x400];
    char to[0x400];
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsRenameCall D_01FE5940;
extern int D_01EFEFDC;
extern int D_01FE7040[];
extern int D_01FE6580[];
extern const char D_01F279C8[];

extern int F_lock(int);
extern void F_unlock(void);
extern int sceFsInit(void);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern void sceSifWriteBackDCache(void *address, int bytes);
extern int F_call_rpc(void *client, int command, int mode, void *request, int request_size,
                      void *reply, int reply_size, void (*completion)(void *), void *argument, int no_retry);

int sceRename(char *from, char *to)
{
    struct FsRenameCall *call = &D_01FE5940;
    struct SemaParam param;
    int result;
    int sema;
    int status;
    int i;

    F_lock(0x11);
    if (D_01EFEFDC == 0)
        sceFsInit();
    for (i = 0; i < 0x400; i++) {
        if ((call->from[i] = from[i]) == 0)
            break;
    }
    if (i == 0x400)
        call->from[0x3FF] = 0;
    for (i = 0; i < 0x400; i++) {
        if ((call->to[i] = to[i]) == 0)
            break;
    }
    if (i == 0x400)
        call->to[0x3FF] = 0;
    param.max_count = 1;
    param.init_count = 0;
    param.option = (unsigned int)D_01F279C8;
    sema = CreateSema(&param);
    call->result = &result;
    call->sema = sema;
    call->result_size = 4;
    sceSifWriteBackDCache(&D_01FE5940, sizeof(D_01FE5940));
    if (F_call_rpc(D_01FE7040, 0x11, 0, &D_01FE5940, sizeof(D_01FE5940), D_01FE6580, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        F_unlock();
        return -11;
    }
    status = *(int *)((unsigned int)D_01FE6580 | 0x20000000);
    F_unlock();
    if (status == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
