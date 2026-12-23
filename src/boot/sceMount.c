/* RAC5 role
 * Symbol: sceMount
 * Name: sceMount
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Sends a mount request to the file server: copies the mount
 *   point, the device name and up to 1024 bytes of argument data into the
 *   shared request block, issues command 0x14 and waits on a semaphore for the
 *   reply. Returns the server result, -7 when the argument data is too long
 *   and -11 when the call fails.
 * Evidence: The boot symbol table names this address. It uses the lock, the
 *   request block D_01FE5940 and the call sequence of sceIoctl2, and creates
 *   its semaphore with the string SceStdioMountSema.
 * Scope: SCUS_976.15, BOOT 0x01ED7600, one placement
 */

/* USA boot 0x01ED7600, 640 bytes. */
struct FsMountRequest {
    int semaphore;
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
    unsigned int attr;
    unsigned int option;
};

extern struct FsMountRequest D_01FE5940;
extern unsigned char D_01FE7040[];
extern unsigned char D_01FE6580[];
extern int fs_ready;
extern const char D_01F279F8[];
extern int F_lock(int operation);
extern void F_unlock(void);
extern int sceFsInit(void);
extern int CreateSema(struct SemaParam *parameters);
extern int DeleteSema(int semaphore);
extern int WaitSema(int semaphore);
extern void sceSifWriteBackDCache(void *address, int size);
extern int F_call_rpc(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int sceMount(const char *mount_point, const char *device,
             int mode, const void *argument, int argument_size)
{
    struct FsMountRequest *request = &D_01FE5940;
    const unsigned char *bytes = argument;
    struct SemaParam parameters;
    int semaphore;
    int result;
    int status;
    int i;

    F_lock(0x14);
    if (fs_ready == 0)
        sceFsInit();

    for (i = 0; i < 0x400; i++) {
        if ((request->mount_point[i] = mount_point[i]) == 0)
            break;
    }
    if (i == 0x400)
        request->mount_point[0x3FF] = 0;
    for (i = 0; i < 0x400; i++) {
        if ((request->device[i] = device[i]) == 0)
            break;
    }
    if (i == 0x400)
        request->device[0x3FF] = 0;

    if (argument_size > 0x400) {
        F_unlock();
        return -7;
    }
    for (i = 0; i < argument_size; i++)
        request->argument[i] = bytes[i];
    request->argument_size = argument_size;
    request->mode = mode;

    parameters.max_count = 1;
    parameters.option = (unsigned int)D_01F279F8;
    parameters.init_count = 0;
    semaphore = CreateSema(&parameters);

    request->result_size = 4;
    request->result = &result;
    request->semaphore = semaphore;
    sceSifWriteBackDCache(&D_01FE5940, sizeof(*request));

    if (F_call_rpc(D_01FE7040, 0x14, 0, &D_01FE5940, sizeof(*request),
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
