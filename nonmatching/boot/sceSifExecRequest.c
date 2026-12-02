/* USA boot sceSifExecRequest (452 body bytes).
 * Isolated sdk991111 link gives 444 bytes and 62 differing words.
 * The first differing word starts at byte 16.
 * Recover the result-packet live ranges and the placement of the DMA retry countdown.
 */
struct SifExecRequest {
    unsigned int field00;
    void *(*handler)(int, void *, int);
    void *input;
    int input_size;
    unsigned int fields10[3];
    void *client;
    void *completion_dst;
    int command;
    void *output;
    int output_size;
    int send_command;
    unsigned int flags;
};

struct SifCompletionPacket {
    unsigned int fields00[4];
    int request_mode;
    unsigned int field14;
    int server_mode;
    void *client;
    unsigned int command;
    unsigned int fields24[7];
};

struct SifDmaTransfer {
    void *source;
    void *dest;
    int size;
    int attributes;
};

extern unsigned char D_01FE58C0[];
extern struct SifCompletionPacket *func_01ED4018(void *);
extern struct SifCompletionPacket *func_01ED4048(void *, int);
extern void sceSifWriteBackDCache(void *, int);
extern int DIntr(void);
extern int EIntr(void);
extern int sceSifSendCmd(int, int, int, int, int, int);
extern int sceSifSetDma(void *, int);

void sceSifExecRequest(struct SifExecRequest *request)
{
    struct SifDmaTransfer transfers[2];
    struct SifCompletionPacket *packet;
    int size = 0;
    void *output = request->handler(request->command, request->input, request->input_size);
    int count;
    int delay;

    if (output)
        size = request->output_size;
    if (request->input_size > 0)
        sceSifWriteBackDCache(request->input, request->input_size);
    if (size > 0)
        sceSifWriteBackDCache(output, size);

    DIntr();
    if (request->flags & 4)
        packet = func_01ED4048(D_01FE58C0, request->flags >> 16);
    else
        packet = func_01ED4018(D_01FE58C0);
    EIntr();

    packet->command = 0x8000000a;
    packet->client = request->client;
    if (request->send_command) {
        while (!sceSifSendCmd(0x80000008, (int)packet, 64, (int)output,
                             (int)request->output, size))
            ;
        return;
    }

    count = 0;
    packet->server_mode = 0;
    packet->request_mode = 0;
    if (size > 0) {
        transfers[0].source = output;
        transfers[0].dest = request->output;
        transfers[0].size = size;
        transfers[0].attributes = 0;
        count = 1;
    }
    transfers[count].source = packet;
    transfers[count].dest = request->completion_dst;
    transfers[count].size = sizeof(*packet);
    transfers[count].attributes = 0;
    ++count;

    while (!sceSifSetDma(transfers, count)) {
        /* Retail waits for a countdown before resubmitting the descriptors. */
        for (delay = 0xffff; delay >= 0; --delay)
            ;
    }
}
