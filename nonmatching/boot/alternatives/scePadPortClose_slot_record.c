/*
 * USA boot scePadPortClose [0x01EA3D50, 0x01EA3E08), typed array access.
 * sdk991111 -O2 -G0 with pinned GNU as and SN ld: 184 bytes,
 * 38 differing words, first at +0x01 in the entry word.
 * The source uses the pad-slot view from scePadRead and retains the
 * original success and failure side effects.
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
    PadSlot *pad = &D_01FD3650[port][slot];

    if (pad->open != 0) {
        pad_rpc_buffer[0] = 0xE;
        pad_rpc_buffer[1] = port;
        pad_rpc_buffer[2] = slot;
        pad_rpc_buffer[4] = 1;
        if (sceSifCallRpc(pad_client, 1, 0, pad_rpc_buffer, 0x80,
                          pad_rpc_buffer, 0x80, 0, 0) >= 0) {
            pad->open = 0;
            return (int)pad_rpc_buffer[3];
        }
    }

    return 0;
}
