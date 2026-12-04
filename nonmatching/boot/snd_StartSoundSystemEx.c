/*
 * USA boot interval [0x01E944A0, 0x01E946FC).
 * The isolated SN link with pinned emits 600 of 604 body bytes.
 * 27 word positions differ, starting at +0x8.
 * Revisit the lifetimes of the request pointer and the shared reply fields
 * after comparing the bind-loop exits.
 */

/* Bind the two sound RPC clients and initialize the command buffers. */
struct SoundRpcClient {
    unsigned char reserved[0x24];
    int server;
};

struct SoundBufferPair {
    unsigned int *buffer[2];
};

struct SoundStartArgs {
    unsigned int *result;
    int mode;
};

struct SoundCounters {
    int counter;
    unsigned long long pending;
};

extern struct SoundBufferPair D_01EF6A98, D_01EF6AB0, D_01EF6AA8;
extern unsigned int D_01FEAE80[], D_01FEBE80[];
extern unsigned int D_01FECE80[], D_01FEDE80[];
extern unsigned int D_01FEEE80[], D_01FEF2C0[];
extern unsigned int D_01FEF700[];
extern unsigned int D_01FEF740;
extern int D_01EF6AF0, D_01EF6AC0;
extern int D_01EF6AA0[2];
extern struct SoundCounters D_01EF6AC8;
extern struct SoundRpcClient D_01FD3390, D_01FD33B8;
extern char D_01F20228[], D_01F20250[];

extern void sceSifInitRpc(unsigned int mode);
extern int sceSifBindRpc(void *client, unsigned int service, int mode);
extern int printf(const char *format, ...);
extern void snd_SendIOPCommandAndWait(int command, int length, void *data);

void snd_StartSoundSystemEx(int mode)
{
    struct SoundStartArgs args;
    int delay;

    D_01EF6A98.buffer[0] = D_01FEAE80;
    D_01EF6A98.buffer[1] = D_01FEBE80;
    D_01EF6AB0.buffer[0] = D_01FEEE80;
    D_01EF6AB0.buffer[1] = D_01FEF2C0;
    D_01EF6AA8.buffer[0] = D_01FECE80;
    D_01EF6AA8.buffer[1] = D_01FEDE80;
    if (mode & 2) {
        D_01EF6AF0 = 1;
    } else {
        D_01EF6AF0 = 0;
    }

    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&D_01FD3390, 0x123456, 0) < 0) {
            printf(D_01F20228, D_01F20250, 181);
            for (;;) {
            }
        }
        delay = 9999;
        do {
            --delay;
        } while (delay != -1);
    } while (D_01FD3390.server == 0);

    D_01EF6AC0 = 0;
    D_01EF6AC8.counter = 0;
    D_01EF6AC8.pending = 0;
    D_01FEF740 = 0;

    do {
        if (sceSifBindRpc(&D_01FD33B8, 0x123457, 0) < 0) {
            printf(D_01F20228, D_01F20250, 202);
            for (;;) {
            }
        }
        delay = 9999;
        do {
            --delay;
        } while (delay != -1);
    } while (D_01FD33B8.server == 0);

    D_01FEF700[0] = 0;
    D_01EF6AA0[0] = 0xFFC;
    D_01EF6AA0[1] = 0xFFC;
    D_01FEAE80[0] = 0;
    args.result = D_01FEF700;
    args.mode = mode;
    D_01FEBE80[0] = 0;
    D_01FEF700[4] = 0;
    snd_SendIOPCommandAndWait(0, sizeof(args), &args);
}
