/* USA boot. With the pinned GNU route, linked 120 of 120 bytes.
   First difference +0x24, 8 differing words.
   Match the order of the links that publish the descriptor pool and chunk. */
/* Refill the heap's free descriptor list and link the chunk for disposal. */
typedef struct HeapNode {
    struct HeapNode *next;
    unsigned int size;
    unsigned int address;
    unsigned int reserved;
} HeapNode;

typedef struct HeapChunk {
    struct HeapChunk *next;
    unsigned int reserved[3];
    HeapNode nodes[64];
} HeapChunk;

typedef struct {
    HeapNode *free_list;
    HeapNode *used_list;
    HeapNode *pool;
    HeapChunk *chunks;
} HeapState;

extern HeapState gPs2Heap;
extern void *malloc(unsigned int size);

int func_1E8FD40(void) {
    HeapChunk *chunk = malloc(0x400);
    HeapNode *first = chunk->nodes;
    HeapNode *old_pool;
    HeapNode *node;
    HeapNode *next;
    HeapChunk *old_chunk;
    int i;

    if (chunk == 0) {
        return 1;
    }
    node = first;
    next = node + 1;
    for (i = 61; i >= 0; --i) {
        node->next = next;
        ++node;
        ++next;
    }
    old_pool = gPs2Heap.pool;
    old_chunk = gPs2Heap.chunks;
    gPs2Heap.chunks = chunk;
    chunk->nodes[63].next = old_pool;
    gPs2Heap.pool = first;
    chunk->next = old_chunk;
    return 0;
}
