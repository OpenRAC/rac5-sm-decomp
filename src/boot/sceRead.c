/* RAC5 role
 * Symbol: sceRead
 * Name: sceRead
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Reads from an open file through the file service of the I/O
 *   processor. Checks the descriptor, sends the read request with the buffer
 *   address and writes the data cache back unless the file mode forbids it. In
 *   no-wait mode it records the completion semaphore in a free entry of
 *   _sceFs_q and returns 0 at once; otherwise it waits and returns the number
 *   of bytes read. Returns -9 for an unusable descriptor and -11 when the
 *   request fails.
 * Evidence: The boot symbol table names this address. F_call_rpc sends
 *   function 2 with the shared request record, and sceLseek and sceWrite use
 *   the same record, semaphore handling and answer word. func_01ED4F40 frees
 *   the entries of _sceFs_q.
 * Scope: SCUS_976.15, BOOT 0x01ED5D60, one placement
 */

/* USA boot 0x01ED5D60, 620 bytes. _sceFs_q is volatile: the reply handler
 * func_01ED4F40, which sceFsInit registers, frees its entries at interrupt
 * time.
 */
typedef struct {
    int handle;
    int mode;
    int reserved8;
    int reservedC;
} FsIob;

typedef struct {
    int sema;
    int *result;
    int result_size;
    int handle;
    void *buffer;
    int size;
    int reserved;
    int slot;
} FsReadRequest;

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    int attr;
    const char *name;
} FsSemaParam;

extern FsReadRequest D_01FE5940;
extern unsigned char D_01FE6580[];
extern FsIob D_01FE6E40[];
extern unsigned char D_01FE7040[];
extern int D_01EFEFDC;
extern int D_01EFEFEC;
extern volatile int _sceFs_q[32];
extern const char S_01F278A8[];

extern FsIob *get_iob(unsigned int fd);
extern int F_lock(int function);
extern void F_unlock(void);
extern int CreateSema(FsSemaParam *param);
extern int DeleteSema(int sid);
extern int WaitSema(int sid);
extern int SignalSema(int sid);
extern void sceSifWriteBackDCache(void *address, int size);
extern int F_call_rpc(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int sceRead(int fd, void *buffer, int size)
{
    FsReadRequest *request = &D_01FE5940;
    FsSemaParam param;
    int result;
    FsIob *iob;
    int mode;
    int sid;
    int status;
    int i;

    iob = get_iob(fd);
    F_lock(2);
    if (D_01EFEFDC == 0 || iob == 0 || iob->mode == 0) {
        F_unlock();
        return -9;
    }
    mode = iob->mode;
    request->handle = iob->handle;
    request->slot = iob - D_01FE6E40;
    request->buffer = buffer;
    request->size = size;
    param.max_count = 1;
    param.init_count = 0;
    param.name = S_01F278A8;
    sid = CreateSema(&param);
    request->sema = sid;
    request->result = &result;
    request->result_size = 4;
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
    if (!(mode & 0x20000000))
        sceSifWriteBackDCache(buffer, size);
    sceSifWriteBackDCache(request, 0x20);
    if (F_call_rpc(D_01FE7040, 2, 0, &D_01FE5940, 0x20, D_01FE6580, 4, 0, 0, mode & 0x8000) < 0) {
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
