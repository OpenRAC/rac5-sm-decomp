/* RAC5 role
 * Symbol: func_01ED6478
 * Name: CallWithPath
 * Kind: descriptive
 * Subsystem: File I/O / File server
 * Confidence: high
 * Behavior: Runs a file command that only needs a path, such as removing a
 *   file. Copies at most 1023 characters of the path into the request, sends
 *   the request and waits for the reply. Returns the result of the server or
 *   -11 when the call fails.
 * Evidence: sceRemove, sceRmdir, sceDopen and sceUmount call this body with
 *   different command numbers. It uses the same client, request record and
 *   lock as sceIoctl2.
 * Scope: SCUS_976.15, BOOT 0x01ED6478, one placement
 */

/* USA boot 0x01ED6478, 432 bytes. */
struct FsPathRequest {
    int semaphore;
    int *result;                    /* 0x04 */
    int result_size;                /* 0x08 */
    char path[0x400];               /* 0x0C */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsPathRequest D_01FE5940;
extern unsigned char D_01FE7040[];
extern unsigned char D_01FE6580[];
extern int fs_ready;
extern int F_lock(int operation);
extern void F_unlock(void);
extern int sceFsInit(void);
extern int CreateSema(struct SemaParam *parameters);
extern int DeleteSema(int semaphore);
extern int WaitSema(int semaphore);
extern int F_call_rpc(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_01ED6478(const char *path, int command)
{
    struct FsPathRequest *request = &D_01FE5940;
    struct SemaParam parameters;
    int result;
    int semaphore;
    int status;
    int length;

    F_lock(command);
    if (fs_ready == 0)
        sceFsInit();
    for (length = 0; length < 0x400 && (request->path[length] = path[length]) != 0; length++)
        ;
    if (length == 0x400) {
        request->path[0x3FF] = 0;
        length = 0x3FF;
    }
    parameters.max_count = 1;
    parameters.init_count = 0;
    parameters.option = (unsigned int)"SceStdioCCodeSema";
    semaphore = CreateSema(&parameters);
    request->semaphore = semaphore;
    request->result = &result;
    request->result_size = 4;
    if (F_call_rpc(D_01FE7040, command, 0, &D_01FE5940, length + 13,
                   D_01FE6580, 4, 0, 0, 0) < 0) {
        DeleteSema(semaphore);
        F_unlock();
        return -11;
    }
    status = *(int *)((unsigned int)D_01FE6580 | 0x20000000);
    F_unlock();
    if (status == 0) {
        DeleteSema(semaphore);
        return -11;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    return result;
}
