/* USA LEVEL_01.REL:0x16D6A0, 776-byte body.
 * Isolated pinned / gnu-ee-trial, -O2 -G0.
 * 636 of 776 bytes compiled. First differing word +0x0. GCC drops both
 * overwritten vector initializations.
 * Reopen: Recover the original vector constructors, storage lifetimes and
 * callback branch layout.
 */
typedef struct Actor Actor;

typedef struct {
    char pad00[0x28];
    void (*position_changed)(Actor *);
} PositionMethods;

typedef struct {
    char pad00[0x10];
    PositionMethods *methods;
} ActorClass;

struct Actor {
    char pad00[0x20];
    float axis[4];
    float position[4];
    ActorClass *class_data;
};

typedef struct {
    Actor *actor;
    unsigned char *collision;
} Constraint;

extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float squared);
extern int func_0309E0(unsigned char *collision, float *target, int check, float radius);

static __inline__ void copy_position(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_16D6A0(Constraint *first, Constraint *second, float *delta,
                  float square, float distance)
{
    float from_first[2];
    float from_second[2];
    float first_length, second_length, x, z;
    float position[4];
    Constraint *shorter, *longer;
    void (*changed)(Actor *);

    memset(from_first, 0, sizeof(from_first));
    from_first[0] = ((float *)first->collision)[0] - first->actor->position[0];
    from_first[1] = ((float *)first->collision)[1] - first->actor->position[2];
    first_length = from_first[0] * from_first[0] + from_first[1] * from_first[1];
    memset(from_second, 0, sizeof(from_second));
    from_second[0] = ((float *)second->collision)[0] - second->actor->position[0];
    from_second[1] = ((float *)second->collision)[1] - second->actor->position[2];
    second_length = from_second[0] * from_second[0] + from_second[1] * from_second[1];

    if (square > 1e-5f) {
        float length = sqrtf(square);
        float factor = (distance - length) / length;

        delta[1] *= factor;
        delta[0] *= factor;
    } else {
        delta[0] = distance * first->actor->axis[0];
        delta[1] = distance * first->actor->axis[2];
    }

    if (first_length < second_length) {
        shorter = first;
        longer = second;
        x = delta[0];
        z = delta[1];
    } else {
        shorter = second;
        longer = first;
        x = -delta[0];
        z = -delta[1];
    }

    copy_position(position, longer->actor->position);
    position[0] += x;
    position[2] += z;
    if (func_0309E0(longer->collision, position, 1, 0.75f)) {
        copy_position(longer->actor->position, position);
    } else {
        copy_position(position, shorter->actor->position);
        position[0] -= x;
        position[2] -= z;
        if (!func_0309E0(shorter->collision, position, 1, 0.75f))
            return;
        copy_position(shorter->actor->position, position);
    }

    changed = shorter->actor->class_data->methods->position_changed;
    if (changed)
        changed(shorter->actor);
}
