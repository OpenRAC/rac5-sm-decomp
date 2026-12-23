/* RAC5 role
 * Symbol: func_01EC4EC0
 * Name: CardRequestThread
 * Kind: descriptive
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Thread that serves requests of the I/O processor for the memory
 *   card library: sets up a request queue for itself, registers the server
 *   0x80000400 with func_01EC52F8 and enters the request loop. It does not
 *   return.
 * Evidence: The function at 0x01EC4F28 creates the thread with this entry.
 *   The body calls sceSifSetRpcQueue, sceSifRegisterRpc and sceSifRpcLoop with
 *   MC_RPC_QUEUE.
 * Scope: SCUS_976.15, BOOT 0x01EC4EC0, one placement
 */

/* USA boot 0x01EC4EC0, 104 bytes. */
typedef struct SifServer SifServer;
typedef struct SifQueue SifQueue;
typedef void *(*SifRpcFunction)(int procedure, void *buffer, int size);

struct SifServer {
    unsigned int service_id;
    SifRpcFunction function;
    void *buffer;
    unsigned char unknown_0c[4];
    unsigned int auxiliary_word_10;
    unsigned int auxiliary_word_14;
    unsigned char unknown_18[0x20];
    SifServer *link;
    SifServer *next_request;
    SifQueue *queue;
};

struct SifQueue {
    int worker_thread_id;
    int request_active;
    SifServer *head;
    SifServer *pending_head;
    SifServer *pending_tail;
    SifQueue *link;
};

extern SifQueue MC_RPC_QUEUE;
extern SifServer MC_RPC_CLIENT;
extern unsigned char D_01FDF580[];
extern int GetThreadId(void);
extern void sceSifSetRpcQueue(SifQueue *queue, int rpc);
extern void sceSifRegisterRpc(SifServer *server, unsigned int service_id,
                              SifRpcFunction function, void *buffer,
                              unsigned int auxiliary_word_10,
                              unsigned int auxiliary_word_14, SifQueue *queue);
extern void sceSifRpcLoop(SifQueue *queue);
extern void *func_01EC52F8(int procedure, void *buffer, int size);

void func_01EC4EC0(void *argument)
{
    sceSifSetRpcQueue(&MC_RPC_QUEUE, GetThreadId());
    sceSifRegisterRpc(&MC_RPC_CLIENT, 0x80000400, func_01EC52F8, D_01FDF580, 0, 0,
                      &MC_RPC_QUEUE);
    sceSifRpcLoop(&MC_RPC_QUEUE);
}
