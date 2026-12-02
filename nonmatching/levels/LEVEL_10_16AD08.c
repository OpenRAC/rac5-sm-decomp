/* LEVEL_10.REL:0x16AD08.
 * The pinned route links 652 of 776 bytes, with 194 differing words.
 * First differing word at +0x0.
 * Reopen after preserving the two initialization calls, position-copy schedule and retail callback path together.
 */
struct Entity;
typedef void (*PositionChanged)(struct Entity *);

struct EntityCallbacks {
    char pad00[0x28];
    PositionChanged position_changed;
};

struct EntityType {
    char pad00[0x10];
    struct EntityCallbacks *callbacks;
};

struct Entity {
    char pad00[0x20];
    float forward[4];
    float position[4];
    struct EntityType *type;
};

struct SeparationEntry {
    struct Entity *entity;
    unsigned char *walkable;
};

struct Delta2 {
    float x;
    float z;
};

extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern int func_030C98(unsigned char *, float *, int, float);

static __inline__ void copy_position(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_16AD08(struct SeparationEntry *first, struct SeparationEntry *second,
                 struct Delta2 *delta, float distance_squared, float clearance)
{
    struct Delta2 first_delta;
    struct Delta2 second_delta;
    struct SeparationEntry *preferred;
    struct SeparationEntry *fallback;
    struct Entity *written;
    struct Entity *notified;
    PositionChanged changed;
    float first_distance;
    float second_distance;
    struct Delta2 adjustment;
    float position[4];

    memset(&first_delta, 0, sizeof(first_delta));
    first_delta.x = *(float *)first->walkable - first->entity->position[0];
    first_delta.z = *(float *)(first->walkable + 4) - first->entity->position[2];
    first_distance = first_delta.x * first_delta.x + first_delta.z * first_delta.z;

    memset(&second_delta, 0, sizeof(second_delta));
    second_delta.x = *(float *)second->walkable - second->entity->position[0];
    second_delta.z = *(float *)(second->walkable + 4) - second->entity->position[2];
    second_distance = second_delta.x * second_delta.x + second_delta.z * second_delta.z;

    if (0.00001f < distance_squared) {
        float length = sqrtf(distance_squared);
        float scale = (clearance - length) / length;
        delta->z *= scale;
        delta->x *= scale;
    } else {
        delta->x = clearance * first->entity->forward[0];
        delta->z = clearance * first->entity->forward[2];
    }

    adjustment = *delta;
    if (first_distance < second_distance) {
        preferred = second;
        fallback = first;
    } else {
        preferred = first;
        fallback = second;
        adjustment.z = -adjustment.z;
        adjustment.x = -adjustment.x;
    }

    copy_position(position, preferred->entity->position);
    position[0] += adjustment.x;
    position[2] += adjustment.z;
    if (func_030C98(preferred->walkable, position, 1, 0.75f)) {
        written = preferred->entity;
    } else {
        copy_position(position, fallback->entity->position);
        position[0] -= adjustment.x;
        position[2] -= adjustment.z;
        if (!func_030C98(fallback->walkable, position, 1, 0.75f))
            return;
        written = fallback->entity;
    }

    copy_position(written->position, position);
    notified = fallback->entity;
    changed = notified->type->callbacks->position_changed;
    if (changed != 0)
        changed(notified);
}
