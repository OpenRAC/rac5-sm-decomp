/* Publish the new pad mode for an open slot and synchronize its packet. */
typedef struct {
    unsigned char before_mode[0x71];
    unsigned char mode;
    unsigned char other[0x0E];
} PadPacket;

typedef struct {
    unsigned char before_open[0x10];
    int open;
    unsigned char other[8];
} PadSlot;

extern PadSlot D_01FD3650[2][4];
extern PadPacket *func_01EA3E08(int port, int slot, PadPacket *snapshot);
extern int DIntr(void);
extern int EIntr(void);
extern void SyncDCache(void *begin, void *end);

int func_1EA4058(int port, int slot, int mode) {
    int enabled;
    PadPacket *packet;
    if (!D_01FD3650[port][slot].open) {
        return 0;
    }
    enabled = DIntr();
    packet = func_01EA3E08(port, slot, 0);
    packet->mode = mode;
    SyncDCache(packet, (unsigned char *)packet + sizeof(*packet) - 1);
    if (enabled == 1) {
        EIntr();
    }
    return 1;
}
