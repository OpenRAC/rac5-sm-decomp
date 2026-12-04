/* USA LEVEL_04.REL body at 0x1D64E8. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 428 of 428 bytes, 98 differing words.
 * First differing word at +0x0 in the representative placement.
 * Confirm transform and contact callback signatures from their registrations.
 */
typedef struct Object Object;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown_00[8];
    Vec2 direction;
    float scale;
    float radius;
} Query;

typedef struct Box Box;

typedef struct {
    char unknown_00[4];
    int (*onContact)(Object *, void *, const Query *, Vec2 *, Vec2 *);
    char unknown_08[4];
    void (*getTransform)(Object *, Box *);
    float extent[2];
} ColliderOps;

typedef struct {
    ColliderOps *ops;
    unsigned char flags;
} ColliderState;

typedef struct {
    Object *target;
    void *ops;
} Entry;

typedef struct {
    Entry entries[8];
    char unknown_40[7];
    unsigned char colliderCount;
} State;

struct Object {
    char unknown_00[0x30];
    Vec3 position;
    char unknown_3c[0x18];
    Object **colliders;
    State *state;
};

struct Box {
    float ax;
    char unknown_04[4];
    float az;
    char unknown_0c[0x14];
    float bx;
    char unknown_24[4];
    float bz;
    char unknown_2c[4];
    float cx;
    char unknown_34[4];
    float cz;
    char unknown_3c[4];
};

extern int func_129AE8(float *x, float *z, float *out, Box *box, float *extent, float radius);
extern void func_1D6698(Object *object, const Query *queries, int index, const Vec2 *normal, int sound);

int func_1D64E8(Object *object, const Query *queries, int index)
{
    State *state = object->state;
    Entry *entry = &state->entries[index];
    Object *target = entry->target;
    float radius = queries[index].radius;
    Object **colliders = object->colliders;
    unsigned int i;

    for (i = 0; i < state->colliderCount; ++i) {
        Object *collider = colliders[i];
        ColliderState *colliderState = (ColliderState *)collider->state;
        if (colliderState->flags & 1) {
            ColliderOps *ops = colliderState->ops;
            Box scratch;
            Box *box = (Box *)collider;
            Vec2 normal;
            int sound = 1;

            if (ops->getTransform != 0) {
                box = &scratch;
                ops->getTransform(collider, box);
            }
            if ((unsigned char)func_129AE8(&target->position.x, &target->position.z,
                                            &normal.x, box, ops->extent, radius)) {
                if (ops->onContact != 0) {
                    Vec2 position;
                    position.x = target->position.x + normal.x * -radius;
                    position.z = target->position.z + normal.z * -radius;
                    sound = ops->onContact(collider, entry, &queries[index], &normal, &position);
                }
                func_1D6698(object, queries, index, &normal, sound);
                return 1;
            }
        }
    }
    return 0;
}
