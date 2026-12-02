/*
 * USA boot scePadPortClose [0x01EA3D50, 0x01EA3E08), early-return form.
 * sdk991111 -O2 -G0 with pinned GNU as and SN ld: 180 of 184 bytes,
 * 40 differing words, first at +0x14.
 * The separate strides preserve the entry multiplications and the two
 * saved values. The compiler folds the open-word offset into the accesses.
 */
struct PadPacket;
struct PadDirectRequest;

typedef struct PadSlot {
    struct PadPacket *packets;
    struct PadDirectRequest *direct_request;
    unsigned char unknown08[8];
    int open;
    unsigned char unknown14[8];
} PadSlot;

typedef void (*SifRpcCompletion)(void *);

extern PadSlot D_01FD3650[2][4];
extern unsigned int pad_client[];
extern unsigned int pad_rpc_buffer[];

extern int sceSifCallRpc(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         SifRpcCompletion completion, void *argument);

int scePadPortClose(int port, int slot)
{
    unsigned int slot_offset = slot * sizeof(PadSlot) + port * sizeof(D_01FD3650[0]);
    PadSlot *pad = (PadSlot *)((unsigned char *)&D_01FD3650 + slot_offset);

    if (pad->open == 0)
        return 0;

    pad_rpc_buffer[0] = 0xE;
    pad_rpc_buffer[1] = port;
    pad_rpc_buffer[2] = slot;
    pad_rpc_buffer[4] = 1;
    if (sceSifCallRpc(pad_client, 1, 0, pad_rpc_buffer, 0x80,
                      pad_rpc_buffer, 0x80, 0, 0) < 0)
        return 0;

    pad->open = 0;
    return (int)pad_rpc_buffer[3];
}
