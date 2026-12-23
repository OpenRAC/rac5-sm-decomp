/* RAC5 role
 * Symbol: sceLseek
 * Name: sceLseek
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Moves the position of an open file. It checks the descriptor,
 *   fills the seek request and calls the file-system RPC server. For a
 *   descriptor opened without waiting it registers the semaphore in a free
 *   entry of _sceFs_q and returns 0 at once; otherwise it waits for the reply
 *   and returns the new position. It returns -9 for a bad descriptor and -11
 *   when the RPC fails.
 * Evidence: The boot symbol table names this address and the semaphore is
 *   named SceStdioLseekSema. F_call_rpc sends command 4 with a 28-byte
 *   request, F_lock and F_unlock guard the shared request buffer.
 * Scope: SCUS_976.15, BOOT 0x01ED5B20, one placement
 */

/* USA boot 0x01ED5B20, 572 bytes. _sceFs_q is volatile: the reply handler
 * func_01ED4F40, which sceFsInit registers, frees its entries at interrupt
 * time.
 */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    int attributes;
    const char *name;
} FsSemaParam;

typedef struct {
    int handle;
    int mode;
    int reserved08[2];
} FsIob;

typedef struct {
    int sema;
    int *result;
    int result_size;
    int handle;
    int offset;
    int whence;
    int slot;
} FsSeekRequest;

extern FsSeekRequest D_01FE5940;
extern FsIob D_01FE6E40[];
extern unsigned char D_01FE6580[];
extern unsigned char D_01FE7040[];
extern int D_01EFEFDC;
extern int D_01EFEFEC;
extern volatile int _sceFs_q[32];
extern const char D_01F27890[];

extern FsIob *get_iob(unsigned int fd);
extern int F_lock(int operation);
extern void F_unlock(void);
extern int CreateSema(FsSemaParam *param);
extern int DeleteSema(int sid);
extern int WaitSema(int sid);
extern int SignalSema(int sid);
extern int F_call_rpc(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int sceLseek(int fd, int offset, int whence)
{
    FsSeekRequest *request = &D_01FE5940;
    FsSemaParam param;
    int result;
    FsIob *iob;
    int mode;
    int sid;
    int status;
    int i;

    iob = get_iob(fd);
    F_lock(4);
    if (D_01EFEFDC == 0 || iob == 0 || iob->mode == 0) {
        F_unlock();
        return -9;
    }
    mode = iob->mode;
    request->handle = iob->handle;
    request->offset = offset;
    request->whence = whence;
    request->slot = iob - D_01FE6E40;
    param.max_count = 1;
    param.init_count = 0;
    param.name = D_01F27890;
    sid = CreateSema(&param);
    request->result = &result;
    request->result_size = 4;
    request->sema = sid;
    if (mode & 0x8000) {
        WaitSema(D_01EFEFEC);
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = request->sema;
                request->sema = -request->sema;
                break;
            }
        }
        SignalSema(D_01EFEFEC);
    }
    if (F_call_rpc(D_01FE7040, 4, 0, &D_01FE5940, 0x1C, D_01FE6580, 4, 0, 0, mode & 0x8000) < 0) {
        DeleteSema(sid);
        F_unlock();
        return -11;
    }
    status = *(int *)((unsigned int)D_01FE6580 | 0x20000000);
    F_unlock();
    if (status == 0) {
        DeleteSema(sid);
        return -11;
    }
    if (mode & 0x8000) {
        DeleteSema(sid);
        return 0;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}
