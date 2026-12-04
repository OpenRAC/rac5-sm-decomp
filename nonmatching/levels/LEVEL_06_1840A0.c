/* LEVEL_06.REL [0x1840A0, 0x18433C). Pinned link: 664/668 bytes, first differing word +0x54.
 * Revisit the group fallback and callback table once their shared contracts are recovered.
 */
typedef struct Actor Actor;

typedef union {
    unsigned int offset;
    Actor *actor;
} ActorReference;

typedef struct {
    char pad00[0x10];
    int links[3];
    char pad1C[0x0C];
    unsigned char mode;
    unsigned char counter;
} LinkedFields;

typedef struct {
    LinkedFields linked;
    ActorReference primary;
    unsigned int required;
    char pad34[8];
    unsigned int extra;
    char pad40[4];
    ActorReference optional;
    ActorReference group;
    unsigned int fallback;
} Parameters;

typedef struct {
    int active;
    char pad04[0x0A];
    unsigned char state;
    char pad0F;
    Actor *owner;
    int timer;
    char pad18[0x78];
    float setting;
    char pad94[0x42];
    unsigned char slot;
    char padD7;
    unsigned char count;
    char padD9[3];
} State;

typedef struct {
    char pad00[0x28];
    float opacity;
    char pad2C[8];
} Variant;

typedef struct {
    int unused;
    Variant *variants;
} Model;

typedef struct {
    char pad00[0xDC];
    void (*slotDC)(Actor *);
    void (*slotE0)(Actor *);
} Callbacks;

struct Actor {
    char pad00[0x40];
    Model *model;
    unsigned char variant;
    unsigned char state;
    char pad46[2];
    Callbacks *callbacks;
    char pad4C[8];
    Parameters *parameters;
    State *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xE];
    unsigned char brightness;
    unsigned char tint;
    unsigned int render_flags;
};

extern int D_001F5994;
extern int D_00209670;
extern float D_00208C80[][4][4];

extern void *memset(void *destination, int value, unsigned int size);
extern int func_02DCB0(LinkedFields *fields);
extern void func_187A78(Actor *actor);
extern void func_15EB70(char *group, char *member, int value);
extern int func_15BD78(Actor *group, Actor *member, Parameters *parameters,
                      float minimum, float maximum);
extern int func_026840(void);
extern void func_1864F0(Actor *actor);
extern void func_186740(Actor *actor);
extern void func_186948(Actor *actor);

static inline int rebase(unsigned int *offset)
{
    if (!*offset)
        return 0;
    *offset += D_001F5994;
    return 1;
}

static inline int resolve(ActorReference *reference)
{
    Actor *actor;

    if (!reference->offset)
        return 0;
    actor = (Actor *)(reference->offset + D_001F5994);
    if (!actor->model) {
        reference->actor = 0;
        return 0;
    }
    reference->actor = actor;
    return 1;
}

static inline void attach_to_group(Actor *actor, ActorReference *group,
                                   void (*fallback)(Actor *))
{
    if (resolve(group)) {
        if (*((unsigned char *)group->actor->data + 0x60) < 12)
            func_15EB70((char *)group->actor, (char *)actor, (int)fallback);
    } else if (fallback) {
        fallback(actor);
    }
    actor->flags |= 0x30u;
}

int func_1840A0(Actor *actor)
{
    State *state = actor->data;
    Parameters *parameters = actor->parameters;

    actor->render_flags = (actor->render_flags & 0xFFF0FFFFu) | 0x20000u;
    memset(state, 0, sizeof(*state));
    if (actor->state >= 5 || !rebase(&parameters->required))
        return 0;

    func_02DCB0(&parameters->linked);
    if (parameters->group.offset)
        attach_to_group(actor, &parameters->group, func_187A78);
    if (!resolve(&parameters->primary))
        return 0;
    if (!parameters->group.actor)
        state->slot = func_15BD78(parameters->primary.actor, actor, parameters, 0.75f, 1.0f);

    resolve(&parameters->optional);
    rebase(&parameters->extra);
    rebase(&parameters->fallback);

    state->count = 0;
    state->setting = D_00208C80[D_00209670 - 1][func_026840()][1];
    actor->callbacks->slotE0 = func_1864F0;
    actor->callbacks->slotDC = func_186740;
    actor->model->variants[actor->variant].opacity = 1.0f;
    actor->brightness = 0x40;
    actor->tint = 0x40;
    func_186948(actor);

    state->owner = actor;
    state->state = 2;
    state->active = 0;
    state->timer = 0;
    return 1;
}
