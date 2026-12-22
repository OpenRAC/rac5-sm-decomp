/* RAC5 role
 * Symbol: func_177278
 * Name: GetOrSpawnOwnedObject
 * Kind: descriptive
 * Subsystem: Object pool / Lookup
 * Confidence: high
 * Behavior: Finds the pool with key 0x7D98850E in the level pool list and
 *   returns 0 when it is missing. It returns the first active object of that
 *   pool whose data points back to the given owner, setting its active bit
 *   again. When the owner has none it spawns a new object from the same pool,
 *   stores the owner in its data and returns it, or 0 when the spawn failed.
 * Evidence: D_001B5A20 holds the pool list, and func_06F898 creates an
 *   object from a pool with flags 0xFF. The class behind key 0x7D98850E is not
 *   identified here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x177278; one complete USA placement
 */

/* LEVEL_19.REL:0x177278 */
typedef struct {
    char pad_00[0x40];
    unsigned short count_40;
} Counter;

typedef struct {
    int *owner_00;
} Info;

typedef struct {
    char pad_00[0x40];
    Counter *counter_40;
    char pad_44[0x14];
    Info *info_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[0x18];
} Item;

typedef struct {
    char pad_00[0x0C];
    Item *items;
    char pad_10[0x14];
    unsigned int key;
    char pad_28[8];
    unsigned int count;
    char pad_34[0x10];
} Pool;

typedef struct {
    char pad_00[0x34];
    Pool *items;
    unsigned int count;
} PoolList;

extern PoolList *D_001B5A20;

extern Item *func_06F898(Pool *pool, unsigned int variant, char *tag, int flags);

static __inline__ Pool *FindPool(unsigned int key)
{
    PoolList *list;
    unsigned int i;

    list = D_001B5A20;
    for (i = 0; i < list->count; i++) {
        if (list->items[i].key == key) {
            return &list->items[i];
        }
    }
    return 0;
}

static __inline__ Item *SpawnKeyed(unsigned int key, unsigned int variant, char *tag, int flags)
{
    Pool *found;

    found = FindPool(key);
    if (found == 0) {
        return 0;
    }
    return func_06F898(found, variant, tag, flags);
}

Item *func_177278(int *owner)
{
    Pool *pool;
    Item *it;
    Item *end;

    pool = FindPool(0x7D98850E);
    if (pool == 0)
        return 0;
    end = pool->items + pool->count;
    for (it = pool->items; it != end; it++) {
        if ((it->flags_64 & 7) != 1)
            continue;
        if (it->info_58->owner_00 != owner)
            continue;
        if ((it->flags_64 & 1) != (it->flags_64 & 7)) {
            if (it->counter_40 != 0)
                it->counter_40->count_40++;
        }
        it->flags_64 = (it->flags_64 & ~1) | 1;
        return it;
    }
    it = SpawnKeyed(0x7D98850E, 0, 0, 0xFF);
    if (it != 0)
        it->info_58->owner_00 = owner;
    return it;
}
