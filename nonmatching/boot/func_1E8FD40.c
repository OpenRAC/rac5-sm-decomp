/* USA boot 0x01E8FD40, 120 bytes.
 * Measured 12 December 2026, pinned compiler, GNU assembler: 120 bytes, 28
 * of 30 words; first difference +0x24. No matching credit.
 * The four list links now match. Remaining issue: retail sets the next-node
 * cursor before the node cursor at the loop entry, GCC the reverse.
 * More than 700 loop and initialisation forms leave it unchanged.
 */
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
    for (i = 0; i < 62; i++) {
        node->next = &first[i + 1];
        node++;
    }
    chunk->nodes[63].next = gPs2Heap.pool;
    gPs2Heap.pool = first;
    chunk->next = gPs2Heap.chunks;
    gPs2Heap.chunks = chunk;
    return 0;
}
