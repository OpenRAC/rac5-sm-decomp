/* RAC5 role
 * Symbol: RAD_IOPStartUp
 * Name: RAD_IOPStartUp
 * Kind: recovered
 * Subsystem: RAD I/O processor link / Start-up
 * Confidence: high
 * Behavior: Starts the link to the I/O processor on the first call and only
 *   counts later calls. Allocates up to 16 read buffers of 4096 bytes and, for
 *   flags 1 and 2, two stream buffers of 2048 bytes, sends the module
 *   IOPSideData to the given I/O memory, empties the request queues, installs
 *   the command handler and loads the module with the command number as its
 *   argument. Returns 1, or 0 after undoing the count when the memory address
 *   is missing or not aligned to 64 bytes, or when a step fails.
 * Evidence: The boot symbol table names this address and IOPSideData.
 *   sceSifSetDma, sceSifAddCmdHandler and sceSifLoadModuleBuffer do the
 *   transfer, the handler and the load; D_01FD3D78, D_01FD3DC8 and D_01FD3E08
 *   are the queue heads that the other RAD_IOP functions walk. The meaning of
 *   flag 16, which becomes the last argument digit, is not established.
 * Scope: SCUS_976.15, BOOT 0x01EAEBB0, one placement
 */

/* USA boot 0x01EAEBB0, 968 bytes. The request states, the links and the
 * queue words are volatile because the reply handler func_01EAE848 changes them
 * at interrupt time.
 */
typedef struct FileOpen {
    int fields00[6];
    struct FileOpen *volatile prev;     /* 0x18 */
    struct FileOpen *volatile next;     /* 0x1C */
} FileOpen;

typedef struct FileRead {
    volatile int state;
    volatile int result;
    int fields08[6];
    struct FileRead *volatile prev;     /* 0x20 */
    struct FileRead *volatile next;     /* 0x24 */
} FileRead;

typedef struct FileSignal {
    int fields00[4];
    struct FileSignal *volatile prev;   /* 0x10 */
    struct FileSignal *volatile next;   /* 0x14 */
} FileSignal;

typedef struct SoundCallback {
    int fields00[6];
    struct SoundCallback *volatile prev;    /* 0x18 */
    struct SoundCallback *volatile next;    /* 0x1C */
} SoundCallback;

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} SifDmaData;

extern int D_01EFC160;
extern unsigned char *D_01EFC1C0[2];
extern unsigned int D_01FD3E84;
extern unsigned char *D_01FD3E88[16];
extern unsigned int D_01FD4100;
extern unsigned int D_01FD4108[2];
extern unsigned char IOPSideData[];
extern volatile int D_01FD3D28;
extern volatile int D_01FD3D24;
extern volatile int D_01FD3D2C;
extern FileOpen *volatile D_01FD3E48;
extern FileRead *volatile D_01FD3E4C;
extern FileOpen D_01FD3D38;
extern FileOpen D_01FD3D58;
extern FileRead D_01FD3D78;
extern FileRead D_01FD3DA0;
extern FileSignal D_01FD3E50;
extern FileSignal D_01FD3E68;
extern SoundCallback D_01FD3DC8[2];
extern SoundCallback D_01FD3E08[2];
extern int D_01FD3D10;
extern int D_01FD3D14;
extern int D_01FD3D18;
extern int D_01FD3D1C;
extern int D_01FD3D20;
extern unsigned char D_01FD3C50[];

extern void *radmalloc(unsigned int);
extern void radfree(void *);
extern void SyncDCache(void *, void *);
extern unsigned int sceSifSetDma(SifDmaData *, int);
extern int sceSifDmaStat(unsigned int);
extern void sceSifInitCmd(void);
extern int sceSifSetCmdBuffer(void *, int);
extern void sceSifAddCmdHandler(unsigned int, void *, void *);
extern int sceSifLoadModuleBuffer(unsigned int, int, const char *);
extern int DIntr(void);
extern int EIntr(void);
extern void func_01EAE848(void *, void *);

