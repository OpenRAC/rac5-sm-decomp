/*
 * USA LEVEL_01:0x07C558. Reconstructed from the retail object-pool code.
 * Selects a variant and an available object, then runs its initializer.
 *
 * Pinned GNU EE at -O2 -G0 links 252 bytes for the 248-byte body.
 * The first differing word is at offset 0x18. Revisit the variant search's
 * result lifetime and the branch that returns the initialized object.
 */

typedef struct PoolVariant {
    char pad_00[8];
    void *slot_binding;
    char pad_0c[0x14];
    unsigned int key;
    char pad_24[0x10];
} PoolVariant;

typedef struct PooledObject {
    char pad_00[0x40];
    void *object_class;
    unsigned char variant;
    char pad_45[0x1f];
    unsigned int flags;
    char pad_68[0x18];
} PooledObject;

typedef struct ObjectPool {
    char pad_00[4];
    PoolVariant *variants;
    char pad_08[4];
    PooledObject *objects;
    char pad_10[0x20];
    unsigned int object_count;
    char pad_34[8];
    unsigned char variant_count;
} ObjectPool;

extern int func_07C398(PooledObject *object, PooledObject *template, int slot);

PooledObject *func_07C558(ObjectPool *pool, unsigned int key, PooledObject *template, int slot)
{
    PooledObject *object;
    PooledObject *end = pool->objects + pool->object_count;
    unsigned int index = 0;
    int use_any_slot = 1;

    if (pool->variant_count != 0) {
        PoolVariant *variants = pool->variants;

        for (; index < pool->variant_count; ++index) {
            if (variants[index].key == key) {
                use_any_slot = variants[index].slot_binding == 0;
                break;
            }
        }
        if (index == pool->variant_count) {
            return 0;
        }
    }

    object = pool->objects;
    while (object != end) {
        if ((object->flags & 7) == 0 && object->object_class != 0 &&
            (use_any_slot || object->variant == index)) {
            break;
        }
        ++object;
    }
    if (object == end) {
        return 0;
    }
    object->variant = index;
    if (func_07C398(object, template, slot)) {
        return object;
    }
    return 0;
}
