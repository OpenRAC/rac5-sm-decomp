/* USA LEVEL_02.REL:0x162E70, 704-byte BuryBlossom initializer.
 * Pinned GNU EE and SN link differ by 146 words from +0x8.
 * Check the descriptor dispatch contract and recover the separate link
 * stores and bounds temporaries before retrying register allocation.
 */
typedef struct Actor Actor;
typedef struct BlossomWork BlossomWork;

typedef struct {
    char pad00[0xc];
    int effect_0c;
    int effect_10;
    int effect_14;
    char pad18[0x10];
    float scale;
    char pad2c[8];
} ActorVariant;

typedef struct {
    char pad00[4];
    ActorVariant *variants;
    char pad08[0x37];
    unsigned char effect_class;
} ActorClass;

typedef union {
    unsigned int offset;
    Actor *actor;
} ActorReference;

typedef struct {
    ActorReference primary;
    ActorReference optional_first;
    ActorReference secondary;
    ActorReference optional_second;
    ActorReference optional_third;
} BlossomReferences;

typedef struct {
    char pad00[0xdc];
    void (*callback_dc)(Actor *);
    void (*callback_e0)(Actor *);
} ActorCallbacks;

typedef struct BoundsNode {
    struct BoundsNode *next;
    char pad04[0xa];
    unsigned char kind;
    unsigned char region;
    Actor *actor;
    struct BoundsNode **back;
} BoundsNode;

struct BlossomWork {
    char pad00[0x44];
    float effect_value;
    BoundsNode node;
    int timers[5];
    unsigned char mode_74;
};

struct Actor {
    char pad00[0x40];
    ActorClass *kind;
    unsigned char variant;
    unsigned char state;
    char pad46[2];
    ActorCallbacks *callbacks;
    char pad4c[8];
    BlossomReferences *refs;
    BlossomWork *work;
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

extern void func_090250(void *state, int kind, int visible);
extern int func_092660(ActorCallbacks *callbacks, void *state);
extern void func_164178(Actor *actor);
extern void func_1641A0(Actor *actor);
extern void func_163700(void *actor, int previous, int next);
extern int func_088610(void *lo, void *hi, void *actor);
extern void func_09BC40(BoundsRegion *region, BoundsNode *node,
                       float *lo, float *hi, unsigned int flags);

static __inline__ int resolve_required(ActorReference *reference)
{
    unsigned int offset = reference->offset;

    if (offset == 0)
        return 0;
    reference->actor = (Actor *)(D_0021BD54 + offset);
    return 1;
}

static __inline__ void resolve_optional(ActorReference *reference)
{
    unsigned int offset = reference->offset;
    Actor *actor;

    if (offset != 0) {
        actor = (Actor *)(D_0021BD54 + offset);
        if (actor->kind == 0)
            actor = 0;
        reference->actor = actor;
    }
}

int func_162E70(Actor *actor)
{
    BlossomWork *work = actor->work;
    BlossomReferences *refs = actor->refs;
    ActorVariant *variant;
    BoundsNode *node;
    unsigned int flags;
    unsigned int base;
    int region;
    float lo[4];
    float hi[4];

    work->effect_value = 0.0f;
    work->timers[0] = 0;
    work->timers[1] = 0;
    work->timers[2] = 0;
    work->timers[3] = 0;
    work->timers[4] = 0;
    work->mode_74 = 0;
    func_090250(work, 3, 1);
    func_092660(actor->callbacks, work);
    actor->callbacks->callback_e0 = func_164178;
    actor->callbacks->callback_dc = func_1641A0;
    if (!resolve_required(&refs->primary))
        return 0;
    if (!resolve_required(&refs->secondary))
        return 0;
    resolve_optional(&refs->optional_first);
    resolve_optional(&refs->optional_second);
    resolve_optional(&refs->optional_third);

    actor->attributes = (actor->attributes & ~0xf0000U) | 0x20000U;
    actor->kind->variants[actor->variant].scale = 1.0f;
    node = &work->node;
    func_163700(actor, 0xff, actor->state);
    actor->flags |= 0x1000;
    node->actor = actor;
    node->kind = 2;
    node->back = 0;
    node->next = 0;
    variant = &actor->kind->variants[actor->variant];
    base = actor->flags & 0x1420;
    flags = base | 0x81;
    if (variant->effect_0c == 0)
        flags = base | 1;
    if (variant->effect_10 != 0)
        flags |= 0x100;
    if (variant->effect_14 != 0)
        flags |= 0x200;
    if (actor->kind->effect_class == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_088610(lo, hi, node->actor)) {
        float dx = hi[0] - lo[0];
        float dz = hi[2] - lo[2];

        region = dx > 8.0f || dz > 8.0f;
        node->region = region;
        func_09BC40(&D_00246BF8[region], node, lo, hi, flags | 0x10);
    }
    return 1;
}
