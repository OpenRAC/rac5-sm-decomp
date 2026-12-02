/* Source form adapted from the accepted LEVEL_02_1D5660.c range check. */
/* Checks the linked target's status and planar distance after the position probe. */
typedef struct {
    char pad00[0x30];
    float position[4];
    char pad40[0x24];
    unsigned int flags;
} Target;

typedef struct {
    char pad00[0x54];
    Target **target;
} Link;

typedef struct {
    char pad00[0x2C];
    void *probe;
    char pad30[0x30];
    Link *link;
} State;

typedef struct {
    char pad00[0x30];
    float x, y, z;
    char pad3C[0x18];
    State *state;
} Actor;

struct TriggerVolume;
extern int func_08B060(const struct TriggerVolume *volume, const float *point);

static __inline__ int target_active(Target *target)
{
    unsigned int mask = target->flags & 0x20;
    return mask == 0;
}

static __inline__ void copy_position(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

int func_1B7D68(Actor *actor)
{
    State *state = actor->state;
    Target *target = *state->link->target;
    long active = 0;
    float position[4];
    float dx, dz;

    if (target != 0)
        active = target_active(target);
    if ((active & 0xFF) != 0) {
        copy_position(position, target->position);
        if (func_08B060((const struct TriggerVolume *)state->probe, position) != 0) {
            dx = actor->x - position[0];
            dz = actor->z - position[2];
            if (dx * dx + dz * dz <= 625.0f)
                return 1;
        }
    }
    return 0;
}
