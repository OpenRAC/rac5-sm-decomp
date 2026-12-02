/*
 * USA boot SCUS_976.15, func_01E8FD40. Reconstructed from the retail
 * program.
 * Measured on 2 December 2026 with pinned, -O2 -G0, pinned GNU as and SN ld.
 * Linked 120/120 bytes. 14 differing words, first at +0x14.
 * This version expresses the observed descending count with separate node
 * and successor cursors.
 * Use it to compare live ranges and the splice order once the final node's
 * ownership is known.
 * This attempt remains outside accepted boot C.
 */
typedef struct tPs2HeapNode {
    struct tPs2HeapNode *next;
    unsigned int size;
    unsigned int addr;
    unsigned int pad;
} tPs2HeapNode;

typedef struct {
    tPs2HeapNode *freeList;
    tPs2HeapNode *usedList;
    tPs2HeapNode *pool;
    tPs2HeapNode *poolBlocks;
    unsigned int initialSize;
    unsigned int totalFreeSize;
    unsigned int maxFreeSize;
    unsigned int minMaxFreeSize;
} tPs2Heap;

extern tPs2Heap gPs2Heap;
extern void *malloc(unsigned int size);

int func_01E8FD40(void)
{
    tPs2HeapNode *block = malloc(1024);
    tPs2HeapNode *node;
    tPs2HeapNode *next;
    tPs2HeapNode *oldPool;
    tPs2HeapNode *oldBlocks;
    int remaining;

    if (block == 0)
        return 1;

    node = block + 1;
    next = block + 2;
    for (remaining = 61; remaining >= 0; --remaining)
        (node++)->next = next++;

    oldPool = gPs2Heap.pool;
    oldBlocks = gPs2Heap.poolBlocks;
    gPs2Heap.poolBlocks = block;
    /* The retail splice writes a link one node past the requested allocation. */
    block[64].next = oldPool;
    gPs2Heap.pool = block + 1;
    block->next = oldBlocks;
    return 0;
}
