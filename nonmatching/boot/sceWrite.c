/*
 * USA boot interval [0x01ED5FD0, 0x01ED6290).
 * The isolated SN link with sdk991111 emits 672 of 704 body bytes.
 * 130 word positions differ, starting at +0x4.
 * Review the unaligned prefix, dispatch pointer, and semaphore lifetimes
 * across the request construction branches.
 */

/* Write through the file I/O RPC queue. */
struct FsWriteRequest {
    int sema;
    int *result;
    int result_size;
    int fd;
    const void *buffer;
    int size;
    int prefix_size;
    unsigned char prefix[16];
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
extern struct FsWriteRequest fs_call;
extern char D_01F278C0[];

int sceWrite(int fd, const void *buffer, int size)
{
    struct FsWriteRequest *request = &fs_call;
    struct SemaParam parameters;
    struct FsIob *slot;
    int result;
    int mode;
    int sema;
    int async;
    int i;
    int status;
    int prefix;
    const unsigned char *uncached;

    slot = get_iob(fd);
    F_lock(3);
    if (fs_ready == 0 || slot == 0 || (mode = slot->mode) == 0) {
        ReadQueueStatus();
        return -9;
    }
    request->fd = slot->fd;
    request->slot = slot - D_01FE6E40;
    parameters.max_count = 1;
    parameters.option = (unsigned)D_01F278C0;
    request->size = size;
    request->buffer = buffer;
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

    prefix = (unsigned)buffer & 15;
    if (prefix) {
        prefix = 16 - prefix;
    }
    if (size < prefix) {
        prefix = size;
    }
    if ((mode & 0x20000000) == 0) {
        sceSifWriteBackDCache((void *)buffer, size);
    }
    uncached = (const unsigned char *)((unsigned)buffer | 0x20000000U);
    request->prefix_size = prefix;
    for (i = 0; i < prefix; ++i) {
        request->prefix[i] = uncached[i];
    }
    if (fs_call_rpc(fs_rpc_client, 3, 0, &fs_call, 0x30,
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
