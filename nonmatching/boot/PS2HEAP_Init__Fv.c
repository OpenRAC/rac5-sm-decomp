/* USA SCUS_976.15 boot: PS2HEAP_Init__Fv, 0x01E8F970.
 * Observed body: 184 bytes (the whole next-label interval; no alignment word).
 * Measured 29 November 2026: all 184 body bytes are exact after independent
 * SN linking at the retail address under the rebuilt default GNU route (pinned),
 * with -O2 -G0 and the default GNU assembler.
 * Re-measured 13 December 2026: sweep.compare(force_link=True) on the pinned
 * gnu-ee-trial -O2 -G0 route returns linked_exact (compiled 184, 0 different
 * words). The boot campaign has no C owner for this span yet (assembly
 * baseline). Promotion needs a Replacement owner, accepted-set entry, boundary
 * review and the complete private boot gate.
 * The default tools are rebuilt, not hash-qualified. This is an unaccepted
 * witness: complete-program integration, boundaries, types and qualification
 * require separate review. No promotion or matching credit is claimed here.
 * Reconstructed from the retail boot. Initializes the heap: node 0 is the empty
 * used-list head, node 1 the free-list head linked to node 2, which describes
 * the whole heap (_higPs2Heap, HIGPS2_HEAP_SIZE); nodes 3..255 are chained into
 * the node pool, and the size, free total, largest free block and low-water
 * mark are all set to the heap size.
 * Source order mattered: the second statement is the node 1 link (before the
 * node 2 size store), and the closing statements run sentinel store, then the
 * three size copies, then the pool pointer, the low-water mark and the zero
 * word. The compiler schedules the final stores itself; this order gives it
 * the retail register assignment for the address halves and the loaded size.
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
