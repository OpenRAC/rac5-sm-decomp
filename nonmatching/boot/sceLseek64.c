/*
 * USA SCUS_976.15 boot sceLseek64 at 0x01ED78A0.
 * 572-byte retail body, measured with sdk991111 -O2 -G0 and the pinned GNU
 * assembler.
 * Isolated SN link produced 572 bytes with 58 differing words, first at +0x8.
 * Revisit the shared seek register lifetimes while retaining the 64-bit
 * request offset and result.
 */

typedef struct {
    int count;
    int max_count;
    int initial_count;
    int waiting;
    int attributes;
    const char *name;
} SemaParameters;

extern int CreateSema(SemaParameters *);
extern int WaitSema(int);
extern int SignalSema(int);
extern int DeleteSema(int);
extern int func_1ED5350(int operation);
extern int func_1ED5380(void);
extern int func_1ED4DE0(void *, int, int, void *, int, void *, int,
                         void (*)(void *), void *, int);
extern unsigned char D_01FE6580[];
extern unsigned char D_01FE7040[];
extern int D_01EFEFDC;

typedef struct {
    int remote_handle;
    int flags;
    int reserved08[2];
} FileSlot;

typedef struct {
    int semaphore;
    long long *result;
    int result_size;
    int remote_handle;
    long long offset;
    int whence;
    int slot;
} SeekRequest;

extern SeekRequest D_01FE5940;
extern FileSlot D_01FE6E40[32];
extern FileSlot *func_1ED4ED0(unsigned int);
extern int D_01EFEFEC;
extern int D_01EFEF58[32];
extern const char D_01F27A10[];

long long sceLseek64(unsigned int descriptor, long long offset, int whence)
{
    SemaParameters semaphore;
    long long result;
    FileSlot *slot;
    SeekRequest *request = &D_01FE5940;
    int id, flags, async, i, reply;

    slot = func_1ED4ED0(descriptor);
    func_1ED5350(0x16);
    if (!D_01EFEFDC || !slot || (flags = slot->flags) == 0) {
        func_1ED5380();
        return -9;
    }

    request->remote_handle = slot->remote_handle;
    request->offset = offset;
    request->whence = whence;
    request->slot = slot - D_01FE6E40;

    semaphore.max_count = 1;
    semaphore.name = D_01F27A10;
    semaphore.initial_count = 0;
    async = flags & 0x8000;
    id = CreateSema(&semaphore);
    request->result_size = 8;
    request->result = &result;
    request->semaphore = id;

    if (async) {
        WaitSema(D_01EFEFEC);
        for (i = 0; i < 32; ++i) {
            if (D_01EFEF58[i] == -1) {
                D_01EFEF58[i] = request->semaphore;
                request->semaphore = -request->semaphore;
                break;
            }
        }
        SignalSema(D_01EFEFEC);
    }

    if (func_1ED4DE0(D_01FE7040, 0x16, 0, request, 0x20,
                      D_01FE6580, 4, 0, 0, async) < 0) {
        DeleteSema(id);
        func_1ED5380();
        return -11;
    }
    reply = *(volatile int *)((unsigned int)D_01FE6580 | 0x20000000);
    func_1ED5380();
    if (!reply) {
        DeleteSema(id);
        return -11;
    }
    if (async) {
        DeleteSema(id);
        return 0;
    }
    WaitSema(id);
    DeleteSema(id);
    return result;
}
