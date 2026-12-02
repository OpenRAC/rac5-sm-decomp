/* USA LEVEL_02.REL 0x1B7C28. Unaccepted reconstruction.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link 304/316 bytes, 79 differing words.
 * First differing word +0x0.
 * Reopen when evidence supports this next step.
 * Recover the byte index and predicate live ranges shared by the seven-slot range scan.
 */
/* Tests each of the seven targets for status and planar range. */
typedef struct {
    char pad00[0x30];
    float position[4];
    char pad40[0x24];
    unsigned int flags;
} Target;

typedef struct {
    Target *target;
    char pad04[12];
} Slot;

typedef struct {
    char pad00[0x54];
    Slot *slots;
} Owner;

typedef struct {
    char pad00[0x2C];
    void *probe;
    char pad30[0x30];
    Owner *owner;
    char pad64[5];
    unsigned char selected;
} State;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[0x18];
    State *state;
} Actor;

extern int func_08B060(void *probe, float *position);

static __inline__ long slot_active(Owner *owner, unsigned char index)
{
    long active = 0;

    if (index != 0xFF) {
        Target *target = owner->slots[index].target;
        if (target != 0)
            active = (target->flags & 0x20) == 0;
    }
    return active;
}

static __inline__ void copy_position(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

int func_1B7C28(Actor *actor)
{
    unsigned int i;
    float *origin = actor->position;
    State *state = actor->state;
    Owner *owner = state->owner;
    float position[4];

    for (i = 0; i < 7; i++) {
        unsigned char index = i;
        long active = slot_active(owner, index);

        if ((active & 0xFF) != 0) {
            copy_position(position, owner->slots[index].target->position);
            if (func_08B060(state->probe, position) != 0) {
                float dx = origin[0] - position[0];
                float dz = origin[2] - position[2];
                if (dx * dx + dz * dz <= 625.0f)
                    return 1;
            }
        }
    }
    return 0;
}
