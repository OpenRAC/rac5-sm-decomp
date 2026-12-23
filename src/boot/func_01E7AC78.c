/* RAC5 role
 * Symbol: func_01E7AC78
 * Name: ReserveParticleUnits
 * Kind: descriptive
 * Subsystem: Particles / Page pool
 * Confidence: high
 * Behavior: Looks at the first page of a particle group and, when the group
 *   has no page or that page is full, takes a page of the kind of the group
 *   from the pools and links it in front with both counters cleared. It
 *   reserves the wanted number of units, limited to the space left in the
 *   page, stores the granted number through the first argument and returns the
 *   address of the first one. When no page is available it stores 0 and
 *   returns a null pointer.
 * Evidence: PAR_Emit__FPiii and PAR_Emit__FPiP9PAR_Groupi call it.
 *   func_01E7B8A8 and func_01E7BA40 give pages of the large and the small
 *   pool, and the unit size comes from the system description. The meaning of
 *   the first counter of a page is inferred from its use.
 * Scope: SCUS_976.15, BOOT 0x01E7AC78, one placement
 */

/* USA boot 0x01E7AC78, 516 bytes. */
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

extern PageSystem D_01F695A8;
extern int *func_01E7B8A8(int *pool);
extern int *func_01E7BA40(int *pool);

static __inline__ unsigned char HasLargePage(PagePool *pool)
{
    unsigned char found = 0;

    if (pool->prev != (ParticlePage *)&pool->next || D_01F695A8.free != 0)
        found = 1;
    return found;
}

static __inline__ unsigned char HasSmallPage(PagePool *pool)
{
    unsigned char found = 0;

    if (pool->prev != (ParticlePage *)&pool->next || HasLargePage(&D_01F695A8.large))
        found = 1;
    return found;
}

static __inline__ unsigned char HasPage(int kind)
{
    switch (kind) {
    case 0:
        return D_01F695A8.free != 0;
    case 1:
        return HasLargePage(&D_01F695A8.large);
    case 2:
        return HasSmallPage(&D_01F695A8.small);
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
    ParticlePage *page = D_01F695A8.free;

    D_01F695A8.free = page->prev;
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
        page = (ParticlePage *)func_01E7B8A8((int *)&D_01F695A8.large);
        break;
    case 2:
        page = (ParticlePage *)func_01E7BA40((int *)&D_01F695A8.small);
        break;
    }
    InsertBefore(at, page);
    return page;
}

char *func_01E7AC78(int *count, ParticleGroup *group, ParticleFormat *format, int wanted)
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
