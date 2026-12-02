/* USA LEVEL_01.REL:1B6A30. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 1300 of 1268 bytes, 309 differing words. First byte at +0x24.
 * Reopen when the candidate record's original copy and validity representation
 * is recovered.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct Object Object;

typedef struct {
    char pad_00[0x0c];
    Object *objects;
    char pad_10[0x14];
    unsigned int tag;
    char pad_28[8];
    unsigned int count;
    char pad_34[0x10];
} Class;

typedef struct {
    char pad_00[0x34];
    Class *classes;
    unsigned int count;
} ClassRegistry;

typedef struct {
    int kind;
    union {
        Object *object;
        int id;
    } target;
    Vec3 position;
} Target;

typedef struct {
    char pad_00[4];
    Target slots[5];
    char pad_68[0x14];
    unsigned int enabled;
    char pad_80[4];
    unsigned char occupied[5];
} TargetState;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3c[4];
    Class *class;
    char pad_44;
    unsigned char state;
    char pad_46[0x12];
    TargetState *targets;
    char pad_5c[8];
    unsigned int flags;
    char pad_68[0x18];
};

extern ClassRegistry *D_00206D90;
extern int func_154C80(int *ids, Vec3 *positions, int maximum,
                       const Vec3 *origin, float radius_squared);

static __inline__ unsigned int collect_objects(Target *out, unsigned int count,
                                               const Object *owner, unsigned int tag)
{
    ClassRegistry *registry = D_00206D90;
    Class *entry = 0;
    Object *object, *end;
    unsigned int i;

    for (i = 0; i < registry->count; ++i) {
        if (registry->classes[i].tag == tag) {
            entry = &registry->classes[i];
            break;
        }
    }

    if (entry != 0) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; ++object) {
            float dx = object->position.x - owner->position.x;
            float dy = object->position.y - owner->position.y;
            float dz = object->position.z - owner->position.z;

            if (dx * dx + dy * dy + dz * dz < 225.0f && object->state < 3
                && (owner->flags & 0x40fu) == 1u) {
                out[count].kind = 0;
                out[count++].target.object = object;
                if (count == 32)
                    break;
            }
        }
    }
    return count;
}

unsigned int func_1B6A30(Object *owner)
{
    TargetState *state = owner->targets;
    Target candidates[32];
    int ids[32];
    Vec3 positions[32];
    unsigned int count = 0;
    unsigned int i, j, next;

    if (state->enabled == 0)
        return 0;

    count = collect_objects(candidates, count, owner, 0x804865e2u);
    if (count < 32)
        count = collect_objects(candidates, count, owner, 0x23823240u);
    if (count < 32) {
        int found = func_154C80(ids, positions, 32 - (int)count, &owner->position, 225.0f);
        int n;
        for (n = 0; n != found; ++n) {
            candidates[count].kind = 1;
            candidates[count].target.id = ids[n];
            candidates[count++].position = positions[n];
        }
    }

    for (i = 0; i < count; ) {
        for (j = 0; j < 5; ++j) {
            const Target *slot = &state->slots[j];
            const Target *entry = &candidates[i];
            int kind = slot->kind;

            if (kind == entry->kind &&
                (kind == 0 ? slot->target.object == entry->target.object :
                 kind == 1 ? slot->target.id == entry->target.id : 1))
                break;
        }
        if (j < 5)
            candidates[i] = candidates[--count];
        else
            ++i;
    }

    next = 0;
    for (i = 0; i < 5; ++i) {
        Target *slot = &state->slots[i];
        int replace;
        if (state->occupied[i] != 0)
            continue;
        if (slot->kind == 0) {
            Object *object = slot->target.object;
            replace = (object->flags & 0x0eu) != 0 ||
                (object->class->tag == 0x23823240u && object->state > 2) ||
                (object->class->tag == 0x804865e2u && object->state != 3);
        } else {
            replace = slot->kind != 1;
        }
        if (replace) {
            if (next == count)
                break;
            *slot = candidates[next++];
        }
    }
    return count;
}
