/* RAC5 role
 * Symbol: func_01ED4088
 * Name: HandleRequestEnd
 * Kind: descriptive
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Handles the reply to a remote request. After a call it runs the
 *   end function of the client with the global pointer of the caller; after a
 *   bind request it enters the server and its buffer in the client record. In
 *   every case it signals the semaphore of the client if there is one, frees
 *   the request packet and clears it in the client record.
 * Evidence: The start of the library, sceSifInitRpc, installs it for command
 *   0x80000008. Commands 0x80000009 and 0x8000000A are the ones that
 *   sceSifBindRpc and sceSifCallRpc send, and func_01ED3FF8 frees the packet.
 * Scope: SCUS_976.15, BOOT 0x01ED4088, one placement
 */

/* USA boot 0x01ED4088, 204 bytes. The end function of a call runs with the
 * global pointer that sceSifCallRpc stored in the client record.
 */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

typedef struct SifRequest SifRequest;

typedef struct {
    SifRequest *request;
    int request_id;
    int semaphore;                      /* 0x08 */
    int mode;
    int command;
    unsigned int buffer;                /* 0x14 */
    void *gp;                           /* 0x18 */
    void (*end)(void *argument);        /* 0x1C */
    void *end_argument;                 /* 0x20 */
    unsigned int server;                /* 0x24 */
} SifClient;

struct SifRequest {
    unsigned int header[4];
    unsigned int flags;
    unsigned int self_address;
    int request_id;
    SifClient *client;                  /* 0x1C */
    unsigned int command;               /* 0x20 */
    unsigned int server;                /* 0x24 */
    unsigned int buffer;                /* 0x28 */
};

extern int iSignalSema(int semaphore);
extern void func_01ED3FF8(SifRequest *request);

void func_01ED4088(SifRequest *request)
{
    SifClient *client;
    void *saved;

    switch (request->command) {
    case 0x8000000B:
    case 0x8000000C:
        break;
    case 0x8000000A:
        client = request->client;
        if (client->end != 0) {
            saved = CpuSwapGp(client->gp);
            client->end(client->end_argument);
            CpuSwapGp(saved);
        }
        break;
    case 0x80000009:
        request->client->server = request->server;
        request->client->buffer = request->buffer;
        break;
    }

    client = request->client;
    if (client->semaphore >= 0)
        iSignalSema(client->semaphore);
    func_01ED3FF8(client->request);
    client->request = 0;
}
