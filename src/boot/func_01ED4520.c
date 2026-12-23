/* RAC5 role
 * Symbol: func_01ED4520
 * Name: HandleCallRequest
 * Kind: descriptive
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Command handler for a remote call to a service of the main
 *   processor. Appends the server record to the waiting list of its queue,
 *   copies the call data from the packet into the record and wakes the thread
 *   of the queue when it is idle.
 * Evidence: sceSifInitRpc installs this body for command 0x8000000A.
 *   sceSifGetNextRequest takes the records from the same list, and
 *   iWakeupThread wakes the thread.
 * Scope: SCUS_976.15, BOOT 0x01ED4520, one placement
 */

/* USA boot 0x01ED4520, 140 bytes. Every remote-call packet has the same
 * head; the words from 0x20 on depend on the command.
 */
typedef struct SifServer {
    unsigned int service_id;
    void *function;
    void *buffer;                   /* 0x08 */
    int size;                       /* 0x0C */
    unsigned int pad10[3];
    void *client;                   /* 0x1C */
    unsigned int reply_address;     /* 0x20 */
    int procedure;                  /* 0x24 */
    void *receive;                  /* 0x28 */
    int receive_size;               /* 0x2C */
    int send_command;               /* 0x30 */
    unsigned int packet_flags;      /* 0x34 */
    struct SifServer *link;         /* 0x38 */
    struct SifServer *next_request; /* 0x3C */
    struct SifQueue *queue;         /* 0x40 */
} SifServer;

typedef struct SifQueue {
    int worker_thread_id;
    int request_active;             /* 0x04 */
    SifServer *head;                /* 0x08 */
    SifServer *pending_head;        /* 0x0C */
    void *pending_tail;             /* 0x10 */
} SifQueue;

typedef struct {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    void *client;                   /* 0x1C */
    union {                         /* 0x20: by command */
        struct {
            int procedure;
            int size;
            void *receive;
            int receive_size;
            int send_command;
            struct SifServer *server;
        } call;
        unsigned int words[8];
    } body;
} SifPacket;

extern int iWakeupThread(int thread);

void func_01ED4520(SifPacket *packet, void *rpc)
{
    SifServer *server = packet->body.call.server;
    SifQueue *queue = server->queue;

    if (queue->pending_head == 0)
        queue->pending_head = server;
    else
        ((SifServer *)queue->pending_tail)->next_request = server;
    queue->pending_tail = server;
    server->reply_address = packet->self_address;
    server->client = packet->client;
    server->procedure = packet->body.call.procedure;
    server->size = packet->body.call.size;
    server->receive = packet->body.call.receive;
    server->receive_size = packet->body.call.receive_size;
    server->send_command = packet->body.call.send_command;
    server->packet_flags = packet->flags;
    if (queue->worker_thread_id >= 0 && queue->request_active == 0)
        iWakeupThread(queue->worker_thread_id);
}
