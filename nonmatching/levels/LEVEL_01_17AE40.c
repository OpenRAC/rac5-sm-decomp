/*
 * USA LEVEL_01.REL:0x17AE40, pinned -O2 -G0.
 * 372/396 linked bytes, 92 differing words,
 * first difference at +0x4.
 * Reopen when evidence can review the manager lookup and pool cursor
 * against the six-key table.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x28];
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

extern const unsigned int D_00221F58[6];
extern ObjectManager *D_00206D90;
extern int func_17ACD0(Object *object);
extern void func_17AD08(Object *object, Object *other);

static __inline__ ObjectPool *find_pool(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_00206D90->count; i++) {
        ObjectPool *pool = &D_00206D90->pools[i];

        if (pool->key == key)
            return pool;
    }
    return 0;
}

void func_17AE40(Object *object)
{
    int remaining = func_17ACD0(object);
    unsigned int i;

    if (remaining == 0)
        return;
    for (i = 0; i < 6; i++) {
        ObjectPool *pool = find_pool(D_00221F58[i]);
        Object *other;
        Object *end;

        if (pool == 0)
            continue;
        end = pool->objects + pool->count;
        for (other = pool->objects; other != end; other++) {
            float x, y, z;

            if (!(other->flags & 1))
                continue;
            x = other->position.x - object->position.x;
            y = other->position.y - object->position.y;
            z = other->position.z - object->position.z;
            if ((x * x + y * y) + z * z < 4.0f) {
                func_17AD08(object, other);
                if (--remaining == 0)
                    return;
            }
        }
    }
}
