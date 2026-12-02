/* Remove invalid targets and flag nearby actors for the turret. */
typedef struct Actor Actor;

typedef struct {
    char pad00[0x10];
    Actor *actors[8];
    char pad30[4];
    signed char selected;
} ActorState;

struct Actor {
    char pad00[0x30];
    float position[3];
    char pad3C[9];
    unsigned char mode;
    char pad46[0x0E];
    ActorState *state;
    char pad58[0x0C];
    unsigned int flags;
};

typedef struct {
    float x;
    float y;
    float z;
} Position;

static __inline__ float horizontal_distance_squared(Position *difference)
{
    return difference->x * difference->x + difference->z * difference->z;
}

static __inline__ void horizontal_difference(Position *out, const float *first,
                                             const float *second)
{
    out->y = 0.0f;
    out->x = first[0] - second[0];
    out->z = first[2] - second[2];
}

void func_181FA0(Actor *owner)
{
    ActorState *state = owner->state;
    unsigned int i;

    for (i = 0; i < 8; ++i) {
        Actor *actor = state->actors[i];
        unsigned int j;

        if (actor == 0 || actor->mode == 0x1D)
            continue;
        if (actor->flags & 6) {
            if ((int)i == state->selected)
                state->selected = -1;
            state->actors[i] = 0;
            continue;
        }

        for (j = 0; j < 8; ++j) {
            Actor *other;
            Position difference;

            if (i == j)
                continue;
            other = state->actors[j];
            if (other == 0 || other->mode != 0x1D)
                continue;
            if (0.5f < __builtin_fabsf(actor->position[1] - other->position[1]))
                continue;
            horizontal_difference(&difference, actor->position, other->position);
            if (horizontal_distance_squared(&difference) < 1.0f)
                other->mode = 0x20;
        }
    }
}
