/* RAC5 role
 * Symbol: sceWrite
 * Name: sceWrite
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Writes a buffer to an open file through the file service of the
 *   I/O processor. Copies the bytes in front of the first 16-byte boundary
 *   into the request, writes the cache back unless the file mode forbids it,
 *   and sends the request. In no-wait mode it records the completion semaphore
 *   in a table and returns 0 at once; otherwise it waits and returns the
 *   result. Returns -9 for an unusable descriptor and -11 when the request
 *   fails.
 * Evidence: The boot symbol table names this address and the semaphore name
 *   string is SceStdioWriteSema. F_call_rpc sends function 3 with the 48-byte
 *   request, and mode bit 0x8000 selects the path that stores the semaphore in
 *   _sceFs_q.
 * Scope: SCUS_976.15, BOOT 0x01ED5FD0, one placement
 */

/* USA boot 0x01ED5FD0, 704 bytes. _sceFs_q is volatile: the reply handler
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
    const void *buffer;
    int size;
    int head_size;
    unsigned char head[16];
    int slot;
} FsWriteRequest;

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    int attr;
    const char *name;
} FsSemaParam;

extern FsWriteRequest D_01FE5940;
extern unsigned char D_01FE6580[];
extern FsIob D_01FE6E40[];
extern unsigned char D_01FE7040[];
extern int D_01EFEFDC;
extern int D_01EFEFEC;
extern volatile int _sceFs_q[32];
extern const char S_01F278C0[];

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

int sceWrite(int fd, const void *buffer, int size)
{
    FsWriteRequest *request = &D_01FE5940;
    FsSemaParam param;
    int result;
    FsIob *iob;
    int mode;
    int nowait;
    int sid;
    int head;
    int status;
    int i;
    int j;

    iob = get_iob(fd);
    F_lock(3);
    if (D_01EFEFDC == 0 || iob == 0 || (mode = iob->mode) == 0) {
        F_unlock();
        return -9;
    }
    request->handle = iob->handle;
    request->slot = iob - D_01FE6E40;
    request->size = size;
    request->buffer = buffer;
    param.max_count = 1;
    param.init_count = 0;
    param.name = S_01F278C0;
    sid = CreateSema(&param);
    request->result = &result;
    request->result_size = 4;
    request->sema = sid;
    nowait = mode & 0x8000;
    if (nowait & 0x8000) {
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

    /* The bytes in front of the first quadword boundary travel in the request. */
    if (((unsigned int)buffer & 0xF) == 0)
        head = 0;
    else
        head = ((unsigned int)buffer >> 4 << 4) + 0x10 - (unsigned int)buffer;
    if (size < head)
        head = size;
    if (!(mode & 0x20000000))
        sceSifWriteBackDCache((void *)buffer, size);
    buffer = (const void *)((unsigned int)buffer | 0x20000000);
    request->head_size = head;
    for (j = 0; j < head; j++)
        request->head[j] = ((const unsigned char *)buffer)[j];

    if (F_call_rpc(D_01FE7040, 3, 0, &D_01FE5940, 0x30, D_01FE6580, 4, 0, 0, nowait & 0x8000) < 0) {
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
    if (nowait & 0x8000) {
        DeleteSema(sid);
        return 0;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}
