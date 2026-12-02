/*
 * USA boot interval [0x01ED5D60, 0x01ED5FCC).
 * The isolated SN link with sdk991111 emits 596 of 620 body bytes.
 * 104 word positions differ, starting at +0x64.
 * Trace the lifetime of the selected asynchronous semaphore across each RPC
 * error edge before retrying.
 */

/* Read through the file I/O RPC queue. */
struct FsReadRequest {
    int sema;
    int *result;
    int result_size;
    int fd;
    void *buffer;
    int size;
    int reserved;
    int slot;
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

extern int fs_ready;
extern unsigned char fs_rpc_client[];
extern unsigned char fs_rpc_result[];
extern int F_lock(int function);
extern int ReadQueueStatus(void);
extern int CreateSema(struct SemaParam *parameters);
extern int DeleteSema(int sema);
extern int WaitSema(int sema);
extern void sceSifWriteBackDCache(void *address, int bytes);
extern int fs_call_rpc(void *client, int command, int mode, void *request,
                       int request_size, void *reply, int reply_size,
                       void (*completion)(void *), void *argument, int no_retry);

struct FsIob {
    int fd;
    int mode;
    int pad8;
    int padC;
};

extern struct FsIob *get_iob(int fd);
extern struct FsIob D_01FE6E40[];
extern int SignalSema(int sema);
extern int D_01EFEF58[32];
extern int D_01EFEFEC;
extern struct FsReadRequest fs_call;
extern char D_01F278A8[];

int sceRead(int fd, void *buffer, int size)
{
    struct FsReadRequest *request = &fs_call;
    struct SemaParam parameters;
    struct FsIob *slot;
    int result;
    int mode;
    int sema;
    int async;
    int i;
    int status;

    slot = get_iob(fd);
    F_lock(2);
    if (fs_ready == 0 || slot == 0 || (mode = slot->mode) == 0) {
        ReadQueueStatus();
        return -9;
    }
    request->fd = slot->fd;
    request->slot = slot - D_01FE6E40;
    parameters.max_count = 1;
    parameters.option = (unsigned)D_01F278A8;
    request->buffer = buffer;
    request->size = size;
    parameters.init_count = 0;
    sema = CreateSema(&parameters);
    request->result_size = 4;
    request->result = &result;
    fs_call.sema = sema;

    async = mode & 0x8000;
    if (async) {
        WaitSema(D_01EFEFEC);
        for (i = 0; i < 32; ++i) {
            if (D_01EFEF58[i] == -1) {
                D_01EFEF58[i] = request->sema;
                request->sema = (int)(0U - (unsigned)request->sema);
                break;
            }
        }
        SignalSema(D_01EFEFEC);
    }

    if ((mode & 0x20000000) == 0) {
        sceSifWriteBackDCache((void *)buffer, size);
    }
    sceSifWriteBackDCache(request, 0x20);
    if (fs_call_rpc(fs_rpc_client, 2, 0, &fs_call, 0x20,
                    fs_rpc_result, 4, 0, 0, async) < 0) {
        DeleteSema(sema);
        ReadQueueStatus();
        return -11;
    }
    status = *(int *)((unsigned)fs_rpc_result | 0x20000000U);
    ReadQueueStatus();
    if (status == 0) {
        DeleteSema(sema);
        return -11;
    }
    if (async) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
