/*
 * USA LEVEL_01.REL:0x1B4E90, pinned -O2 -G0.
 * 404/412 linked bytes, 92 differing words,
 * first difference at +0x14.
 * Reopen when evidence can confirm pointer consumers and map the
 * conditional short update to a concrete layout.
 */

typedef struct Player Player;

typedef struct {
    Player *player;
} PlayerLink;

typedef struct {
    char pad00[0x40];
    unsigned short active_count;
} ObjectInfo;

typedef struct {
    char pad00[0x40];
    ObjectInfo *info;
    char pad44[0x14];
    PlayerLink *link;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
} Object;

typedef struct {
    char pad00[0xC];
    Object *objects;
    char pad10[0x14];
    unsigned int key;
    char pad28[8];
    unsigned int count;
    char pad34[0x10];
} ObjectPool;

typedef struct {
    char pad00[0x34];
    ObjectPool *pools;
    unsigned int count;
} ObjectManager;

extern ObjectManager *D_00206D90;
extern unsigned char D_00208E2C;
extern Object *func_07C558(ObjectPool *pool, int kind, void *context, unsigned int mask);

static __inline__ ObjectPool *find_pool(void)
{
    ObjectManager *manager = D_00206D90;
    unsigned int i;

    for (i = 0; i < manager->count; i++) {
        if (manager->pools[i].key == 0x7D98850EU)
            return &manager->pools[i];
    }
    return 0;
}

Object *func_1B4E90(Player *player)
{
    ObjectPool *pool = find_pool();
    Object *object;
    Object *end;

    if (pool == 0)
        return 0;

    end = pool->objects + pool->count;
    for (object = pool->objects; object != end; object++) {
        unsigned int flags = object->flags;

        if (((flags & 7) == 1 || D_00208E2C != 0) && object->link->player == player) {
            if (!(flags & 1) && object->info != 0)
                object->info->active_count++;
            object->flags = (object->flags & ~1U) | 1U;
            return object;
        }
    }

    pool = find_pool();
    if (pool != 0) {
        object = func_07C558(pool, 0, 0, 0xFF);
        if (object != 0)
            object->link->player = player;
        return object;
    }
    return 0;
}
