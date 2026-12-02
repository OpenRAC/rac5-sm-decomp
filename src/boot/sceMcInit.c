/*
 * USA boot interval [0x01EC3A78, 0x01EC3D10).
 * All 664 body bytes match at the isolated SN link with sdk991111.
 * Submit the complete body and caller evidence for the coordinator review and
 * boot gate.
 */

/* Set up both memory-card semaphores and check the server versions. */
struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

extern int MC_SEMA[], MC_SYNC_SEMA[], MC_THREAD_ID[];
extern MemoryCardRpcClient MC_CLIENT;
extern unsigned char D_01FDDF80[];
extern int MC_OUTBUF[];
extern char D_01F265A0[], D_01F265B0[], D_01F265C8[], D_01F265E0[];
extern char D_01F26600[], D_01F26628[];

extern int CreateSema(struct SemaParam *p);
extern int DeleteSema(int sema);
extern int WaitSema(int sema);
extern int SignalSema(int sema);
extern int DelayThread(int usec);
extern int sceMcSync(int mode, int *command, int *result);
extern void sceSifInitRpc(unsigned int mode);
extern int sceSifBindRpc(void *client, unsigned int service, int mode);
extern int sceSifCallRpc(void *client, int command, int mode, void *request,
                        int request_size, void *reply, int reply_size,
                        void (*completion)(void *), void *argument);
extern void scePrintf(const char *format, ...);
extern int func_01EC4F28(void);

int sceMcInit(void)
{
    struct SemaParam parameters;
    int attempts = 0;

    if (MC_SEMA[0] < 0) {
        parameters.init_count = 1;
        parameters.option = (unsigned)D_01F265A0;
        parameters.max_count = 1;
        MC_SEMA[0] = CreateSema(&parameters);
        if (MC_SEMA[0] == -1) {
            return -101;
        }
        parameters.max_count = 1;
        parameters.init_count = 0;
        parameters.option = (unsigned)D_01F265B0;
        MC_SYNC_SEMA[0] = CreateSema(&parameters);
        if (MC_SYNC_SEMA[0] == -1) {
            DeleteSema(MC_SEMA[0]);
            MC_SEMA[0] = -1;
            return -101;
        }
    }

    sceMcSync(0, 0, 0);
    WaitSema(MC_SEMA[0]);
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&MC_CLIENT, 0x80000400U, 0) < 0) {
            scePrintf(D_01F265C8);
            for (;;) {
            }
        }
        if (MC_CLIENT.is_initialized) {
            break;
        }
        DelayThread(10000);
        if (++attempts >= 512) {
            /* Retail keeps the created semaphores on this timeout. */
            scePrintf(D_01F265E0);
            return -91;
        }
    }

    MC_THREAD_ID[0] = func_01EC4F28();
    if (MC_THREAD_ID[0] < 0) {
        DeleteSema(MC_SEMA[0]);
        MC_SEMA[0] = -1;
        DeleteSema(MC_SYNC_SEMA[0]);
        MC_SYNC_SEMA[0] = -1;
        return -101;
    }

    if (sceSifCallRpc(&MC_CLIENT, 0xFE, 0, D_01FDDF80, 0x30,
                      MC_OUTBUF, 0xC, 0, 0) < 0) {
        MC_CLIENT.is_initialized = 0;
        DeleteSema(MC_SEMA[0]);
        MC_SEMA[0] = -1;
        DeleteSema(MC_SYNC_SEMA[0]);
        MC_SYNC_SEMA[0] = -1;
        return -91;
    }

    if (MC_OUTBUF[1] < 0x20A) {
        scePrintf(D_01F26600);
        MC_CLIENT.is_initialized = 0;
        DeleteSema(MC_SEMA[0]);
        MC_SEMA[0] = -1;
        DeleteSema(MC_SYNC_SEMA[0]);
        MC_SYNC_SEMA[0] = -1;
        return -120;
    }
    if (MC_OUTBUF[2] < 0x20E) {
        scePrintf(D_01F26628);
        MC_CLIENT.is_initialized = 0;
        DeleteSema(MC_SEMA[0]);
        MC_SEMA[0] = -1;
        DeleteSema(MC_SYNC_SEMA[0]);
        MC_SYNC_SEMA[0] = -1;
        return -121;
    }

    SignalSema(MC_SEMA[0]);
    return MC_OUTBUF[0];
}
