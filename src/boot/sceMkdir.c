/* sceMkdir 0x01ED6648..0x01ED6800 (440 bytes).
 * libfileio mkdir: copy the path into the shared FsCall block, issue RPC 7 and
 * return the server's answer. */
struct FsCallMk {
    int sema;            /* +0x00 */
    void *result;        /* +0x04 */
    int result_size;     /* +0x08 */
    int arg;             /* +0x0C */
    char path[0x400];    /* +0x10 */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

extern struct FsCallMk fs_call;
extern int fs_ready;
extern int fs_rpc_client[];
extern int fs_rpc_result[];
extern char fs_mkdir_sema_name[];

extern int _sceFsWaitS(int);
extern void sceFsInit(void);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int ReadQueueStatus(void);
extern int fs_call_rpc(void *client, int command, int mode, void *request,
                       int request_size, void *reply, int reply_size,
                       void (*completion)(void *), void *argument, int no_retry);

int sceMkdir(char *path, int mode) {
    struct FsCallMk *call = &fs_call;
    struct SemaParam sp;
    int sema;
    int result;
    int status;
    int i;

    _sceFsWaitS(7);
    if (fs_ready == 0) sceFsInit();
    i = 0;
    while (i < 0x400) {
        if ((*(((char *)call + i) + 0x10) = path[i]) == 0) break;
        i++;
    }
    if (i == 0x400) {
        *((char *)call + 0x40F) = 0;
        i = 0x3FF;
    }
    call->arg = mode;
    sp.max_count = 1;
    sp.option = (unsigned)fs_mkdir_sema_name;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    call->result = &result;
    call->sema = sema;
    call->result_size = 4;
    if (fs_call_rpc(fs_rpc_client, 7, 0, &fs_call, i + 0x11, fs_rpc_result, 4, 0, 0,
                    0) < 0) {
        DeleteSema(sema);
        ReadQueueStatus();
        return -11;
    }
    status = *(int *)((unsigned)fs_rpc_result | 0x20000000);
    ReadQueueStatus();
    if (status == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
