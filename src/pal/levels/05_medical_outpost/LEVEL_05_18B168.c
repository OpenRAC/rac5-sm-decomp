/* RAC5 role
 * Symbol: func_18B168
 * Name: InitActorMotion
 * Kind: descriptive
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Requires both parent and target, picks a height within the configured spread
 *   and divides speed by 25. Saves the travel distance and its reciprocal.
 * Evidence: The displacement length also goes to the model part. The optional owner
 *   record starts with both links clear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x18C5D0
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

typedef struct State {
    struct State *next;
    unsigned char reserved_04[10];
    unsigned char kind;
    Actor *owner;
    struct State *previous;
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
    const float *coordinates;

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
        state->previous = 0;
        state->next = 0;
    }
    state->flags = 0;
    coordinates = actor->displacement;
    settings->speed *= (1.0f / 25.0f);
    distance = sqrtf(actor->displacement[0] * actor->displacement[0]
                     + coordinates[1] * coordinates[1]
                     + coordinates[2] * coordinates[2]);
    state->distance = distance;
    settings->inverse_distance = 1.0f / distance;
    actor->model->parts->part->distance = state->distance;
    return 1;
}
