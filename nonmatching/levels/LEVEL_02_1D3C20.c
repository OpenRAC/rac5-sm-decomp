/* USA LEVEL_02.REL:0x1D3C20, 1032-byte StoneIdol initializer.
 * Pinned GNU EE and SN link give 1024 bytes and 234 differing words
 * from +0x4. Recover the update dispatcher and the branch layout
 * of the eight-slot registration before retrying.
 */
typedef struct Actor Actor;

typedef union {
    unsigned int offset;
    Actor *actor;
} ActorReference;

typedef struct {
    char pad00[0x2c];
    ActorReference region;
    ActorReference required_target;
    ActorReference claimant;
    ActorReference group;
    ActorReference trigger;
    ActorReference destination;
    char pad44[5];
    unsigned char claim_slot;
    unsigned char group_slot;
    char pad4b;
    unsigned char threshold;
    unsigned char threshold_enabled;
} IdolState;

typedef struct {
    Actor *actor;
    IdolState *state;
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

typedef struct {
    char pad00[0xdc];
    void (*update)(Actor *);
} ActorCallbacks;

struct Actor {
    char pad00[0x30];
    float position[4];
    ActorClass *kind;
    unsigned char variant;
    unsigned char state;
    char pad46[2];
    ActorCallbacks *callbacks;
    char pad4c[8];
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

struct Mat_018F38;
extern int func_0199C0(struct Mat_018F38 *, struct Mat_018F38 *,
                       unsigned short *, unsigned char *);
extern int func_030090(void *state);
extern int func_181020(Actor *group, Actor *actor, IdolState *state, float, float);
extern int func_014AA0(int position, int height, int mode, float range);
extern void func_1D4568(Actor *actor, unsigned char previous, unsigned char next);
extern void func_1D4F90(Actor *actor);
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

static __inline__ unsigned int claim_slot(Claim *claims, Actor *actor, IdolState *state)
{
    unsigned int i;

    for (i = 0; i < 8; ++i) {
        if (claims[i].actor == actor)
            return i;
    }
    for (i = 0; i < 8; ++i) {
        if (claims[i].actor == 0) {
            claims[i].actor = actor;
            claims[i].weight = 0.8f;
            claims[i].state = state;
            return i;
        }
    }
    return 0xff;
}

static __inline__ void register_bounds(Actor *actor, BoundsNode *node)
{
    ActorVariant *variant = &actor->kind->variants[actor->variant];
    unsigned int mask = actor->flags & 0x1420;
    unsigned int flags = mask | 0x81;
    float lo[4];
    float hi[4];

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
    if (func_088610(lo, hi, node->actor)) {
        float dx = hi[0] - lo[0];
        float dz = hi[2] - lo[2];
        int region = dx > 8.0f || dz > 8.0f;

        node->region = region;
        func_09BC40(&D_00246BF8[region], node, lo, hi, flags | 0x10);
    }
}

int func_1D3C20(Actor *actor)
{
    IdolState *state = actor->info;
    unsigned char current_threshold;
    BoundsNode *node;

    if (state->threshold_enabled != 0 &&
        func_0199C0(0, 0, 0, &current_threshold) &&
        current_threshold >= state->threshold)
        return 0;
    if (!resolve_region(&state->region))
        return 0;
    if (func_030090(state) == 0)
        return 0;
    if (!resolve_actor(&state->group))
        return 0;
    if (!resolve_actor(&state->required_target))
        return 0;
    if (!resolve_actor(&state->claimant))
        state->claim_slot = 0xff;
    if (actor->state == 1) {
        if (!resolve_region(&state->trigger))
            return 0;
        if (!resolve_region(&state->destination))
            return 0;
    }
    if (actor->state < 2 && !func_014AA0((int)actor->position, 0, 1, 0.2f))
        return 0;

    node = actor->node;
    actor->flags |= 0x1000;
    node->kind = 2;
    node->actor = actor;
    node->back = 0;
    node->next = 0;
    if (actor->state == 0) {
        state->claim_slot = claim_slot(state->claimant.actor->info, actor, state);
        register_bounds(actor, node);
    }
    state->group_slot = func_181020(state->group.actor, actor, state, 0.35f, 0.35f);
    func_1D4568(actor, 0xff, actor->state);
    actor->attributes = (actor->attributes & ~0xf0000U) | 0x20000U;
    actor->callbacks->update = func_1D4F90;
    return 1;
}
