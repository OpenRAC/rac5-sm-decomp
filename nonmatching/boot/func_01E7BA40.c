/* SCUS_976.15 boot 0x01E7BA40. Allocates a small particle page. The empty path allocates one
 * backing page from the large pool and returns its first 256-byte slot.
 * The second slot goes on the free list. The level-relative reconstruction
 * is in nonmatching/levels/LEVEL_01_0982A0.c.
 * Isolated SN link under pinned, as=pinned, -O2 -G0: 224 linked bytes,
 * 40 differing words, first at +0x20.
 * Transfer the measured level-relative division option after verifying the boot pool binding and list-head lifetime.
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

struct SmallParticleRecord {
    struct ParticlePage *backing;
    struct ParticlePage pages[2];
    struct SmallParticleRecord *next;
    unsigned int users;
};

struct LargeParticlePool;

struct SmallParticlePool {
    struct SmallParticleRecord *reserve;
    struct ParticleLink free;
    struct SmallParticleRecord *records;
};

extern struct LargeParticlePool gParPool1;
extern struct ParticlePage *func_01E7B8A8(struct LargeParticlePool *pool);

struct ParticleLink *func_01E7BA40(struct SmallParticlePool *pool)
{
    struct ParticleLink *page = pool->free.next;
    struct SmallParticleRecord *record;

    if (page == &pool->free) {
        record = pool->reserve;
        pool->reserve = record->next;
        record->backing = func_01E7B8A8(&gParPool1);
        record->pages[0].offset = record->backing->offset;
        record->pages[1].link.prev = page;
        record->pages[1].offset = record->pages[0].offset + 256;
        record->pages[1].link.next = pool->free.next;
        pool->free.next->prev = &record->pages[1].link;
        pool->free.next = &record->pages[1].link;
        record->users = 1;
        page = &record->pages[0].link;
    } else {
        unsigned int bytes;

        page->prev->next = page->next;
        page->next->prev = page->prev;
        bytes = (unsigned int)((char *)page - (char *)pool->records);
        record = &pool->records[bytes / sizeof(*record)];
        ++record->users;
    }
    return page;
}
