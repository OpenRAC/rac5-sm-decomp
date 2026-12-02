/*
 * USA boot interval [0x01ED7AE0, 0x01ED7D88).
 * All 680 body bytes match at the isolated SN link with sdk991111.
 * Review original delay-slot loads, then submit the complete body for the
 * coordinator boot gate.
 */

/* Issue a synchronous device-control request through the file I/O server. */
struct FsDevctlRequest {
    int sema;
    int *result;
    int result_size;
    char device[0x400];
    unsigned char argument[0x400];
    int command;
    unsigned argument_size;
    void *output;
    unsigned output_size;
};

/* Only the fields used by the special request are described here. */
struct FsDevctlTransfer {
    unsigned reserved;
    unsigned count;
    void *buffer;
    unsigned item_bytes;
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

extern struct FsDevctlRequest fs_call;
extern char D_01F27A28[];
extern int sceFsInit(void);

int sceDevctl(const char *device, int command, const void *argument,
              unsigned argument_size, void *output, unsigned output_size)
{
    struct FsDevctlRequest *request;
    const unsigned char *bytes = argument;
    const struct FsDevctlTransfer *transfer = argument;
    struct SemaParam parameters;
    int sema;
    int result;
    int status;
    int rpc_command;
    int i;

    F_lock(0x17);
    request = &fs_call;
    if (fs_ready == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; ++i) {
        if ((request->device[i] = device[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        request->device[0x3FF] = 0;
    }
    if (argument_size > 0x400 || output_size > 0x400) {
        ReadQueueStatus();
        return -22;
    }
    if (command == 0x4601) {
        if (transfer->count == 0) {
            ReadQueueStatus();
            return 0;
        }
        if (transfer->item_bytes == 0) {
            ReadQueueStatus();
            return -22;
        }
    }
    for (i = 0; (unsigned)i < argument_size; ++i) {
        request->argument[i] = bytes[i];
    }
    request->argument_size = argument_size;
    parameters.max_count = 1;
    parameters.option = (unsigned)D_01F27A28;
    request->command = command;
    parameters.init_count = 0;
    sema = CreateSema(&parameters);
    request->output_size = output_size;
    request->result_size = 4;
    request->result = &result;
    request->output = output;
    request->sema = sema;
    if (command == 0x4601) {
        rpc_command = 0x1C;
        sceSifWriteBackDCache(transfer->buffer,
                              (int)(transfer->count * transfer->item_bytes));
    } else {
        rpc_command = 0x17;
    }
    sceSifWriteBackDCache(&fs_call, 0x81C);
    if (fs_call_rpc(fs_rpc_client, rpc_command, 0, &fs_call, 0x81C,
                    fs_rpc_result, 4, 0, 0, 0) < 0) {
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
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
