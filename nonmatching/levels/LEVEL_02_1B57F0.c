/* USA LEVEL_02.REL:0x1B57F0, 816-byte body.
 * pinned and SN link give 812 bytes and 162
 * differing words from +0x40.
 * The eight slots use a first lookup followed by a first-free pass.
 * Revisit with an independently recovered descriptor dispatch contract
 * and the slot search forms retained in the other actor initializers.
 */
typedef struct Actor Actor;

typedef union {
    unsigned int offset;
    Actor *actor;
} ActorReference;

typedef struct {
    char pad00[0x2c];
    ActorReference region;
    char pad30[0x1c];
    ActorReference group;
    char pad50[0x10];
    ActorReference required_target;
    ActorReference claimant;
    unsigned char group_slot;
    unsigned char selected_slot;
    unsigned char claim_slot;
} PygmyState;

typedef struct {
    Actor *actor;
    PygmyState *state;
    char pad08[8];
    float weight;
    char pad14[4];
} Claim;

typedef struct {
    char pad00[0xc];
    int flag_0c;
    int flag_10;
    int flag_14;
    char pad18[0x1c];
} ActorVariant;

typedef struct {
    char pad00[4];
    ActorVariant *variants;
    char pad08[0x37];
    unsigned char effect_class;
} ActorClass;

typedef struct BoundsNode {
    struct BoundsNode *next;
    char pad04[0xa];
    unsigned char kind;
    unsigned char region;
    Actor *actor;
    struct BoundsNode **back;
} BoundsNode;

struct Actor {
    char pad00[0x30];
    float position[4];
    ActorClass *kind;
    unsigned char variant;
    unsigned char state;
    char pad46[0xe];
    void *info;
    BoundsNode *node;
    char pad5c[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int attributes;
};

typedef struct {
    char bytes[0x68];
} BoundsRegion;

extern char *D_0021BD54;
extern BoundsRegion D_00246BF8[];

extern int func_030090(void *state);
extern int func_181020(Actor *group, Actor *actor, PygmyState *state, float, float);
extern int func_014AA0(int position, int height, int mode, float range);
extern void func_1B5FC0(Actor *actor, int previous, int next);
extern int func_088610(void *lo, void *hi, void *actor);
extern void func_09BC40(BoundsRegion *region, BoundsNode *node,
                       float *lo, float *hi, unsigned int flags);

static __inline__ int resolve_region(ActorReference *reference)
{
    unsigned int offset = reference->offset;

    if (offset == 0)
        return 0;
    reference->actor = (Actor *)(D_0021BD54 + offset);
    return 1;
}

static __inline__ int resolve_actor(ActorReference *reference)
{
    unsigned int offset = reference->offset;
    Actor *actor;

    if (offset != 0) {
        actor = (Actor *)(D_0021BD54 + offset);
        if (actor->kind != 0) {
            reference->actor = actor;
            return 1;
        }
        reference->offset = 0;
    }
    return 0;
}

static __inline__ unsigned int claim_slot(Claim *claims, Actor *actor, PygmyState *state)
{
    unsigned int i;

    for (i = 0; i < 8; ++i) {
        if (claims[i].actor == actor)
            return i;
    }
    for (i = 0; i < 8; ++i) {
        if (claims[i].actor == 0) {
            claims[i].actor = actor;
            claims[i].weight = 1.0f;
            claims[i].state = state;
            return i;
        }
    }
    return 0xff;
}

int func_1B57F0(Actor *actor)
{
    PygmyState *state = actor->info;
    BoundsNode *node;
    ActorVariant *variant;
    unsigned int mask;
    unsigned int flags;
    unsigned int slot;
    int region;
    float lo[4];
    float hi[4];

    if (!resolve_region(&state->region)) {
        return 0;
    }
    if (func_030090(state) != 1)
        return 0;
    if (!resolve_actor(&state->group))
        return 0;
    if (!resolve_actor(&state->required_target))
        return 0;
    if (resolve_actor(&state->claimant))
        slot = claim_slot(state->claimant.actor->info, actor, state);
    else
        slot = 0xff;
    state->claim_slot = slot;
    state->group_slot = func_181020(state->group.actor, actor, state, 0.5f, 0.5f);
    if (!func_014AA0((int)actor->position, 0, 1, 2.0f))
        return 0;

    actor->attributes = (actor->attributes & ~0xf0000U) | 0x20000U;
    func_1B5FC0(actor, 0xff, actor->state);
    node = actor->node;
    actor->flags |= 0x1000;
    node->kind = 2;
    node->actor = actor;
    node->back = 0;
    node->next = 0;
    variant = &actor->kind->variants[actor->variant];
    mask = actor->flags & 0x1420;
    flags = mask | 0x81;
    if (variant->flag_0c == 0)
        flags = mask | 1;
    if (variant->flag_10 != 0)
        flags |= 0x100;
    if (variant->flag_14 != 0)
        flags |= 0x200;
    if (actor->kind->effect_class == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_088610(lo, hi, actor)) {
        float dx = hi[0] - lo[0];
        float dz = hi[2] - lo[2];

        region = dx > 8.0f || dz > 8.0f;
        node->region = region;
        func_09BC40(&D_00246BF8[region], node, lo, hi, flags | 0x10);
    }
    return 1;
}
