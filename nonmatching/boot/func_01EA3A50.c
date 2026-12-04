/* Submit the active pad request into the other slot of its DMA buffer. */
/* USA boot. The sdk991111 route links 248 of 276 bytes and first differs
 * at +0x00 in entry scheduling and frame size. Reopen with evidence for the
 * original frame allocation and repeated pad slot address calculation.
 */
typedef struct PadRequest {
    unsigned int sequence;
    unsigned char fields[28];
} PadRequest;

typedef struct PadSlot {
    unsigned int unknown_00;
    PadRequest *request;
    PadRequest *remote;
    int dma_id;
    unsigned char fields[12];
} PadSlot;

typedef struct PadTransfer {
    void *source;
    void *destination;
    int size;
    int attributes;
} PadTransfer;

extern PadSlot D_01FD3650[][4];
extern int D_01EFAF3C;
extern const char D_01F21828[];
extern int sceSifDmaStat(int id);
extern void SyncDCache(void *start, void *end);
extern int sceSifSetDma(void *transfer, int count);
extern int scePrintf(const char *format, ...);

int func_01EA3A50(int port, int slot)
{
    PadRequest *request = D_01FD3650[port][slot].request;
    int dma_id = D_01FD3650[port][slot].dma_id;
    PadTransfer transfer;

    if (dma_id == 0 || sceSifDmaStat(dma_id) < 0) {
        unsigned int sequence = ++request->sequence;
        PadRequest *destination = D_01FD3650[port][slot].remote + (sequence & 1);
        SyncDCache(request, (unsigned char *)request + sizeof(*request) - 1);
        transfer.destination = destination;
        transfer.source = request;
        transfer.size = sizeof(*request);
        transfer.attributes = 0;
        dma_id = sceSifSetDma(&transfer, 1);
        if (dma_id != 0) {
            D_01FD3650[port][slot].dma_id = dma_id;
            return 1;
        }
    }
    if (D_01EFAF3C != 0)
        scePrintf(D_01F21828);
    return 0;
}
