/* SCUS_976.15 boot 0x01EA38A8. Typed view of the established pad setup request and response
 * words. This has the same scheduling difference as the word-array form.
 * Isolated SN link under sdk991111, as=pinned, -O2 -G0: 244 linked bytes,
 * 5 differing words, first at +0x60.
 * Review the shared packet declaration before choosing either form.
 */
struct PadSlot {
    unsigned int unknown00[4];
    unsigned int linked;
    unsigned int field14;
    unsigned int field18;
};

struct SifPacket;

struct PadSetupRpc {
    unsigned int operation;
    unsigned int reserved04[2];
    unsigned int result;
    unsigned int reserved10;
    unsigned int suspend_flag;
    unsigned int reserved18[26];
};

extern struct PadSlot D_01FD3650[2][4];
extern unsigned int pad_client[];
extern struct PadSetupRpc pad_rpc_buffer;
extern unsigned int pad_suspend_flag;
extern void (*D_01EFAF40)(unsigned int arg);

extern int sceSifCallRpc(void *client, unsigned int command, unsigned int mode,
                         void *send, int send_size, void *receive,
                         int receive_size, void *end_func, void *end_arg);
extern int DIntr(void);
extern int EIntr(void);
extern unsigned int sceSifAddCmdHandler(unsigned int id, void *handler, void *data);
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

    pad_rpc_buffer.reserved10 = 0;
    pad_rpc_buffer.operation = 16;
    pad_rpc_buffer.suspend_flag = pad_suspend_flag;
    if (sceSifCallRpc(pad_client, 1, 0, &pad_rpc_buffer, sizeof(pad_rpc_buffer),
                      &pad_rpc_buffer, sizeof(pad_rpc_buffer), 0, 0) < 0)
        return 0;

    D_01EFAF40 = 0;
    interrupts_were_enabled = DIntr();
    sceSifAddCmdHandler(0x80000019u, (void *)func_01EA3860, 0);
    if (interrupts_were_enabled == 1)
        EIntr();
    return pad_rpc_buffer.result;
}
