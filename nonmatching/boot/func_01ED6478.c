typedef struct {
    int count, max_count, init_count, wait_threads, attr, option;
} SemaphoreParameters;

typedef struct {
    int semaphore;
    void *result;
    int result_size;
    char path[0x400];
} PathRequest;

extern PathRequest D_01FE5940;
extern int fs_ready;
extern unsigned char fs_rpc_client[], fs_rpc_result[];
extern char D_01F27908[];

extern int H_lock(int);
extern int H_unlock(void);
extern int sceFsInit(void);
extern int CreateSema(SemaphoreParameters *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int H_call_rpc(void *, int, int, void *, int, void *, int, void *, void *, int);

/* Send a path-only filesystem request and wait for completion. */
int func_01ED6478(const char *path, int operation)
{
    PathRequest *request = &D_01FE5940;
    SemaphoreParameters parameters;
    int result;
    int index;
    int semaphore;
    int reply;

    H_lock(operation);
    if (fs_ready == 0)
        sceFsInit();

    for (index = 0; index < 0x400; ++index) {
        if ((request->path[index] = path[index]) == 0)
            break;
    }
    if (index == 0x400) {
        request->path[0x3ff] = 0;
        index = 0x3ff;
    }

    parameters.max_count = 1;
    parameters.option = (int)D_01F27908;
    parameters.init_count = 0;
    semaphore = CreateSema(&parameters);
    request->result = &result;
    request->semaphore = semaphore;
    request->result_size = sizeof(result);

    if (H_call_rpc(fs_rpc_client, operation, 0, request, index + 13,
                   fs_rpc_result, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        H_unlock();
        return -11;
    }

    reply = *(int *)((unsigned int)fs_rpc_result | 0x20000000u);
    H_unlock();
    if (reply == 0) {
        DeleteSema(semaphore);
        return -11;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    return result;
}
