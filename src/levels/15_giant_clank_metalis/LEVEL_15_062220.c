/* RAC5 role
 * Symbol: func_062220
 * Name: AnimateObjectPools
 * Kind: descriptive
 * Subsystem: Objects / Update loop
 * Confidence: high
 * Behavior: Runs once per frame with the elapsed time. For every object pool
 *   of the level it calls the animation callback of the class, then, unless
 *   the class is flagged as not animated, walks the active objects and
 *   advances the animator of each one that has an animator and passes two flag
 *   tests. In a paused mode the pools outside a fixed set of kinds are
 *   advanced by zero and without the event callback. Returns nothing.
 * Evidence: The pool, class and object layouts are those of the accepted
 *   LEVEL_01:07D9E8, which updates the same pools. func_06D640 advances an
 *   animator and receives func_0623B8, which starts sounds for animation
 *   events, as its callback. LEVEL_01:01AD98 calls this body in the frame
 *   sequence with one thirtieth of a second. The exact meaning of the flags
 *   0x800 and 0x40020 is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x062220, LEVEL_21.REL + 0x062220; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x062220 */
typedef struct Pool Pool;
typedef struct Item Item;
typedef struct Anim Anim;

typedef struct Class {
    char pad_00[0x3C];
    unsigned int flags;
    char pad_40[0xC];
    void (*animate)(Pool *pool);
} Class;

struct Item {
    char pad_00[0x48];
    Anim *anim;
    char pad_4C[0x18];
    unsigned int flags;
    char pad_68[0x18];
};

struct Pool {
    char pad_00[0xC];
    Item *items;
    Class *cls;
    char pad_14[0x1C];
    int count;
    char pad_34[0xB];
    unsigned char kind;
    unsigned short active;
    unsigned short waiting;
};

typedef struct PoolTable {
    char pad_00[0x34];
    Pool *pools;
    int count;
} PoolTable;

extern PoolTable *D_0015B710;
extern unsigned char D_0014ADED;

extern void func_0623B8(Anim *anim, Item *item);
extern void func_06D640(Anim *anim, float time, void (*notify)(Anim *, Item *), Item *item);

static __inline__ unsigned int IsPaused(Pool *pool)
{
    if (D_0014ADED)
        return 0;
    return (1 << pool->kind) & 0x242;
}

static __inline__ void AnimatePool(Pool *pool, float time)
{
    Class *cls = pool->cls;
    Item *item;
    Item *end;
    int left;
    float step;
    void (*notify)(Anim *, Item *);

    if (cls->animate != 0)
        cls->animate(pool);
    if (cls->flags & 0x100)
        return;
    if (IsPaused(pool)) {
        step = 0.0f;
        notify = 0;
    } else {
        step = time;
        notify = func_0623B8;
    }
    item = pool->items;
    end = item + pool->count;
    left = pool->active;
    for (; item != end && left != 0; item++) {
        unsigned int flags = item->flags;

        if ((flags ^ 1) & 1)
            continue;
        left--;
        if (item->anim == 0)
            continue;
        if (flags & 0x800)
            continue;
        if ((flags & 0x40020) == 0x20)
            continue;
        func_06D640(item->anim, step, notify, item);
    }
}

void func_062220(float time)
{
    Pool *pool;
    Pool *end;

    if (D_0015B710 == 0)
        return;
    pool = D_0015B710->pools;
    end = pool + D_0015B710->count;
    for (; pool != end; pool++)
        AnimatePool(pool, time);
}
