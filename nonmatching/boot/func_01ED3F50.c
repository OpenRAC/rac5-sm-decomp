typedef struct RpcRequest {
    unsigned char packet_header[16];
    unsigned int flags;
    struct RpcRequest *self;
    unsigned int serial;
    unsigned char payload[36];
} RpcRequest;

typedef struct {
    unsigned int next_serial;
    RpcRequest *requests;
    int count;
} RpcRequestPool;

extern int DIntr(void);
extern int EIntr(void);

RpcRequest *func_01ED3F50(RpcRequestPool *pool)
{
    int index;
    RpcRequest *request;

    DIntr();
    request = pool->requests;
    for (index = 0; index < pool->count; ++index, ++request) {
        if ((request->flags & 1) == 0) {
            unsigned int serial;
            request->flags = ((unsigned int)index << 16) | 5;
            serial = ++pool->next_serial;
            if (serial == 1)
                serial = pool->next_serial++;
            request->self = request;
            request->serial = serial;
            EIntr();
            return request;
        }
    }
    EIntr();
    return 0;
}

/*
 * USA boot func_01ED3F50, 0x01ED3F50..0x01ED3FF8.
 * Allocates a free 64-byte RPC packet while interrupts are disabled. The
 * packet serial is 1 when the increment reaches 1, and the pool counter
 * advances a second time. Both exits re-enable interrupts.
 * Isolated SN link with sdk991111 -S -O2 -G0, pinned assembler produces a
 * 164-byte body against 168 retail bytes. First differing word +0x20, 21
 * differing words including excess or missing text.
 * This form omits one retail materialization of serial 1. The first branch
 * target difference follows from that missing word. Retry on evidence for
 * the original counter and serial lifetimes. The existing caller's integer
 * declaration also needs coordinated ABI review.
 */
