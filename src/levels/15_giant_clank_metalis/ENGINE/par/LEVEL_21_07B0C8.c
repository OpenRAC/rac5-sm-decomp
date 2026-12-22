/* RAC5 role
 * Symbol: func_07B0C8
 * Name: ReserveParticleRecords
 * Kind: descriptive
 * Subsystem: Particles / Page pool
 * Confidence: high
 * Behavior: Looks at the first page of a particle group and, when the group
 *   has no page or that page is full, takes a page of the group's kind from
 *   the pools and links it in front with both counters cleared. It reserves
 *   the requested number of records, limited to the space left in the page,
 *   stores the granted number through the first argument and returns the
 *   address of the first reserved record. When no page is available it stores
 *   0 and returns a null pointer.
 * Evidence: The page kinds use the free list at D_001B02D0 and the pool
 *   functions func_07C0A0 and func_07C238, and the record size comes from the
 *   format argument. The meaning of the first counter, which is added to the
 *   live count, is inferred from its use; a kind above 2 is reported as
 *   unavailable.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x07B0C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x07B0C8 */
typedef struct ParticlePage {
    struct ParticlePage *next;
    struct ParticlePage *prev;
    char *records;
    unsigned short retired;
    unsigned short live;
} ParticlePage;

typedef struct ParticleGroup {
    ParticlePage *first;
    ParticlePage *last;
    int unknown_08;
    unsigned short unknown_0C;
    unsigned short unknown_0E;
    unsigned short unknown_10;
    unsigned char page_kind;
    unsigned char last_record;
} ParticleGroup;

typedef struct ParticleFormat {
    char pad_00[8];
    unsigned short record_bytes;
} ParticleFormat;

typedef struct PagePool {
    int *block;
    ParticlePage *next;
    ParticlePage *prev;
    int base;
    int unknown_10;
} PagePool;

typedef struct PageSystem {
    ParticlePage *free;
    int unknown_04[2];
    PagePool large;
    PagePool small;
} PageSystem;

extern PageSystem D_001B02D0;
extern int *func_07C0A0(int *pool);
extern int *func_07C238(int *pool);

static __inline__ unsigned char HasLargePage(PagePool *pool)
{
    unsigned char found = 0;

    if (pool->prev != (ParticlePage *)&pool->next || D_001B02D0.free != 0)
        found = 1;
    return found;
}

static __inline__ unsigned char HasSmallPage(PagePool *pool)
{
    unsigned char found = 0;

    if (pool->prev != (ParticlePage *)&pool->next || HasLargePage(&D_001B02D0.large))
        found = 1;
    return found;
}

static __inline__ unsigned char HasPage(int kind)
{
    switch (kind) {
    case 0:
        return D_001B02D0.free != 0;
    case 1:
        return HasLargePage(&D_001B02D0.large);
    case 2:
        return HasSmallPage(&D_001B02D0.small);
    }
    return 0;
}

static __inline__ void InsertBefore(ParticlePage *at, ParticlePage *page)
{
    page->next = at;
    page->prev = at->prev;
    at->prev->next = page;
    at->prev = page;
}

static __inline__ ParticlePage *TakeFreePage(void)
{
    ParticlePage *page = D_001B02D0.free;

    D_001B02D0.free = page->prev;
    return page;
}

static __inline__ ParticlePage *AddPage(ParticlePage *at, int kind)
{
    ParticlePage *page;

    switch (kind) {
    case 0:
        page = TakeFreePage();
        break;
    case 1:
        page = (ParticlePage *)func_07C0A0((int *)&D_001B02D0.large);
        break;
    case 2:
        page = (ParticlePage *)func_07C238((int *)&D_001B02D0.small);
        break;
    }
    InsertBefore(at, page);
    return page;
}

char *func_07B0C8(int *count, ParticleGroup *group, ParticleFormat *format, int wanted)
{
    int kind = group->page_kind;
    int capacity = group->last_record + 1;
    int record_bytes = format->record_bytes;
    ParticlePage *page = group->first;
    char *records;
    int used;
    int room;

    if (page == (ParticlePage *)group || page->retired + page->live == capacity) {
        if (!HasPage(kind)) {
            *count = 0;
            return 0;
        }
        page = AddPage(group->first, kind);
        page->retired = 0;
        page->live = 0;
    }
    used = page->retired + page->live;
    room = capacity - used;
    if (wanted >= room) {
        wanted = room;
        page->live = capacity - page->retired;
    } else {
        page->live += wanted;
    }
    records = page->records + record_bytes * used;
    *count = wanted;
    return records;
}
