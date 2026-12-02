typedef struct PAR_Node {
    struct PAR_Node *prev;
    struct PAR_Node *next;
} PAR_Node;

typedef struct {
    PAR_Node link;
    void *data;
    unsigned char unknown[4];
} ParticleSlot;

typedef struct ParticlePage {
    PAR_Node *page_link;
    ParticleSlot slots[8];
    struct ParticlePage *next;
    unsigned int used;
} ParticlePage;

typedef struct {
    ParticlePage *empty_pages;
    PAR_Node free;
    ParticlePage *storage;
} ParticlePool;

extern PAR_Node *gPar;

void func_01E7B998(void *pool_address, PAR_Node *particle)
{
    ParticlePool *pool = pool_address;
    ParticlePage *page;
    unsigned int offset;

    particle->prev = &pool->free;
    particle->next = pool->free.next;
    pool->free.next->prev = particle;
    pool->free.next = particle;

    offset = (unsigned int)particle - (unsigned int)pool->storage;
    page = pool->storage + offset / sizeof(*page);
    if (--page->used == 0) {
        ParticleSlot *slot;
        PAR_Node *page_link;
        for (slot = page->slots; slot != page->slots + 8; ++slot) {
            slot->link.prev->next = slot->link.next;
            slot->link.next->prev = slot->link.prev;
        }
        page_link = page->page_link;
        page_link->next = gPar;
        gPar = page_link;
        page->next = pool->empty_pages;
        pool->empty_pages = page;
    }
}

/*
 * USA boot func_01E7B998, 0x01E7B998..0x01E7BA3C.
 * Reinserts a particle in its pool and returns an empty 140-byte page. The
 * boot linker also identifies this entry as PAR_FreePool1.
 * Isolated SN link with pinned -quiet -O2 -G0, pinned assembler produces a
 * 172-byte body against 164 retail bytes. First differing word +0x0, 41
 * differing words including excess or missing text.
 * The first word differs in register allocation, and the compiler emits a
 * two-word division guard absent from retail. Retry the measured no-zero-
 * division flag with approval for a per-source review, then check the
 * sentinel pointer lifetime.
 */
