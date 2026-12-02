/*
 * USA LEVEL_01.REL:0x1B2880, pinned -O2 -G0.
 * 248/296 linked bytes, 70 differing words,
 * first difference at +0x4.
 * Reopen when evidence can confirm the allocator failure path and the
 * cursor feeding the initializer.
 */

typedef struct Object Object;
typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} ObjectPool;

typedef struct {
    char pad00[0x34];
    ObjectPool *pools;
    unsigned int count;
} ObjectManager;

extern ObjectManager *D_00206D90;
extern const char D_00217DC0[];
extern Object *func_07C558(ObjectPool *pool, int kind, const void *context, unsigned int mask);
extern void func_1B29A8(Object *object, const float *direction,
                        const void *config, int flags, float a, float b, float c, float d);

Object *func_1B2880(const float *direction, const void *config, int flags,
                    float a, float b, float c, float d)
{
    ObjectManager *manager = D_00206D90;
    ObjectPool *pool = manager->pools;
    unsigned int i;

    for (i = 0; i < manager->count; i++, pool++) {
        if (pool->key == 0x4AC0D376U) {
            Object *object = func_07C558(pool, 0, D_00217DC0, 0xFF);

            if (object != 0) {
                func_1B29A8(object, direction, config, flags, a, b, c, d);
                return object;
            }
            return 0;
        }
    }
    return 0;
}
