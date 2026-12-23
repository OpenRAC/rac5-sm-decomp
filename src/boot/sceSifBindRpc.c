/* RAC5 role
 * Symbol: sceSifBindRpc
 * Name: sceSifBindRpc
 * Kind: recovered
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Connects a client record to a service of the I/O processor.
 *   Takes a request packet, fills in the client, the service and the request
 *   number and sends command 0x80000009. Waits for the answer unless mode bit
 *   0 is set. Returns 0, -1 without a free packet, -2 when the send fails or
 *   -3 without a semaphore.
 * Evidence: The boot symbol table names this address. func_01ED3F50 gives
 *   the packet and func_1ED3FF8 frees it. The reply handler enters the server
 *   address in the client record and signals the semaphore.
 * Scope: SCUS_976.15, BOOT 0x01ED43D0, one placement
 */

/* USA boot 0x01ED43D0, 332 bytes. Adapted from the lombyte source
 * sdk/rpc/sce_sif_bind_rpc.c.
 */
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    unsigned char pad_C[0x4];
    int unk10;
    unsigned char pad_14[0x10];
    int unk24;
} SifClient;

struct SifRequest {
    unsigned int header[4];
    unsigned int flags;
    unsigned int self_address;
    int request_id;
    unsigned int client_address;
    int service;
    unsigned char payload_24[0x1c];
};
typedef struct SifRequest SifRequest;

struct SifRpcData;

extern struct SifRpcData D_01FE58C0;
extern char SIF_BIND_SEMA_NAME[];
extern int CreateSema(int *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern SifRequest *func_01ED3F50(struct SifRpcData *rpc);
extern void func_1ED3FF8(SifRequest *);
extern int sceSifSendCmd(int, SifRequest *, int, int, int, int);

int sceSifBindRpc(SifClient *client, int fno, int mode) {
    int sema_param[6];
    SifRequest *request;
    int sema;
    int sent;

    client->unk10 = 0;
    client->unk24 = 0;
    request = func_01ED3F50(&D_01FE58C0);
    if (request == 0) {
        return -1;
    }
    client->unk4 = request->request_id;
    client->unk0 = (int)request;
    request->service = fno;
    request->self_address = (unsigned int)request;
    request->client_address = (unsigned int)client;
    if (!(mode & 1)) {
        sema_param[1] = 1;
        sema_param[2] = 0;
        sema_param[5] = (int)SIF_BIND_SEMA_NAME;
        sema = CreateSema(sema_param);
        client->unk8 = sema;
        if (sema < 0) {
            func_1ED3FF8(request);
            return -3;
        }
        sent = sceSifSendCmd(0x80000009, request, 0x40, 0, 0, 0);
        if (sent == 0) {
            func_1ED3FF8(request);
            DeleteSema(client->unk8);
            return -2;
        }
        WaitSema(client->unk8);
        DeleteSema(client->unk8);
        return 0;
    } else {
        client->unk8 = -1;
        sent = sceSifSendCmd(0x80000009, request, 0x40, 0, 0, 0);
        if (sent != 0) {
            return 0;
        }
        func_1ED3FF8(request);
        return -2;
    }
}
