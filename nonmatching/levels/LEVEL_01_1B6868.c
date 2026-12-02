/*
 * USA LEVEL_01.REL:0x1B6868, pinned -O2 -G0.
 * 380/408 linked bytes, 86 differing words,
 * first difference at +0x14.
 * Reopen when evidence can confirm which callers guarantee a nonempty
 * candidate list and review the compacted-list cursor.
 */

typedef struct {
    char pad00[0x24];
    unsigned int key;
} ObjectInfo;

typedef struct Object Object;

typedef struct {
    int unavailable;
    Object *target;
    char pad08[0xC];
} TargetSlot;

typedef struct {
    Object *owner;
    TargetSlot slots[5];
    char pad68[0x1C];
    unsigned char locked[5];
} TargetState;

struct Object {
    char pad00[0x30];
    float position[3];
    char pad3C[4];
    ObjectInfo *info;
    char pad44;
    unsigned char state;
    char pad46[0x12];
    TargetState *targets;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x534];
    Object *exclusion;
};

extern unsigned int func_01C3E8(Object **out, unsigned int capacity,
                                const float *position, unsigned int category,
                                unsigned int mask, int mode, int include,
                                float radius);

unsigned int func_1B6868(Object *object)
{
    Object *found[32];
    TargetState *targets = object->targets;
    unsigned int count = func_01C3E8(found, 32, object->position,
                                    0x129, 0x101, 2, 1, 15.0f);
    unsigned int i = 0;
    unsigned int next = 0;

    while (i < count) {
        if ((found[i]->flags & 0x40F) == 1 && found[i] == targets->owner->exclusion)
            found[i] = found[--count];
        else
            i++;
    }

    for (i = 0; i < 5; i++) {
        TargetSlot *slot = &targets->slots[i];
        int replace = 0;

        if (targets->locked[i])
            continue;
        if (slot->unavailable != 0) {
            replace = slot->unavailable == 1;
        } else {
            Object *target = slot->target;

            if (!(target->flags & 0xE)) {
                unsigned int key = target->info->key;

                if (key == 0x23823240U && target->state >= 3)
                    replace = 1;
                if (key == 0x804865E2U && target->state != 3)
                    replace = 1;
            }
        }
        if (replace) {
            slot->unavailable = 0;
            slot->target = found[next++];
            if (next == count)
                next = 0;
        }
    }
    return count;
}
