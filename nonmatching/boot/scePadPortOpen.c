/* USA boot scePadPortOpen (484 body bytes).
 * Isolated sdk991111 link gives 464 bytes and 109 differing words.
 * The first differing word starts at byte 4.
 * Recover the pad-slot address lifetimes and the two-record buffer initialization loop.
 */
struct PadSample {
    unsigned char data[0x20];
    unsigned char fields20[0x38];
    int field58;
    int field5c;
    int field60;
    unsigned char fields64[3];
    unsigned char field67;
    unsigned char fields68[8];
    unsigned char status;
    unsigned char frame_type;
    unsigned char fields72[0x0e];
};

struct PadSlot {
    struct PadSample *samples;
    int *state;
    void *server_area;
    int field0c;
    int open;
    int fields14[2];
};

struct PadOpenRequest {
    int command;
    int port;
    int slot;
    int result;
    struct PadSample *samples;
    void *server_area;
};

extern int D_01EFAF3C;
extern struct PadSlot D_01FD3650[2][4];
extern int D_01FD3740[2][4][8];
extern int pad_act_req;
extern int pad_act_client[];
extern const char D_01F21848[];
extern const char D_01F21878[];
extern void scePrintf(const char *, ...);
extern void *memset(void *, int, unsigned int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int,
                         void (*)(void *), void *);

int scePadPortOpen(int port, int slot, void *buffer)
{
    struct PadSlot *pad;
    struct PadSample *sample = buffer;
    struct PadOpenRequest *request = (struct PadOpenRequest *)&pad_act_req;
    int *state;
    int i;
    void *server_area;

    if ((unsigned int)buffer & 63) {
        if (D_01EFAF3C)
            scePrintf(D_01F21848, (unsigned int)buffer);
        return 0;
    }
    if (D_01FD3650[port][slot].open == 1) {
        if (D_01EFAF3C)
            scePrintf(D_01F21878, port, slot);
        return 0;
    }

    for (i = 1; i >= 0; --i, ++sample) {
        sample->field58 = 0;
        sample->status = 5;
        sample->frame_type = 2;
        sample->field67 = 0;
        memset(sample->data, 0xff, sizeof(sample->data));
        sample->field60 = 0;
    }

    request->command = 1;
    request->port = port;
    request->slot = slot;
    request->samples = buffer;
    if (sceSifCallRpc(pad_act_client, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0)
        return 0;

    pad = &D_01FD3650[port][slot];
    state = D_01FD3740[port][slot];
    server_area = request->server_area;
    pad->open = 1;
    *state = 0;
    pad->field0c = 0;
    pad->server_area = server_area;
    pad->samples = buffer;
    pad->state = state;
    return request->result;
}
