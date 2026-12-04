/* The pad readers copy the same packet format the server writes. */
typedef struct PadPacket {
    unsigned char data[0x58];
    int frame;
    unsigned char unknown5c[4];
    int length;
    unsigned char unknown64[0x0c];
    unsigned char state;
    unsigned char mode;
    unsigned char actuator_ready;
    unsigned char unknown73[0x0d];
} PadPacket;

struct PadDirectRequest;

typedef struct PadSlot {
    PadPacket *packets;
    struct PadDirectRequest *direct_request;
    unsigned char unknown08[8];
    int open;
    unsigned char unknown14[8];
} PadSlot;

extern PadSlot D_01FD3650[2][4];
extern int DIntr(void);
extern int EIntr(void);
extern void SyncDCache(void *, void *);

PadPacket *func_01EA3E08(int port, int slot, PadPacket *snapshot)
{
    int enabled = DIntr();
    PadPacket *packets = D_01FD3650[port][slot].packets;
    int next;

    SyncDCache(packets, (unsigned char *)&packets[1] + sizeof(*packets) - 1);
    next = packets[0].frame < packets[1].frame;
    if (snapshot != 0)
        *snapshot = packets[next];
    if (enabled == 1)
        EIntr();
    return packets + next;
}
