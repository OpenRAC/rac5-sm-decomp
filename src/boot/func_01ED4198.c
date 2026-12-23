/* RAC5 role
 * Symbol: func_01ED4198
 * Name: HandleDataRequest
 * Kind: descriptive
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Command handler for a request of the other processor to read
 *   main memory. Takes a reply packet, copies the client, the addresses and
 *   the size into it and sends it together with the data. When this fails, an
 *   alarm repeats it after 0x800 ticks.
 * Evidence: sceSifInitRpc installs this body for command 0x8000000C.
 *   func_01ED4048 or func_01ED4018 chooses the reply packet, and func_01ED4158
 *   is the alarm function.
 * Scope: SCUS_976.15, BOOT 0x01ED4198, one placement
 */

/* USA boot 0x01ED4198, 208 bytes. Every remote-call packet has the same
 * head; the words from 0x20 on depend on the command.
 */
typedef struct {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    void *client;                   /* 0x1C */
    union {                         /* 0x20: by command */
        struct {
            void *source;
            void *destination;
            int size;
        } data;
        struct {
            unsigned int command;
            void *source;
            void *destination;
            int size;
        } end;
        unsigned int words[8];
    } body;
} SifPacket;

struct SifRpcData;

extern SifPacket *func_01ED4018(struct SifRpcData *rpc);
extern SifPacket *func_01ED4048(struct SifRpcData *rpc, int packet);
extern int isceSifSendCmd(int command, void *packet, int packet_size,
                          void *source, void *destination, int size);
extern unsigned long func_01ED4158(int alarm, unsigned long time, unsigned long now, SifPacket *reply);
extern int iSetTimerAlarm();

void func_01ED4198(SifPacket *request, struct SifRpcData *rpc)
{
    SifPacket *reply;

    if (request->flags & 4)
        reply = func_01ED4048(rpc, request->flags >> 16);
    else
        reply = func_01ED4018(rpc);
    reply->self_address = request->self_address;
    reply->client = request->client;
    reply->body.end.command = 0x8000000C;
    reply->body.end.source = request->body.data.source;
    reply->body.end.destination = request->body.data.destination;
    reply->body.end.size = request->body.data.size;
    if (isceSifSendCmd(0x80000008, reply, 0x40, request->body.data.source,
                       request->body.data.destination, request->body.data.size) == 0)
        iSetTimerAlarm(0x800, func_01ED4158, reply);
}
