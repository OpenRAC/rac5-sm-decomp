/* USA LEVEL_04.REL body at 0x1D5200. Retained C reconstruction.
 * Linked using the gnu-ee-trial-divpad compiler route and GNU EE as.
 * 600 of 624 bytes, 155 differing words.
 * First differing word at +0x0 in the representative placement.
 * Recover the original normalization temporaries and sqrtf placement.
 */
typedef struct Object Object;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown_00[4];
    void (*apply)(Object *, Object *, Vec2 *, Vec2 *, int);
    char unknown_08[8];
    float scale;
} EntryOps;

typedef struct {
    Object *target;
    EntryOps *ops;
} Entry;

typedef struct {
    char unknown_00[0x20];
    void (*notify)(Object *, int, int, const Vec3 *, int, Object *, float);
} ClassTable;

typedef struct {
    Entry entries[8];
    char unknown_40[4];
    unsigned char entryCount;
} State;

struct Object {
    char unknown_00[0x30];
    Vec3 position;
    char unknown_3c[4];
    ClassTable *classTable;
    char unknown_44[0x14];
    State *state;
};

extern float func_1D7428(char *);
extern float sqrtf(float);

int func_1D5200(Object *owner, const Object *excluded, const Vec3 *center, Object *source,
                float radius, float strength, float amount, const Vec3 *direction)
{
    State *state = owner->state;
    unsigned int i;
    int hit = 0;

    for (i = 0; i < state->entryCount; ++i) {
        Entry *entry = &state->entries[i];
        Object *target = entry->target;
        Vec2 delta;
        float targetRadius;
        float r;
        float len2;

        if (target == excluded)
            continue;
        targetRadius = func_1D7428((char *)target);
        r = radius + targetRadius;
        delta.x = target->position.x - center->x;
        delta.z = target->position.z - center->z;
        len2 = delta.x * delta.x + delta.z * delta.z;
        if (len2 <= r * r) {
            target->classTable->notify(target, 2, 1, center, 0, source, strength);
            hit = 1;
            if (!(__builtin_fabsf(amount) <= 0.00001f)) {
                float inv = 1.0f / sqrtf(len2);
                Vec2 position;
                Vec2 effect;
                float scale;
                delta.x *= inv;
                delta.z *= inv;
                position.x = target->position.x + delta.x * -targetRadius;
                position.z = target->position.z + delta.z * -targetRadius;
                scale = amount / entry->ops->scale;
                if (direction != 0) {
                    effect.x = scale * direction->x;
                    effect.z = scale * direction->z;
                } else {
                    effect.x = scale * delta.x;
                    effect.z = scale * delta.z;
                }
                entry->ops->apply(target, source, &effect, &position, 0);
            }
        }
    }
    return hit;
}
