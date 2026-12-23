/* RAC5 role
 * Symbol: func_01EA38A8
 * Name: StartPadServer
 * Kind: descriptive
 * Subsystem: Input / Pad library
 * Confidence: high
 * Behavior: Marks all eight pad slots as closed, then sends request 16 with
 *   the suspend flag to the pad server. When the call fails it returns 0.
 *   Otherwise it clears D_01EFAF40, installs func_01EA3860 as the handler of
 *   SIF command 0x80000019 with interrupts disabled and returns the result
 *   word of the request.
 * Evidence: Only scePadInit calls this function. The request goes through
 *   pad_act_client in the block pad_act_req that scePadPortOpen and
 *   scePadPortClose also use, and pad_suspend_flag is a boot symbol. The mode
 *   argument is not read, and what the handler does with D_01EFAF40 is not
 *   examined here.
 * Scope: SCUS_976.15, BOOT 0x01EA38A8, one placement
 */

/* USA boot 0x01EA38A8, 244 bytes. */
struct PadStartData {
    int type;
    int port;
    int slot;
    int result;
    void *buffer;
    int suspend;
};

typedef struct PadSlot {
    struct PadPacket *packets;
    struct PadDirectRequest *direct_request;
    struct PadDirectRequest *server_request;
    unsigned int transfer;
    int open;
    int unknown14;
    int unknown18;
} PadSlot;

struct SifPacket;

extern PadSlot D_01FD3650[2][4];
extern int pad_act_req;
extern int pad_act_client[];
extern int pad_suspend_flag;
extern void (*D_01EFAF40)(unsigned int);

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int DIntr(void);
extern int EIntr(void);
extern void sceSifAddCmdHandler(unsigned int command, void *handler, void *data);
extern void func_01EA3860(struct SifPacket *packet, void *data);

int func_01EA38A8(int mode)
{
    struct PadStartData *d;
    int enabled;
    int i;

    for (i = 0; i < 4; i++) {
        D_01FD3650[0][i].open = 0;
        D_01FD3650[0][i].unknown18 = 0;
        D_01FD3650[0][i].unknown14 = 0;
        D_01FD3650[1][i].open = 0;
        D_01FD3650[1][i].unknown18 = 0;
        D_01FD3650[1][i].unknown14 = 0;
    }
    d = (struct PadStartData *)&pad_act_req;
    d->type = 16;
    d->buffer = 0;
    d->suspend = pad_suspend_flag;
    if (sceSifCallRpc(pad_act_client, 1, 0, d, 0x80, d, 0x80, 0, 0) < 0)
        return 0;
    D_01EFAF40 = 0;
    enabled = DIntr();
    sceSifAddCmdHandler(0x80000019, func_01EA3860, 0);
    if (enabled == 1)
        EIntr();
    return d->result;
}
