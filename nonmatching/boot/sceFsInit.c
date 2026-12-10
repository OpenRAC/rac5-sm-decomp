/* USA boot file-server setup (520 body bytes).
 * Measured 10 December 2026: all 520 body bytes are exact after an isolated
 * SN link under sdk991111 -O2 -G0 with the GNU assembler. The two uncached
 * reply reads are written inline, and the ready flag is set after the
 * following global store. Rebuilt tools; unaccepted witness.
 */
struct FsInitSlot {
    int fd;
    int flags;
    int reserved8;
    int reservedC;
};

struct FsInitClient {
    int request;
    int rpc_id;
    int semaphore;
    unsigned char other[0x18];
    void *server;
};

struct FsInitCallback {
    void (*function)(void *);
    void *argument;
};

struct FsInitBuffers {
    unsigned char *reply[2];
};

struct FsInitWord {
    int value;
} __attribute__((packed));

struct FsInitReply {
    struct FsInitWord server_token;
    struct FsInitWord version;
} __attribute__((packed));

extern struct FsInitClient D_01FE7040;
extern struct FsInitCallback D_01FE70C0;
extern unsigned char D_01FE7080[];
extern struct FsInitSlot D_01FE6E40[32];
extern struct FsInitBuffers D_01FE5900;
extern unsigned char D_01FE65C0[][0x440];
extern struct FsInitReply D_01FE6580;
extern struct FsInitWord D_01FE7068;
extern int fs_ready;
extern int D_01EFEFE0;
extern int D_01EFEFE8;

extern void sceSifInitRpc(unsigned int mode);
extern int DIntr(void);
extern int EIntr(void);
extern unsigned int sceSifAddCmdHandler(unsigned int command,
                                       void (*handler)(void *, void *),
                                       void *argument);
extern void func_01ED4F40(void *packet, void *argument);
extern void func_01ED5430(void *packet, void *argument);
extern int sceSifBindRpc(struct FsInitClient *client, int service, int mode);
extern void func_01ED4CE0(void);
extern int WaitSema(int semaphore);
extern int SignalSema(int semaphore);
extern int F_call_rpc(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int sceFsInit(void)
{
    struct FsInitCallback *callback = &D_01FE70C0;
    int interrupts_enabled;
    int delay;
    struct FsInitSlot *slot;
    struct FsInitWord *server_token;
    struct FsInitWord *reply_version;
    struct FsInitWord version;

    sceSifInitRpc(0);
    callback->function = 0;
    callback->argument = 0;
    interrupts_enabled = DIntr();
    sceSifAddCmdHandler(0x80000011U, func_01ED4F40, D_01FE7080);
    sceSifAddCmdHandler(0x80000013U, func_01ED5430, callback);
    if (interrupts_enabled)
        EIntr();

    for (;;) {
        if (sceSifBindRpc(&D_01FE7040, (int)0x80000001U, 0) < 0)
            return -22;
        if (D_01FE7040.server != 0)
            break;
        for (delay = 0x100000; delay-- != 0; ) {
        }
    }

    func_01ED4CE0();
    WaitSema(D_01EFEFE8);
    for (slot = D_01FE6E40; slot < D_01FE6E40 + 32; ++slot)
        slot->flags = 0;
    SignalSema(D_01EFEFE8);

    D_01FE5900.reply[0] = D_01FE65C0[0];
    D_01FE5900.reply[1] = D_01FE65C0[1];
    if (F_call_rpc(&D_01FE7040, 0xFF, 0, &D_01FE5900, 8,
                   &D_01FE6580, 8, 0, 0, 0) < 0)
        return -0x10001;

    D_01FE7068 = *(struct FsInitWord *)((unsigned int)&D_01FE6580.server_token | 0x20000000U);
    version = *(struct FsInitWord *)((unsigned int)&D_01FE6580.version | 0x20000000U);

    D_01EFEFE0 = version.value == 2;
    fs_ready = 1;
    return 0;
}
