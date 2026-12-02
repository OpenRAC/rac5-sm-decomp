/* RAC5 boot — sceSifBindRpc, retail 0x01ED43D0..0x01ED451C (332 bytes)
 * then an unlabeled helper at 0x01ED4520.  Authored 2026-10-17, wave 11 lot
 * c1: lombyte sdk/rpc/sce_sif_bind_rpc.c re-pointed at RAC5 data and calls.
 * RAC5: request pool 0x01FE58C0, semaphore name 0x01F277A0, allocator
 * func_1ED3F50, release func_1ED3FF8. */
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

extern int D_01FE58C0[];
extern char SIF_BIND_SEMA_NAME[];
extern int CreateSema(int *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int func_1ED3F50(int *);
extern void func_1ED3FF8(SifRequest *);
extern int sceSifSendCmd(int, SifRequest *, int, int, int, int);

int sceSifBindRpc(SifClient *client, int fno, int mode) {
    int sema_param[6];
    SifRequest *request;
    int sema;
    int sent;

    client->unk10 = 0;
    client->unk24 = 0;
    request = (SifRequest *)func_1ED3F50(D_01FE58C0);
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
