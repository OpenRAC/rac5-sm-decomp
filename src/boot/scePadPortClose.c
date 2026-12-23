/* RAC5 role
 * Symbol: scePadPortClose
 * Name: scePadPortClose
 * Kind: recovered
 * Subsystem: Input / Pad library
 * Confidence: high
 * Behavior: Closes one controller port and slot. Returns 0 when the slot is
 *   not open or the remote call fails; otherwise clears the open flag of the
 *   slot and returns the result word of the reply.
 * Evidence: The boot symbol table names this address. It sends request type
 *   14 with the port and slot through sceSifCallRpc and uses the open flag of
 *   the slot table D_01FD3650, which scePadRead and scePadGetState also test.
 * Scope: SCUS_976.15, BOOT 0x01EA3D50, one placement
 */

/* USA boot 0x01EA3D50, 184 bytes. */
struct PadCloseData {
    int type;
    int port;
    int slot;
    int result;
    int flag;
};

typedef struct PadSlot {
    struct PadPacket *packets;
    struct PadDirectRequest *direct_request;
    unsigned char unknown08[8];
    int open;
    unsigned char unknown14[8];
} PadSlot;

extern PadSlot D_01FD3650[2][4];
extern int pad_act_req;
extern int pad_act_client[];

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int scePadPortClose(int port, int slot)
{
    struct PadCloseData *d;

    if (D_01FD3650[port][slot].open == 0) {
        return 0;
    }
    d = (struct PadCloseData *)&pad_act_req;
    d->type = 14;
    d->port = port;
    d->slot = slot;
    d->flag = 1;
    if (sceSifCallRpc(pad_act_client, 1, 0, d, 0x80, d, 0x80, 0, 0) < 0) {
        return 0;
    }
    D_01FD3650[port][slot].open = 0;
    return d->result;
}