static __inline__ char *IntToString(char *buffer, int value, int *length)
{
    char *out;
    int negative;

    buffer[15] = 0;
    negative = value < 0;
    if (negative)
        value = -value;
    out = buffer + 15;
    do {
        *--out = value % 10 + '0';
        value /= 10;
    } while (value != 0);
    if (negative)
        *--out = '-';
    if (length != 0) {
        char *start = out - 15;

        *length = buffer - start;
    }
    return out;
}

int RAD_IOPStartUp(unsigned int buffers, int command, unsigned int iop_memory, unsigned int flags)
{
    char number[32];
    SifDmaData dma;
    int length;
    unsigned char *memory;
    unsigned int next;
    unsigned int extra;
    unsigned int id;
    unsigned int i;
    int old;
    char *arguments;

    if (++D_01EFC160 == 1) {
        if (iop_memory == 0 || (iop_memory & 63) != 0)
            goto release;
        if (buffers > 16)
            buffers = 16;
        extra = 0;
        if (flags & 1)
            extra++;
        if (flags & 2)
            extra++;
        D_01FD3E84 = buffers;
        memory = radmalloc(buffers * 4096 + extra * 2048);
        if (memory == 0)
            goto fail;
        SyncDCache(memory, memory + buffers * 4096 - 1);
        D_01FD3E88[0] = memory;
        for (i = 0; i < buffers; i++) {
            D_01FD3E88[i] = memory;
            memory += 4096;
        }
        D_01FD4100 = iop_memory;
        next = iop_memory + 4096;
        if (flags & 1) {
            D_01EFC1C0[0] = memory;
            D_01FD4108[0] = next;
            next += 2048;
            memory += 2048;
        } else {
            D_01EFC1C0[0] = 0;
            D_01FD4108[0] = 0;
        }
        if (flags & 2) {
            D_01EFC1C0[1] = memory;
            D_01FD4108[1] = next;
        } else {
            D_01EFC1C0[1] = 0;
            D_01FD4108[1] = 0;
        }
        dma.data = (unsigned int)IOPSideData;
        dma.addr = D_01FD4100;
        dma.size = 7176;
        dma.mode = 0;
        id = sceSifSetDma(&dma, 1);
        if (id == 0)
            goto release;
        D_01FD3D28 = 0;
        D_01FD3D24 = 0;
        D_01FD3E48 = 0;
        D_01FD3E4C = 0;
        D_01FD3D38.next = &D_01FD3D58;
        D_01FD3D58.prev = &D_01FD3D38;
        D_01FD3D78.next = &D_01FD3DA0;
        D_01FD3DA0.prev = &D_01FD3D78;
        D_01FD3E50.next = &D_01FD3E68;
        D_01FD3E68.prev = &D_01FD3E50;
        D_01FD3DC8[0].next = &D_01FD3E08[0];
        D_01FD3E08[0].prev = &D_01FD3DC8[0];
        D_01FD3DC8[1].next = &D_01FD3E08[1];
        D_01FD3E08[1].prev = &D_01FD3DC8[1];
        D_01FD3D18 = -1;
        if (command == -1) {
            D_01FD3D1C = 1;
            sceSifInitCmd();
            old = DIntr();
            sceSifSetCmdBuffer(D_01FD3C50, 16);
            D_01FD3D20 = 11;
        } else {
            D_01FD3D1C = 0;
            D_01FD3D20 = command;
            old = DIntr();
        }
        sceSifAddCmdHandler(D_01FD3D20, func_01EAE848, &D_01FD3D14);
        if (old)
            EIntr();
        while (sceSifDmaStat(id) >= 0)
            ;
        arguments = IntToString(number, command, &length);
        arguments[length + 1] = (flags & 16) ? '0' : '1';
        arguments[length + 2] = 0;
        D_01FD3D2C = 0;
        D_01FD3D10 = sceSifLoadModuleBuffer(D_01FD4100, length + 3, arguments);
        if (D_01FD3D10 >= 0)
            return 1;
release:
        radfree(D_01FD3E88[0]);
fail:
        D_01EFC160--;
        return 0;
    }
    return 1;
}
