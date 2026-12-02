/* SCUS_976.15 boot 0x01E7B8A8. Allocates one page from the large particle pool. The empty path
 * consumes a backing page and chains the other seven slots at 512-byte
 * offsets. The occupied path unlinks one page and increments its block
 * count. The 236-byte level-relative form is retained in
 * nonmatching/levels/LEVEL_01_098108.c.
 * Isolated SN link under pinned, as=pinned, -O2 -G0: 236 linked bytes,
 * 52 differing words, first at +0x0.
 * Confirm the inherited unguarded division route, then recover the separate list-head and return-pointer lifetimes.
 */
struct ParticleLink {
    struct ParticleLink *prev;
    struct ParticleLink *next;
};

struct ParticlePage {
    struct ParticleLink link;
    unsigned int offset;
    unsigned int unknown;
};

struct LargeParticleRecord {
    struct ParticlePage *backing;
    struct ParticlePage pages[8];
    struct LargeParticleRecord *next;
    unsigned int users;
};

struct LargeParticlePool {
    struct LargeParticleRecord *reserve;
    struct ParticleLink free;
    struct LargeParticleRecord *records;
};

extern struct ParticlePage *gPar;

struct ParticlePage *func_01E7B8A8(struct LargeParticlePool *pool)
{
    struct ParticleLink *entry = pool->free.next;
    struct LargeParticleRecord *record;

    if (entry == &pool->free) {
        struct ParticlePage *page, *last, *backing;
        struct ParticleLink *previous = entry;
        unsigned int offset;

        record = pool->reserve;
        pool->reserve = record->next;
        backing = gPar;
        gPar = (struct ParticlePage *)backing->link.next;
        record->backing = backing;
        offset = backing->offset;
        record->pages[0].offset = offset;
        offset += 512;

        last = &record->pages[7];
        for (page = &record->pages[1]; page != last; ++page) {
            page->link.prev = previous;
            page->offset = offset;
            previous = &page->link;
            page->link.next = &(page + 1)->link;
            offset += 512;
        }
        page->link.prev = previous;
        page->offset = offset;
        page->link.next = pool->free.next;
        pool->free.next->prev = &page->link;
        pool->free.next = &record->pages[1].link;
        record->users = 1;
        entry = &record->pages[0].link;
    } else {
        unsigned int bytes;

        entry->prev->next = entry->next;
        entry->next->prev = entry->prev;
        bytes = (unsigned int)((char *)entry - (char *)pool->records);
        record = &pool->records[bytes / sizeof(*record)];
        ++record->users;
    }
    return (struct ParticlePage *)entry;
}
