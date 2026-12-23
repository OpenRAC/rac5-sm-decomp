/* RAC5 role
 * Symbol: sceLseek64
 * Name: sceLseek64
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Moves the position of an open file through the file server and
 *   returns the new 64-bit position. For a file opened without waiting it puts
 *   the completion semaphore into the queue, negates the number in the request
 *   and returns 0 at once. Returns -9 for a bad descriptor or an unready
 *   server and -11 when the call fails.
 * Evidence: The boot symbol table names this address and the semaphore is
 *   named SceStdioLseek64Sema. F_call_rpc sends function 0x16 with the server
 *   handle, the offset and the start point. The command handler that frees
 *   entries of _sceFs_q calls iSignalSema. The meaning of mode bit 0x8000 is
 *   taken from this behavior.
 * Scope: SCUS_976.15, BOOT 0x01ED78A0, one placement
 */

/* USA boot 0x01ED78A0, 572 bytes. _sceFs_q is volatile: the reply handler
 * func_01ED4F40, which sceFsInit registers, frees its entries at interrupt
 * time.
 */
struct FsIob {
    int fd;
    int mode;
    int pad8;
    int padC;
};

struct FsSeekCall {
    int sema;            /* +0x00 */
    void *result;        /* +0x04 */
    int result_size;     /* +0x08 */
    int fd;              /* +0x0C */
    long offset;         /* +0x10 */
    int whence;          /* +0x18 */
    int iob;             /* +0x1C */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsSeekCall D_01FE5940;
extern struct FsIob D_01FE6E40[];
extern unsigned char D_01FE7040[];
extern unsigned char D_01FE6580[];
extern const char D_01F27A10[];
extern int fs_ready;
extern int D_01EFEFEC;
extern volatile int _sceFs_q[32];

extern struct FsIob *get_iob(int fd);
extern int F_lock(int operation);
extern void F_unlock(void);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int SignalSema(int);
extern int WaitSema(int);
extern int F_call_rpc(void *client, int command, int mode, void *request, int request_size,
                      void *reply, int reply_size, void (*completion)(void *), void *argument,
                      int no_retry);

long sceLseek64(int fd, long offset, int whence)
{
    struct FsSeekCall *call = &D_01FE5940;
    struct FsIob *iob;
    struct SemaParam sp;
    long result;
    int mode;
    int nowait;
    int sema;
    int ret;
    int i;

    iob = get_iob(fd);
    F_lock(0x16);
    if (fs_ready == 0 || iob == 0 || (mode = iob->mode) == 0) {
        F_unlock();
        return -9;
    }
    call->fd = iob->fd;
    call->offset = offset;
    call->whence = whence;
    call->iob = iob - D_01FE6E40;
    sp.max_count = 1;
    sp.option = (unsigned int)D_01F27A10;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    call->result = &result;
    call->result_size = 8;
    call->sema = sema;
    nowait = mode & 0x8000;
    if (nowait) {
        WaitSema(D_01EFEFEC);
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = call->sema;
                call->sema = -call->sema;
                break;
            }
        }
        SignalSema(D_01EFEFEC);
    }
    if (F_call_rpc(D_01FE7040, 0x16, 0, &D_01FE5940, 0x20, D_01FE6580, 4, 0, 0,
                   nowait & 0x8000) < 0) {
        DeleteSema(sema);
        F_unlock();
        return -11;
    }
    ret = *(int *)((unsigned int)D_01FE6580 | 0x20000000);
    F_unlock();
    if (ret == 0) {
        DeleteSema(sema);
        return -11;
    }
    if (nowait & 0x8000) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
