/* USA boot [0x01ED4888, 0x01ED4958). Independent reconstruction.
 * Appends a server record to its RPC queue while interrupts are disabled.
 * The boot caller passes zero for both auxiliary words. Their roles are unresolved.
 */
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
    unsigned char unknown_00[8];
    SifServer *head;
};

extern int DIntr(void);
extern int EIntr(void);

void sceSifRegisterRpc(SifServer *server, unsigned int service_id,
                       SifRpcFunction function, void *buffer,
                       unsigned int auxiliary_word_10,
                       unsigned int auxiliary_word_14, SifQueue *queue)
{
    SifServer *head;

    DIntr();
    server->next_request = 0;
    server->link = 0;
    server->service_id = service_id;
    head = queue->head;
    server->function = function;
    server->buffer = buffer;
    server->auxiliary_word_10 = auxiliary_word_10;
    server->auxiliary_word_14 = auxiliary_word_14;
    server->queue = queue;

    if (head == 0) {
        queue->head = server;
    } else {
        SifServer *entry = head;

        while (entry->link != 0)
            entry = entry->link;
        entry->link = server;
    }

    EIntr();
}
