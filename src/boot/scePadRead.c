/* boot:0x01EA3F60 -- copies the latest pad data of an open port and slot into the caller's buffer and returns its length. Ported from OpenRAC/rac4-decomp src/core/0013BA20.c (func_0013BA20). */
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
extern void *memcpy(void *, const void *, int);
extern PadPacket *func_01EA3E08(int, int, PadPacket *);

int scePadRead(int port, int slot, void *dst) {
    PadPacket out;
    if (D_01FD3650[port][slot].open == 0) {
        return 0;
    }
    func_01EA3E08(port, slot, &out);
    memcpy(dst, &out, out.length);
    return out.length;
}
