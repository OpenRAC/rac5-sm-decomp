/* RAC5 role
 * Symbol: func_01EA3A50
 * Name: SendPadRequest
 * Kind: descriptive
 * Subsystem: Input / Pad library
 * Confidence: high
 * Behavior: Sends the request block of a pad slot to the pad server on the
 *   I/O processor. When the last transfer of the slot is still running it
 *   returns 0. Otherwise it raises the block counter, writes the block back
 *   from the cache, sends its 32 bytes to one of two server buffers chosen by
 *   the low counter bit, stores the transfer number and returns 1. A refused
 *   transfer returns 0; both failures can print a message.
 * Evidence: scePadSetActDirect fills the block and calls it. sceSifDmaStat,
 *   SyncDCache and sceSifSetDma make the transfer, and the message names
 *   libpad and sceSifSetDma. The DMA list has room for 16 entries but one is
 *   used.
 * Scope: SCUS_976.15, BOOT 0x01EA3A50, one placement
 */

/* USA boot 0x01EA3A50, 276 bytes. */
typedef struct SifDmaData {
    void *source;
    void *destination;
    int size;
    int attributes;
} SifDmaData;

struct PadDirectRequest {
    int count;
    int kind;
    int length;
    unsigned char actuators[20];
};

typedef struct PadSlot {
    struct PadPacket *packets;
    struct PadDirectRequest *direct_request;
    struct PadDirectRequest *server_request;
    unsigned int transfer;
    int open;
    unsigned char unknown14[8];
} PadSlot;

extern PadSlot D_01FD3650[2][4];
extern int D_01EFAF3C;
extern int sceSifDmaStat(unsigned int id);
extern unsigned int sceSifSetDma(SifDmaData *data, int count);
extern void SyncDCache(void *start, void *end);
extern void scePrintf(const char *format, ...);

int func_01EA3A50(int port, int slot)
{
    SifDmaData data[16]; /* one is used; the retail frame has room for sixteen */
    struct PadDirectRequest *request = D_01FD3650[port][slot].direct_request;
    struct PadDirectRequest *target;
    unsigned int id;

    if (D_01FD3650[port][slot].transfer != 0 && sceSifDmaStat(D_01FD3650[port][slot].transfer) >= 0) {
        if (D_01EFAF3C != 0)
            scePrintf("libpad: sceSifSetDma faild\n");
        return 0;
    }
    request->count++;
    target = D_01FD3650[port][slot].server_request + (request->count & 1);
    SyncDCache(request, (unsigned char *)request + sizeof(*request) - 1);
    data[0].destination = target;
    data[0].source = request;
    data[0].size = sizeof(*request);
    data[0].attributes = 0;
    id = sceSifSetDma(data, 1);
    if (id == 0) {
        if (D_01EFAF3C != 0)
            scePrintf("libpad: sceSifSetDma faild\n");
        return 0;
    }
    D_01FD3650[port][slot].transfer = id;
    return 1;
}
