/*
 * USA boot [0x01ED6290, 0x01ED6478).
 * The isolated SN link reproduces all 488 bytes with sdk991111 -O2 -G0
 * and the pinned GNU assembler. Complete boot qualification is pending.
 * The slot lookup precedes the file-control request lock.
 */
struct IoctlFileSlot {
    int fd;
    int flags;
    int reserved8;
    int reservedC;
};

struct FsIoctlRequest {
    int semaphore;
    int *result;
    int result_size;
    int handle;
    unsigned int command;
    unsigned char input[0x400];
    void *output;
    unsigned int output_size;
    unsigned int input_size;
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

typedef char FsIoctlRequest_size[sizeof(struct FsIoctlRequest) == 0x420 ? 1 : -1];

extern struct FsIoctlRequest D_01FE5940;
extern unsigned char D_01FE7040[];
extern unsigned char D_01FE6580[];
extern int fs_ready;
extern const char D_01F278F0[];
extern struct IoctlFileSlot *F_iob_lookup(unsigned int fd);
extern int F_lock(int operation);
extern void F_unlock(void);
extern int sceFsInit(void);
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern int CreateSema(struct SemaParam *parameters);
extern int DeleteSema(int semaphore);
extern int WaitSema(int semaphore);
extern void sceSifWriteBackDCache(void *address, int size);
extern int F_call_rpc(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int sceIoctl2(int fd, unsigned int command, void *input,
              unsigned int input_size, void *output, unsigned int output_size)
{
    struct FsIoctlRequest *request = &D_01FE5940;
    struct IoctlFileSlot *slot;
    struct SemaParam parameters;
    int result;
    int semaphore;
    int status;

    slot = F_iob_lookup(fd);
    F_lock(0x1A);
    if (fs_ready == 0)
        sceFsInit();

    if (slot == 0 || slot->flags == 0) {
        F_unlock();
        return -9;
    }
    if (input_size > 0x400 || output_size > 0x400) {
        F_unlock();
        return -22;
    }
    if (input == 0)
        request->input_size = 0;
    else
        memcpy(request->input, input, input_size);

    request->handle = slot->fd;
    request->command = command;
    /* The request keeps the supplied length even when input is null. */
    request->input_size = input_size;
    parameters.max_count = 1;
    parameters.option = (unsigned int)D_01F278F0;
    parameters.init_count = 0;
    semaphore = CreateSema(&parameters);

    request->output_size = output_size;
    request->result = &result;
    request->result_size = 4;
    request->output = output;
    request->semaphore = semaphore;
    sceSifWriteBackDCache(&D_01FE5940, sizeof(*request));

    if (F_call_rpc(D_01FE7040, 0x1A, 0, &D_01FE5940, sizeof(*request),
                   D_01FE6580, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        F_unlock();
        return -11;
    }

    status = *(int *)((unsigned int)D_01FE6580 | 0x20000000U);
    F_unlock();
    if (status == 0) {
        DeleteSema(semaphore);
        return -11;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    return result;
}
