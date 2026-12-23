/* RAC5 role
 * Symbol: func_01E7BA40
 * Name: AllocateSmallParticlePage
 * Kind: descriptive
 * Subsystem: Particles / Page pool
 * Confidence: high
 * Behavior: Takes a page of 0x100 bytes from the free list of the small pool
 *   and raises the use count of its block. When the list is empty it takes a
 *   new block, asks the large pool for a page of 0x200 bytes, splits it into
 *   two pages, links the second one into the free list and returns the first.
 * Evidence: func_01E7B8A8 is the same step for the large pool gParPool1, and
 *   func_01E7AC78 calls both. PAR_UnitDestroy__FPv returns pages to the same
 *   pool. A failed allocation of the large page is not checked.
 * Scope: SCUS_976.15, BOOT 0x01E7BA40, one placement
 */

/* USA boot 0x01E7BA40, 220 bytes. */
enum { PAGE_COUNT = 2, PAGE_BYTES = 0x100 };

typedef struct ParticlePage {
    struct ParticlePage *previous;
    struct ParticlePage *next;
    int records;
    int unknown_0C;
} ParticlePage;

typedef struct SmallBlock {
    ParticlePage *page;
    ParticlePage pages[PAGE_COUNT];
    struct SmallBlock *next;
    int used;
} SmallBlock;

typedef struct {
    SmallBlock *free_block;
    ParticlePage *last;
    ParticlePage *first;
    SmallBlock *blocks;
    int count;
} SmallPool;

extern int gParPool1[];
extern int *func_01E7B8A8(int *pool);

ParticlePage *func_01E7BA40(SmallPool *pool)
{
    ParticlePage *head = (ParticlePage *)&pool->last;
    ParticlePage *first = pool->first;
    ParticlePage *result;
    SmallBlock *block;

    if (first == head) {
        ParticlePage *previous = first;
        ParticlePage *current;
        ParticlePage *last;
        int records;

        block = pool->free_block;
        pool->free_block = block->next;
        block->page = (ParticlePage *)func_01E7B8A8(gParPool1);
        result = &block->pages[0];
        current = &block->pages[1];
        last = &block->pages[PAGE_COUNT - 1];
        records = block->page->records;
        result->records = records;
        records += PAGE_BYTES;
        while (current != last) {
            current->previous = previous;
            current->records = records;
            current->next = current + 1;
            previous = current;
            current++;
            records += PAGE_BYTES;
        }
        current->previous = previous;
        current->next = pool->first;
        current->records = records;
        pool->first->previous = current;
        pool->first = current;
        block->used = 1;
    } else {
        result = first;
        result->previous->next = result->next;
        result->next->previous = result->previous;
        block = pool->blocks + ((unsigned int)result - (unsigned int)pool->blocks) / sizeof(SmallBlock);
        block->used++;
    }
    return result;
}
