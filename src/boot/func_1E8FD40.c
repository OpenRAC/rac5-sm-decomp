/* RAC5 role
 * Symbol: func_1E8FD40
 * Name: AddHeapNodeChunk
 * Kind: descriptive
 * Subsystem: Memory / Heap
 * Confidence: high
 * Behavior: Allocates another chunk of heap nodes, chains them in front of the
 *   pool of spare nodes and links the chunk for a later release. Returns 0, or
 *   1 when no memory is left.
 * Evidence: PS2HEAP_Malloc__FUi calls this body when the pool is empty. As in
 *   the original, the last link is written 0x400 bytes into a chunk of 0x400
 *   bytes, one node past its end, and node 62 is left without a link.
 * Scope: SCUS_976.15, BOOT 0x01E8FD40, one placement
 */

/* USA boot 0x01E8FD40, 120 bytes. The chain is written from the second node
 * on, each step filling the link of the node before it.
 */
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

int func_1E8FD40(void)
{
    HeapChunk *chunk = malloc(0x400);
    int i;

    if (chunk == 0)
        return 1;
    for (i = 1; i < 63; i++)
        chunk->nodes[i - 1].next = &chunk->nodes[i];
    chunk->nodes[63].next = gPs2Heap.pool;
    gPs2Heap.pool = chunk->nodes;
    chunk->next = gPs2Heap.chunks;
    gPs2Heap.chunks = chunk;
    return 0;
}
