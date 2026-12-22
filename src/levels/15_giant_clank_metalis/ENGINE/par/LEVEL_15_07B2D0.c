/* RAC5 role
 * Symbol: func_07B2D0
 * Name: PeekParticleRecords
 * Kind: descriptive
 * Subsystem: Particles / Page pool
 * Confidence: high
 * Behavior: Tells where the next records of a particle group would be
 *   placed, without reserving them. When the first page of the group still has
 *   space it returns the address after the used records and stores the number
 *   of free records through the first argument. Otherwise it checks whether a
 *   page of the group kind is available; if so it returns the records of the
 *   first free page and its full capacity, if not it stores 0 and returns a
 *   null pointer.
 * Evidence: The page counters, page kinds and pools are the ones used by
 *   LEVEL_03:0x096ED0, which reserves records in the same way. D_001B02D0
 *   holds the free page and the two pools. In the available case the function
 *   always looks at the free page of D_001B02D0, also for the two pool kinds.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07B2D0, LEVEL_21.REL + 0x07B2D0; 9
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x07B2D0 */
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

char *func_07B2D0(int *count, ParticleGroup *group, ParticleFormat *format)
{
    int record_bytes = format->record_bytes;
    int kind = group->page_kind;
    int capacity = group->last_record + 1;
    ParticlePage *page = group->first;
    unsigned int retired = page->retired;
    unsigned int live = page->live;
    char *records;

    if (page == (ParticlePage *)group || retired + live == capacity) {
        if (!HasPage(kind)) {
            *count = 0;
            return 0;
        }
        page = D_001B02D0.free;
        retired = 0;
        live = 0;
    }
    records = page->records + record_bytes * (retired + live);
    *count = capacity - (retired + live);
    return records;
}
