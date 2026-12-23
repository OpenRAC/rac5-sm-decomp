/* RAC5 role
 * Symbol: sceChstat
 * Name: sceChstat
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Changes the status fields of a file on the I/O processor. Copies
 *   a 64-byte status record, a field mask and the path into the shared call
 *   block, calls file command 0xD and waits for the semaphore that the reply
 *   signals. Returns the result of the server, or -11 when the call fails or
 *   is refused.
 * Evidence: The boot symbol table names this address, and the semaphore name
 *   D_01F279B0 is the string SceStdioChstatSema. The body uses the same call
 *   block, client and reply word as sceMkdir and sceGetstat. No caller in the
 *   boot is known.
 * Scope: SCUS_976.15, BOOT 0x01ED6FF0, one placement
 */

/* USA boot 0x01ED6FF0, 588 bytes. */
struct FileStat {
    unsigned int words[16];
};

struct FsCallCs {
    int sema;               /* +0x00 */
    void *result;           /* +0x04 */
    int result_size;        /* +0x08 */
    unsigned int mask;      /* +0x0C */
    struct FileStat stat;   /* +0x10 */
    unsigned char path[0x400]; /* +0x50 */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

extern struct FsCallCs fs_call;
extern int fs_ready;
extern int fs_rpc_client[];
extern int fs_rpc_result[];
extern char D_01F279B0[];

extern int _sceFsWaitS(int);
extern int sceFsInit(void);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern void F_unlock(void);
extern void sceSifWriteBackDCache(void *address, int size);
extern int fs_call_rpc(void *client, int command, int mode, void *request,
                       int request_size, void *reply, int reply_size,
                       void (*completion)(void *), void *argument, int no_retry);

int sceChstat(const unsigned char *path, const struct FileStat *stat, unsigned int mask)
{
    struct FsCallCs *call = &fs_call;
    struct SemaParam sp;
    int sema;
    int result;
    int status;
    int i;

    _sceFsWaitS(0xD);
    if (fs_ready == 0) sceFsInit();
    i = 0;
    while (i < 0x400) {
        if ((*(((unsigned char *)call + i) + 0x50) = path[i]) == 0) break;
        i++;
    }
    if (i == 0x400) {
        *((unsigned char *)call + 0x44F) = 0;
        i = 0x3FF;
    }
    call->stat = *stat;
    call->mask = mask;
    sp.max_count = 1;
    sp.option = (unsigned)D_01F279B0;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    call->result = &result;
    call->sema = sema;
    call->result_size = 4;
    sceSifWriteBackDCache(&fs_call, sizeof(fs_call));
    if (fs_call_rpc(fs_rpc_client, 0xD, 0, &fs_call, i + 0x51, fs_rpc_result,
                    4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        F_unlock();
        return -11;
    }
    status = *(int *)((unsigned)fs_rpc_result | 0x20000000);
    F_unlock();
    if (status == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
