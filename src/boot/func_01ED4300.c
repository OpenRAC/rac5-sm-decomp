/* RAC5 role
 * Symbol: func_01ED4300
 * Name: HandleBindRequest
 * Kind: descriptive
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Command handler for a request to bind to a service of the main
 *   processor. Looks up the service and replies with the address of its server
 *   record and buffer, or with zeros when it does not exist. When the reply
 *   cannot be sent, an alarm repeats it after 0x800 ticks.
 * Evidence: sceSifInitRpc installs this body for command 0x80000009.
 *   func_01ED4270 searches the registered servers and func_01ED42C0 is the
 *   alarm function.
 * Scope: SCUS_976.15, BOOT 0x01ED4300, one placement
 */

/* USA boot 0x01ED4300, 204 bytes. Every remote-call packet has the same
 * head; the words from 0x20 on depend on the command.
 */
struct SifServer {
    unsigned int service_id;
    void *function;
    void *buffer;                   /* 0x08 */
};

typedef struct {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    void *client;                   /* 0x1C */
    union {                         /* 0x20: by command */
        struct {
            int service;
        } bind;
        struct {
            unsigned int command;
            struct SifServer *server;
            void *buffer;
        } bound;
        unsigned int words[8];
    } body;
} SifPacket;

struct SifRpcData;

extern SifPacket *func_01ED4018(struct SifRpcData *rpc);
extern struct SifServer *func_01ED4270(unsigned int service_id, struct SifRpcData *rpc);
extern int isceSifSendCmd(int command, void *packet, int packet_size,
                          void *source, void *destination, int size);
extern unsigned long func_01ED42C0(int alarm, unsigned long time, unsigned long now, void *reply);
extern int iSetTimerAlarm();

void func_01ED4300(SifPacket *request, struct SifRpcData *rpc)
{
    SifPacket *reply = func_01ED4018(rpc);
    struct SifServer *server;

    reply->self_address = request->self_address;
    reply->client = request->client;
    reply->body.bound.command = 0x80000009;
    server = func_01ED4270(request->body.bind.service, rpc);
    if (server == 0) {
        reply->body.bound.server = 0;
        reply->body.bound.buffer = 0;
    } else {
        reply->body.bound.server = server;
        reply->body.bound.buffer = server->buffer;
    }
    if (isceSifSendCmd(0x80000008, reply, 0x40, 0, 0, 0) == 0)
        iSetTimerAlarm(0x800, func_01ED42C0, reply);
}
