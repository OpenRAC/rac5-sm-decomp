/*
 * USA boot interval [0x01ED7600, 0x01ED7880).
 * The isolated SN link with sdk991111 emits 640 of 640 body bytes.
 * 29 word positions differ, starting at +0x4.
 * Revisit the request address lifetime across the second bounded path copy
 * and the length store.
 */

/* Fill the shared file I/O mount request and wait for its completion. */
struct FsMountRequest {
    int sema;
    int *result;
    int result_size;
    char mount_point[0x400];
    char device[0x400];
    unsigned char argument[0x400];
    int mode;
    int argument_size;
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

extern struct FsMountRequest fs_call;
extern char D_01F279F8[];
extern int sceFsInit(void);

int sceMount(const char *mount_point, const char *device,
             int mode, const void *argument, int argument_size)
{
    struct FsMountRequest *request = &fs_call;
    const unsigned char *bytes = argument;
    struct SemaParam parameters;
    int sema;
    int result;
    int status;
    int i;

    F_lock(0x14);
    if (fs_ready == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; ++i) {
        if ((request->mount_point[i] = mount_point[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        request->mount_point[0x3FF] = 0;
    }
    for (i = 0; i < 0x400; ++i) {
        if ((request->device[i] = device[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        request->device[0x3FF] = 0;
    }
    if (argument_size > 0x400) {
        ReadQueueStatus();
        return -7;
    }
    for (i = 0; i < argument_size; ++i) {
        request->argument[i] = bytes[i];
    }
    request->argument_size = argument_size;
    request->mode = mode;
    parameters.max_count = 1;
    parameters.option = (unsigned)D_01F279F8;
    parameters.init_count = 0;
    sema = CreateSema(&parameters);
    request->result = &result;
    request->result_size = 4;
    request->sema = sema;
    sceSifWriteBackDCache(&fs_call, 0xC14);
    if (fs_call_rpc(fs_rpc_client, 0x14, 0, &fs_call, 0xC14,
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
