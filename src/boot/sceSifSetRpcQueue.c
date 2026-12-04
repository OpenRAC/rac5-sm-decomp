/* Initialize the queue and add it to the end of the RPC list. */
typedef struct sceSifRpcQueue {
    unsigned int pad0[5];               /* 0x00 .. 0x13 */
    struct sceSifRpcQueue *link;        /* 0x14 */
} sceSifRpcQueue;

typedef struct sceSifRpcQueueRoot {
    unsigned int pad[10];               /* 0x00 .. 0x27 */
    sceSifRpcQueue *head;               /* 0x28 */
} sceSifRpcQueueRoot;

extern sceSifRpcQueueRoot D_01FE58C0;   /* 0x01FE58C0 */
extern int DIntr(void);
extern int EIntr(void);

void sceSifSetRpcQueue(sceSifRpcQueue *queue, int rpc) {
    sceSifRpcQueue *p;
    DIntr();
    queue->pad0[0] = rpc;
    queue->pad0[1] = 0;
    queue->pad0[2] = 0;
    queue->pad0[3] = 0;
    queue->pad0[4] = 0;
    queue->link = 0;
    if (D_01FE58C0.head == 0) {
        D_01FE58C0.head = queue;
    } else {
        p = D_01FE58C0.head;
        while (p->link != 0)
            p = p->link;
        p->link = queue;
    }
    EIntr();
}
