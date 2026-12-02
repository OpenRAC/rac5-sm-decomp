/*
 * USA boot interval [0x01EC2CE0, 0x01EC2FC8).
 * The isolated SN link with sdk991111 emits 712 of 744 body bytes.
 * 169 word positions differ, starting at +0x4.
 * Revisit version reply and semaphore lifetimes across the separate command
 * bind retries.
 */

/* Bind the CD/DVD RPC client and initialize or release command resources. */
struct CdRpcClient {
    unsigned char reserved[0x24];
    int server;
};

extern struct CdRpcClient D_01FDDE68;
extern int D_01FDDEC0;
extern int D_01EFD900[4];
extern int SCE_CD_debug;
extern int D_01EFC720, D_01EFC724, D_01EFC728, D_01EFC72C;
extern int D_01EFC738, D_01EFC73C, D_01EFC744, D_01EFC748;
extern int D_01EFC74C, D_01EFC750, D_01EFC754, D_01EFC758, D_01EFC75C;
extern char D_01F264B8[], D_01F264D8[];

extern int sceCdSyncS(int mode);
extern void sceSifInitRpc(unsigned int mode);
extern int sceSifBindRpc(void *client, unsigned int service, int mode);
extern int sceSifCallRpc(void *client, int command, int mode, void *request,
                        int request_size, void *reply, int reply_size,
                        void (*completion)(void *), void *argument);
extern void sceSifWriteBackDCache(void *address, int bytes);
extern void scePrintf(const char *format, ...);
extern void func_01EC2708(void);
extern void cmd_sem_init(void);
extern int func_01EC2800(void);

int sceCdInit(int mode)
{
    int bind_status;
    int delay;
    int status;
    int version;
    int service_version;
    int minimum_support;
    int *reply;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    D_01EFC724 = 1;
    D_01EFC748 = -1;
    D_01EFC74C = -1;
    D_01EFC73C = -1;
    D_01EFC754 = -1;
    D_01EFC750 = -1;
    D_01EFC738 = 0;
    D_01EFC75C = (int)((unsigned)D_01EFC75C + 1U);
    D_01EFC758 = -1;

    for (;;) {
        bind_status = sceSifBindRpc(&D_01FDDE68, 0x80000592U, 0);
        if (bind_status < 0) {
            if (SCE_CD_debug > 0) {
                scePrintf(D_01F264B8, bind_status, D_01EFC75C);
            }
            delay = 0x100000;
            do {
                --delay;
            } while (delay != -1);
        } else if (D_01FDDE68.server == 0) {
            delay = 0x100000;
            do {
                --delay;
            } while (delay != -1);
        } else {
            break;
        }
    }

    D_01FDDEC0 = mode;
    D_01EFC758 = 0;
    sceSifWriteBackDCache(&D_01FDDEC0, 4);
    reply = D_01EFD900;
    if (sceSifCallRpc(&D_01FDDE68, 0, 0, &D_01FDDEC0, 4,
                      reply, 0x10, 0, 0) < 0) {
        D_01EFC724 = 0;
        return 0;
    }

    minimum_support = *(int *)((unsigned)&reply[3] | 0x20000000U);
    version = *(int *)((unsigned)&reply[1] | 0x20000000U);
    service_version = *(int *)((unsigned)&reply[2] | 0x20000000U);
    status = 1;
    if (minimum_support == 0xFE) {
        SCE_CD_debug = 1;
    } else if (minimum_support != 0xFF) {
        if (minimum_support >= version) {
            version = (int)((unsigned)version + 255U);
        }
        if (minimum_support >= service_version) {
            service_version = (int)((unsigned)service_version + 255U);
        }
        if ((version >> 8) < 2 || (service_version >> 8) < 2) {
            status = 2;
        }
    }
    D_01EFC724 = 0;

    if (mode == 5) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_01F264D8);
        }
        func_01EC2708();
        D_01EFC728 = -1;
        D_01EFC72C = -1;
        D_01EFC720 = -1;
        D_01EFC744 = 0;
    } else {
        cmd_sem_init();
        func_01EC2800();
        D_01EFC744 = 1;
    }
    return status;
}
