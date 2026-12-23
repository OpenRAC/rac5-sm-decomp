/* RAC5 role
 * Symbol: sceSifCallRpc
 * Name: sceSifCallRpc
 * Kind: recovered
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Calls a function of a service on the I/O processor. It writes
 *   the caches of the two data areas back unless mode bit 1 is set, sends the
 *   request with command 0x8000000A and waits for the answer on a semaphore.
 *   With mode bit 0 set it returns at once, and the end function runs later
 *   with the global pointer of the caller. Returns 0, -1 without a free
 *   packet, -2 when the send fails or -3 without a semaphore.
 * Evidence: The boot symbol table names this address. func_01ED3F50 gives
 *   the request packet, func_01ED3FF8 frees it, and the function at 0x01ED4088
 *   runs the end function.
 * Scope: SCUS_976.15, BOOT 0x01ED45B0, one placement
 */

/* USA boot 0x01ED45B0, 512 bytes. The client record keeps the global pointer
 * of the caller for the end function.
 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    int attributes;
    const char *name;
} SemaParam;

typedef struct SifRequest SifRequest;
struct SifRpcData;

typedef struct {
    SifRequest *request;
    int request_id;
    int sema;
    int mode;
    int command;
    unsigned int server_buffer;
    unsigned int gp;
    void (*end)(void *);
    void *end_argument;
    unsigned int server;
} SifClient;

struct SifRequest {
    unsigned int header[5];
    SifRequest *self;
    int request_id;
    SifClient *client;
    int command;
    int send_size;
    unsigned int receive;
    int receive_size;
    int notify;
    unsigned int server;
    int reserved[2];
};

extern struct SifRpcData D_01FE58C0;
extern const char D_01F277B0[];

extern SifRequest *func_01ED3F50(struct SifRpcData *rpc);
extern void func_01ED3FF8(SifRequest *request);
extern void sceSifWriteBackDCache(void *address, int size);
extern int sceSifSendCmd(int command, void *packet, int packet_size, void *source, void *target, int size);
extern int CreateSema(SemaParam *param);
extern int DeleteSema(int sid);
extern int WaitSema(int sid);

int sceSifCallRpc(SifClient *client, int command, int mode, void *send, int send_size,
                  void *receive, int receive_size, void (*end)(void *), void *end_argument)
{
    SemaParam param;
    SifRequest *request;

    request = func_01ED3F50(&D_01FE58C0);
    if (request == 0)
        return -1;

    client->end_argument = end_argument;
    client->request_id = request->request_id;
    client->request = request;
    client->end = end;
    client->gp = (unsigned int)CpuGetGp();
    request->command = command;
    request->send_size = send_size;
    request->receive = (unsigned int)receive;
    request->receive_size = receive_size;
    request->self = request;
    request->client = client;
    request->server = client->server;

    if (!(mode & 2)) {
        if (send == receive) {
            sceSifWriteBackDCache(send, send_size < receive_size ? receive_size : send_size);
        } else {
            if (send_size > 0)
                sceSifWriteBackDCache(send, send_size);
            if (receive_size > 0)
                sceSifWriteBackDCache(receive, receive_size);
        }
    }

    if (mode & 1) {
        if (end == 0)
            request->notify = 0;
        else
            request->notify = 1;
        client->sema = -1;
        if (sceSifSendCmd(0x8000000A, request, sizeof(*request), send, (void *)client->server_buffer, send_size) != 0)
            return 0;
        func_01ED3FF8(request);
        return -2;
    }

    param.init_count = 0;
    param.max_count = 1;
    param.name = D_01F277B0;
    client->sema = CreateSema(&param);
    if (client->sema < 0) {
        func_01ED3FF8(request);
        return -3;
    }
    request->notify = 1;
    if (sceSifSendCmd(0x8000000A, request, sizeof(*request), send, (void *)client->server_buffer, send_size) == 0) {
        DeleteSema(client->sema);
        func_01ED3FF8(request);
        return -2;
    }
    WaitSema(client->sema);
    DeleteSema(client->sema);
    return 0;
}
