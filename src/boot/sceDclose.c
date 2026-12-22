/* RAC5 role
 * Symbol: sceDclose
 * Name: sceDclose
 * Kind: recovered
 * Subsystem: File I/O / Directories
 * Confidence: high
 * Behavior: Closes a directory descriptor through the file server and waits for
 *   the reply. Returns 0 on success, a negative server result as it is, -9 for
 *   a bad descriptor or an unready server and -11 when the call fails.
 * Evidence: The boot symbol table names this address. fs_call_rpc sends
 *   function 10, the descriptor comes from get_iob and the reply word is read
 *   through the uncached address of fs_rpc_result.
 * Scope: SCUS_976.15, BOOT 0x01ED6B78, one placement
 */

/* USA boot 0x01ED6B78, 356 bytes. The structures follow the accepted
 * src/boot/sceDread.c.
 */
struct FsIob {
    int fd;
    int mode;
    int pad8;
    int padC;
};

struct FsCall {
    int sema;
    void *result;
    int result_size;
    int fd;
    void *buf;
    int size;
    int field18;
    int iob;
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsCall fs_call;
extern int fs_ready;
extern unsigned char fs_rpc_client[];
extern unsigned char fs_rpc_result[];
extern const char D_01F27968[];
extern struct FsIob *get_iob(int);
extern int _sceFsWaitS(int);
extern int ReadQueueStatus(void);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int fs_call_rpc(void *, int, int, void *, int, void *, int, void *, void *, void *);

int sceDclose(int fd)
{
    struct FsCall *call = &fs_call;
    struct SemaParam params;
    struct FsIob *iob = get_iob(fd);
    int result;
    int sema;
    int queued;

    _sceFsWaitS(10);
    if (fs_ready == 0 || iob == 0 || iob->mode == 0) {
        ReadQueueStatus();
        return -9;
    }

    call->fd = iob->fd;
    params.max_count = 1;
    params.option = (unsigned int)D_01F27968;
    params.init_count = 0;
    sema = CreateSema(&params);
    call->sema = sema;
    call->result = &result;
    call->result_size = sizeof(result);

    if (fs_call_rpc(fs_rpc_client, 10, 0, call, 20, fs_rpc_result, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        ReadQueueStatus();
        return -11;
    }
    iob->mode = 0;
    queued = *(int *)((unsigned int)fs_rpc_result | 0x20000000);
    ReadQueueStatus();
    if (!queued) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    if (result < 0)
        return result;
    return 0;
}
