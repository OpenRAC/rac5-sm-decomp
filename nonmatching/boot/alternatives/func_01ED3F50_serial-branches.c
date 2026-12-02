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
            unsigned int serial = 1;
            request->flags = ((unsigned int)index << 16) | 5;
            if (++pool->next_serial == 1)
                ++pool->next_serial;
            else
                serial = pool->next_serial;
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
 * Keeps the initial serial distinct from the value read on the noninitial
 * path. The extent matches, and the serial branch layout and later
 * registers differ.
 * Isolated SN link with sdk991111 -S -O2 -G0, pinned assembler produces a
 * 168-byte body against 168 retail bytes. First differing word +0x28, 18
 * differing words including excess or missing text.
 */
