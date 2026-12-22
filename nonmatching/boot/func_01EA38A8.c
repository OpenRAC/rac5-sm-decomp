/* RAC5 role
 * Symbol: func_01EA38A8
 * Name: StartPadServerLink
 * Kind: descriptive
 * Subsystem: Input / Pad server
 * Confidence: medium
 * Behavior: Clears the slot records of both pad ports and sends setup command 16
 *   to the pad server with the suspend flag. On success, installs the handler
 *   of command 0x80000019 and returns the fourth word of the reply. Returns 0
 *   when the call fails.
 * Evidence: sceSifCallRpc uses one 128-byte buffer for request and reply.
 *   func_01EA3860 is registered with interrupts disabled. The meaning of the
 *   returned word still needs evidence.
 * Scope: SCUS_976.15, BOOT 0x01EA38A8, one retained attempt
 */

/* USA boot 0x01EA38A8, 244 bytes. Compiler sdk991111, GNU assembler, -O2 -G0,
 * isolated SN link: 3 of 61 words differ, first at +0x60 (21 December 2026).
 * The handler registration returns nothing, which settles the registers of
 * the interrupt test. The store of zero to word 4 still comes after the client
 * address. About 700 orders, views and helper forms leave it there. Reopen
 * with a reason for this store to precede the other request words.
 */
struct PadSlot {
    unsigned int unknown00[4];
    unsigned int linked;
    unsigned int field14;
    unsigned int field18;
};

struct SifPacket;

extern struct PadSlot D_01FD3650[2][4];
extern unsigned int pad_client[];
extern unsigned int pad_rpc_buffer[];
extern unsigned int pad_suspend_flag;
extern void (*D_01EFAF40)(unsigned int arg);

extern int sceSifCallRpc(void *client, unsigned int command, unsigned int mode,
                         void *send, int send_size, void *receive,
                         int receive_size, void *end_func, void *end_arg);
extern int DIntr(void);
extern int EIntr(void);
extern void sceSifAddCmdHandler(unsigned int id, void *handler, void *data);
extern void func_01EA3860(struct SifPacket *packet, void *arg);

int func_01EA38A8(void)
{
    int slot;
    int interrupts_were_enabled;

    for (slot = 0; slot < 4; ++slot) {
        D_01FD3650[0][slot].linked = 0;
        D_01FD3650[0][slot].field18 = 0;
        D_01FD3650[0][slot].field14 = 0;
        D_01FD3650[1][slot].linked = 0;
        D_01FD3650[1][slot].field18 = 0;
        D_01FD3650[1][slot].field14 = 0;
    }

    pad_rpc_buffer[4] = 0;
    pad_rpc_buffer[0] = 16;
    pad_rpc_buffer[5] = pad_suspend_flag;
    if (sceSifCallRpc(pad_client, 1, 0, pad_rpc_buffer, 128,
                      pad_rpc_buffer, 128, 0, 0) < 0)
        return 0;

    D_01EFAF40 = 0;
    interrupts_were_enabled = DIntr();
    sceSifAddCmdHandler(0x80000019u, (void *)func_01EA3860, 0);
    if (interrupts_were_enabled == 1)
        EIntr();
    return pad_rpc_buffer[3];
}
