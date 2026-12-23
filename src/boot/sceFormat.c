/* RAC5 role
 * Symbol: sceFormat
 * Name: sceFormat
 * Kind: recovered
 * Subsystem: File I/O / Files
 * Confidence: high
 * Behavior: Sends a format request to the file server on the I/O processor
 *   and waits for the answer. The request holds the device name, an optional
 *   block device name and up to 1024 argument bytes. Names are cut at 1023
 *   characters. Starts the file server connection when it is not ready.
 *   Returns the result of the request, -7 when the arguments are too long or
 *   -11 when the call fails.
 * Evidence: The boot symbol table names this address. The semaphore is named
 *   SceStdioFormatSema, and the request goes out through F_call_rpc with
 *   command 14 in the same shared buffer that sceIoctl2 and sceClose use.
 * Scope: SCUS_976.15, BOOT 0x01ED6820, one placement
 */

/* USA boot 0x01ED6820, 640 bytes. */
struct FsFormatRequest {
    int semaphore;
    int *result;
    int result_size;
    char device[0x400];
    char block_device[0x400];
    char arguments[0x400];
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

extern struct FsFormatRequest D_01FE5940;
extern unsigned char D_01FE7040[];
extern unsigned char D_01FE6580[];
extern int fs_ready;
extern const char D_01F27938[];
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

int sceFormat(const char *device, const char *block_device,
              const void *arguments, int argument_size)
{
    struct FsFormatRequest *request = &D_01FE5940;
    struct SemaParam parameters;
    int result;
    int semaphore;
    int status;
    int i;

    F_lock(0xE);
    if (fs_ready == 0)
        sceFsInit();

    for (i = 0; i < 0x400; i++) {
        if ((request->device[i] = device[i]) == 0)
            break;
    }
    if (i == 0x400)
        request->device[0x3FF] = 0;

    if (block_device == 0) {
        request->block_device[0] = 0;
    } else {
        for (i = 0; i < 0x400; i++) {
            if ((request->block_device[i] = block_device[i]) == 0)
                break;
        }
        if (i == 0x400)
            request->block_device[0x3FF] = 0;
    }

    if (argument_size > 0x400) {
        F_unlock();
        return -7;
    }
    for (i = 0; i < argument_size; i++)
        request->arguments[i] = ((const char *)arguments)[i];
    request->argument_size = argument_size;

    parameters.max_count = 1;
    parameters.option = (unsigned int)D_01F27938;
    parameters.init_count = 0;
    semaphore = CreateSema(&parameters);
    request->semaphore = semaphore;
    request->result = &result;
    request->result_size = 4;
    sceSifWriteBackDCache(&D_01FE5940, sizeof(*request));

    if (F_call_rpc(D_01FE7040, 0xE, 0, &D_01FE5940, sizeof(*request),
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
