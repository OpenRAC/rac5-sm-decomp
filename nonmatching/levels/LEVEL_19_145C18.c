/*
 * pinned links 660/776 bytes, 194 different words, first byte +0x0.
 * Recover vector construction and copy lifetimes, and verify the indirect
 * callback contract and retail memset/sqrtf sites.
 */
/* Resolve the contact by trying each actor's displaced position in turn. */
struct Vec2 {
    float x, z;
};

struct Actor;

struct Methods {
    char pad00[0x28];
    void (*changed)(struct Actor *);
};

struct Descriptor {
    char pad00[0x10];
    struct Methods *methods;
};

struct Actor {
    char pad00[0x20];
    float axis[4];
    float position[4];
    struct Descriptor *descriptor;
};

struct Contact {
    struct Actor *actor;
    unsigned char *test;
};

extern int func_02E528(unsigned char *, float *, int, float);
extern float sqrtf(float);
extern void *memset(void *, int, unsigned int);

static __inline__ float distance_squared(const struct Contact *contact)
{
    const float *position = contact->actor->position;
    const struct Vec2 *point = (const struct Vec2 *)contact->test;
    struct Vec2 difference;
    memset(&difference, 0, sizeof(difference));
    difference.x = point->x - position[0];
    difference.z = point->z - position[2];
    return difference.x * difference.x + difference.z * difference.z;
}

static __inline__ void copy_position(float *to, const float *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}

void func_145C18(struct Contact *first, struct Contact *second,
                 struct Vec2 *offset, float length_squared, float distance)
{
    float first_distance = distance_squared(first);
    float second_distance = distance_squared(second);
    float position[4];
    struct Vec2 delta;
    struct Actor *notify;

    if (length_squared > 0.00001f) {
        float length = sqrtf(length_squared);
        float ratio = (distance - length) / length;
        offset->x *= ratio;
        offset->z *= ratio;
    } else {
        offset->x = distance * first->actor->axis[0];
        offset->z = distance * first->actor->axis[2];
    }
    if (first_distance < second_distance) {
        struct Contact *other = first;
        first = second;
        second = other;
        delta = *offset;
    } else {
        delta.x = -offset->x;
        delta.z = -offset->z;
    }
    copy_position(position, first->actor->position);
    position[0] += delta.x;
    position[2] += delta.z;
    if (func_02E528(first->test, position, 1, 0.75f) != 0) {
        copy_position(first->actor->position, position);
    } else {
        copy_position(position, second->actor->position);
        position[0] -= delta.x;
        position[2] -= delta.z;
        if (func_02E528(second->test, position, 1, 0.75f) == 0)
            return;
        copy_position(second->actor->position, position);
    }
    /* Both successful paths notify the second actor in retail. */
    notify = second->actor;
    if (notify->descriptor->methods->changed)
        notify->descriptor->methods->changed(notify);
}
