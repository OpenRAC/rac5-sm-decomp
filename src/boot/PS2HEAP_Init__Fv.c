/* RAC5 role
 * Symbol: PS2HEAP_Init__Fv
 * Name: PS2HEAP_Init
 * Kind: recovered
 * Subsystem: Memory / Heap
 * Confidence: high
 * Behavior: Builds the empty heap. Node 0 heads the used list, node 1 heads the
 *   free list and links to node 2, which describes the whole heap; nodes 3 to
 *   255 form the pool of spare nodes. The size, free total, largest free block
 *   and low-water mark all start at the heap size.
 * Evidence: The boot symbol table names this address. The heap start and length
 *   come from _higPs2Heap and HIGPS2_HEAP_SIZE. The word unk0C is cleared; its
 *   use is not established here.
 * Scope: SCUS_976.15, BOOT 0x01E8F970, one placement
 */

/* USA boot 0x01E8F970, 184 bytes. The record layout is the one of the accepted
 * PS2HEAP sources.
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
    int unk0C;
    unsigned int initialSize;
    unsigned int totalFreeSize;
    unsigned int maxFreeSize;
    unsigned int minMaxFreeSize;
} tPs2Heap;

extern unsigned int _higPs2Heap;
extern unsigned int HIGPS2_HEAP_SIZE;
extern tPs2Heap gPs2Heap;
extern tPs2HeapNode gPs2HeapBlocks[256];
void PS2HEAP_Init__Fv(void) {
    int i;
    gPs2Heap.usedList = &gPs2HeapBlocks[0];
    gPs2HeapBlocks[1].next = &gPs2HeapBlocks[2];
    gPs2HeapBlocks[2].size = HIGPS2_HEAP_SIZE;
    gPs2HeapBlocks[2].addr = _higPs2Heap;
    gPs2Heap.freeList = &gPs2HeapBlocks[1];
    gPs2HeapBlocks[0].next = 0;
    gPs2HeapBlocks[0].size = 0;
    gPs2HeapBlocks[0].addr = 0;
    gPs2HeapBlocks[1].size = 0;
    gPs2HeapBlocks[1].addr = 0;
    gPs2HeapBlocks[2].next = 0;
    for (i = 3; i < 255; i++) {
        gPs2HeapBlocks[i].next = &gPs2HeapBlocks[i + 1];
    }
    gPs2HeapBlocks[255].next = 0;
    gPs2Heap.initialSize = HIGPS2_HEAP_SIZE;
    gPs2Heap.totalFreeSize = HIGPS2_HEAP_SIZE;
    gPs2Heap.maxFreeSize = HIGPS2_HEAP_SIZE;
    gPs2Heap.pool = &gPs2HeapBlocks[3];
    gPs2Heap.minMaxFreeSize = HIGPS2_HEAP_SIZE;
    gPs2Heap.unk0C = 0;
}
