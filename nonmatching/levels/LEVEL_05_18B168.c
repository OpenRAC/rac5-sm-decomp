/*
 * LEVEL_05.REL [0x18B168, 0x18B318).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 424 of 432 bytes with 28 differing words. First difference
 * +0x8.
 * Reopen on the saved-FPR prologue and division padding route, then reconcile
 * coordinate pointer lifetime.
 */
typedef struct Actor Actor;

typedef struct {
    unsigned int target;
    unsigned int parent;
    float speed;
    float inverse_distance;
    unsigned char reserved_10[8];
    float height;
    float height_range;
    unsigned char reserved_20[12];
    unsigned char register_owner;
} Settings;

typedef struct {
    unsigned int state;
    unsigned char reserved_04[10];
    unsigned char kind;
    Actor *owner;
    unsigned int link;
    unsigned char reserved_18[12];
    unsigned int flags;
    float distance;
} State;

typedef struct {
    unsigned char reserved_00[0x24];
    float distance;
} ModelPart;

typedef struct {
    unsigned char reserved_00[4];
    ModelPart *part;
} ModelParts;

typedef struct {
    unsigned char reserved_00[0x14];
    ModelParts *parts;
} Model;

struct Actor {
    unsigned char reserved_00[0x20];
    float displacement[4];
    unsigned char reserved_30[0x16];
    unsigned char substate;
    Model *model;
    unsigned char reserved_4C[8];
    Settings *settings;
    State *state;
    unsigned char reserved_5C[8];
    unsigned int flags;
    unsigned int color;
    unsigned char reserved_6C[4];
    float height;
};

extern unsigned char *D_001F5E14;
extern int rand(void);
extern float sqrtf(float value);

static __inline__ int rebase(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = (unsigned int)(D_001F5E14 + *slot);
    return 1;
}

int func_18B168(Actor *actor)
{
    State *state = actor->state;
    Settings *settings = actor->settings;
    float lo;
    float hi;
    float distance;
    float range;
    float fraction;

    state->flags = 0;
    if (!rebase(&settings->parent))
        return 0;
    if (!rebase(&settings->target))
        return 0;

    hi = settings->height_range;
    lo = -hi;
    range = hi - lo;
    fraction = (float)rand() * 4.656612873077393e-10f;
    actor->height = settings->height + (lo + range * fraction);
    actor->color = 0x00FFFFFF;
    actor->substate = 0;
    actor->flags |= 0x860;

    if (settings->register_owner) {
        state->owner = actor;
        state->kind = 2;
        state->link = 0;
        state->state = 0;
        state->flags = 0;
    }
    settings->speed *= 0.033333335f;
    distance = sqrtf(actor->displacement[0] * actor->displacement[0]
                     + actor->displacement[1] * actor->displacement[1]
                     + actor->displacement[2] * actor->displacement[2]);
    state->distance = distance;
    settings->inverse_distance = 1.0f / distance;
    actor->model->parts->part->distance = state->distance;
    return 1;
}
