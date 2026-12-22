/* RAC5 role
 * Symbol: sceDread
 * Name: sceDread
 * Kind: recovered
 * Subsystem: File I/O / Directories
 * Confidence: high
 * Behavior: Reads the next directory entry through the file server and waits for
 *   the reply. Returns the server result, -9 for a bad descriptor or an
 *   unready server and -11 when the call fails.
 * Evidence: The boot symbol table names this address. fs_call_rpc sends function
 *   11 with the descriptor and the buffer. func_01EC1188 passes these two
 *   arguments only.
 * Scope: SCUS_976.15, BOOT 0x01ED6CE0, one placement
 */

/* USA boot 0x01ED6CE0, 340 bytes. When the call fails, this body still waits
 * for the completion semaphore before it reports the error.
 */
struct FsIob {
    int fd;
    int mode;
    int pad8;
    int padC;
};

struct FsCall {
    int sema;            /* +0x00 */
    void *result;        /* +0x04 */
    int result_size;     /* +0x08 */
    int fd;              /* +0x0C */
    void *buf;           /* +0x10 */
    int size;            /* +0x14 */
    int unk18;           /* +0x18 */
    int iob;             /* +0x1C */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

extern struct FsCall fs_call;          /* 0x01FE5940 */
extern int fs_ready;                   /* 0x01EFEFDC */
extern struct FsIob fs_iobs[];         /* 0x01FE6E40 */
extern unsigned char fs_rpc_client[];  /* 0x01FE7040 */
extern unsigned char fs_rpc_result[];  /* 0x01FE6580 */
extern char sceStdioDreadSemaName[];   /* 0x01F27980 */

extern struct FsIob *get_iob(int fd);
extern int _sceFsWaitS(int);
extern int ReadQueueStatus(void);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int fs_call_rpc(void *client, int command, int mode, void *request,
                       int request_size, void *reply, int reply_size,
                       void (*completion)(void *), void *argument, int no_retry);

int sceDread(int fd, void *buf) {
    struct FsCall *call = &fs_call;
    struct FsIob *iob;
    struct SemaParam sp;
    int result;
    int mode;
    int sema;
    int ret;

    iob = get_iob(fd);
    _sceFsWaitS(0xB);
    if (fs_ready == 0 || iob == 0 || (mode = iob->mode) == 0) {
        ReadQueueStatus();
        return -9;
    }
    call->fd = iob->fd;
    call->buf = buf;
    sp.max_count = 1;
    sp.option = (unsigned)sceStdioDreadSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    call->sema = sema;
    call->result = &result;
    call->result_size = 4;
    if (fs_call_rpc(fs_rpc_client, 0xB, 0, call, 0x20, fs_rpc_result, 4, 0, 0, 0) < 0) {
        WaitSema(sema);
        ReadQueueStatus();
        return -11;
    }
    ret = *(int *)((unsigned)fs_rpc_result | 0x20000000);
    ReadQueueStatus();
    if (ret == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
