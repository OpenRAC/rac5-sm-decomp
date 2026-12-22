/* RAC5 role
 * Symbol: func_1B57F0
 * Name: activate__PygmyB
 * Kind: descriptive
 * Subsystem: PygmyB / Activation
 * Confidence: high
 * Behavior: Activates a PygmyB. The file offsets of a region, a group and
 *   two actors in the settings become pointers; an actor without a model
 *   counts as missing. It fails when the region, the group or the first actor
 *   is missing, when the common settings are not ready or when no ground is
 *   found within 2 units. If the second actor is present, the PygmyB takes a
 *   free claim (of 8) in the table of that actor. It then takes a slot in the
 *   group, starts its first state and registers its bounds in the near or the
 *   far pool, depending on whether they are wider than 8 units.
 * Evidence: First callback of the class PygmyB at 0x23D6E0. func_181020
 *   returns a group slot, func_1B57F0 stores it at 0x68 and LEVEL_02:0x1B5B20
 *   (deactivate) frees the same slots. func_088610 returns the bounds and
 *   func_09BC40 inserts the node. D_0021BD54 is the base of the loaded level
 *   data.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B57F0; one complete USA placement
 */

/* LEVEL_02.REL:0x1B57F0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor Actor;

typedef struct Node Node;

struct Node {
    Node *next;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    Node **link;
};

typedef struct {
    char pad_00[0x2C];
    unsigned int region;
    char pad_30[0x1C];
    unsigned int group;
    char pad_50[0x10];
    unsigned int at_60;
    unsigned int target;
    unsigned char group_slot;
    char pad_69;
    unsigned char target_slot;
} Settings;

typedef struct {
    Actor *owner;
    Settings *settings;
    char pad_08[8];
    float weight;
    char pad_14[4];
} Claim;

struct Actor {
    char pad_00[0x30];
    Vec4 position;
    Model *model;
    unsigned char variant;
    unsigned char state;
    char pad_46[0xE];
    void *settings;
    Node *node;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x10];
    unsigned int attributes;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern unsigned int D_0021BD54;
extern Pool D_00246BF8[];

extern int func_030090(Settings *settings, Actor *actor);
extern int func_181020(Actor *group, Actor *actor, Settings *settings, float first, float second);
extern int func_014AA0(Vec4 *position, float *height, int mode, float range);
extern void func_1B5FC0(Actor *actor, int from, int to);
extern int func_088610(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_09BC40(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ int ResolveOffset(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_0021BD54 + *slot;
    return 1;
}

static __inline__ int ResolveActor(unsigned int *slot)
{
    Actor *actor;

    if (*slot == 0)
        return 0;
    actor = (Actor *)(D_0021BD54 + *slot);
    if (actor->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)actor;
    return 1;
}

static __inline__ unsigned int ClaimSlot(Actor *target, Actor *actor, Settings *settings)
{
    Claim *claims = target->settings;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 8; i++) {
        if (actor == claims[i].owner)
            return i;
    }
    for (j = 0; j < 8; j++) {
        if (claims[j].owner == 0) {
            claims[j].settings = settings;
            claims[j].weight = 1.0f;
            claims[j].owner = actor;
            return j;
        }
    }
    return 0xFF;
}

static __inline__ int IsFar(const Vec4 *low, const Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ unsigned int NodeFlags(const Actor *actor)
{
    const Variant *variant = &actor->model->variants[actor->variant];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (variant->option_0C == 0)
        flags = plain;
    if (variant->option_10 != 0)
        flags |= 0x100;
    if (variant->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void InsertNode(Node *node, Actor *actor, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_088610(&low, &high, actor)) {
        int far = IsFar(&low, &high);

        node->pool = far;
        func_09BC40(&D_00246BF8[far], node, &low, &high, flags);
    }
}

static __inline__ void RegisterNode(Node *node, Actor *actor)
{
    node->kind = 2;
    node->owner = actor;
    node->link = 0;
    node->next = 0;
    InsertNode(node, actor, NodeFlags(actor) | 0x10);
}

int func_1B57F0(Actor *actor)
{
    Settings *settings = actor->settings;

    if (!ResolveOffset(&settings->region))
        return 0;
    if (func_030090(settings, actor) != 1)
        return 0;
    if (!ResolveActor(&settings->group))
        return 0;
    if (!ResolveActor(&settings->at_60))
        return 0;
    if (!ResolveActor(&settings->target))
        settings->target_slot = 0xFF;
    else
        settings->target_slot = ClaimSlot((Actor *)settings->target, actor, settings);
    settings->group_slot = func_181020((Actor *)settings->group, actor, settings, 0.5f, 0.5f);
    if (!func_014AA0(&actor->position, 0, 1, 2.0f))
        return 0;
    actor->attributes = (actor->attributes & 0xFFF0FFFF) | 0x20000;
    func_1B5FC0(actor, 0xFF, actor->state);
    actor->flags |= 0x1000;
    RegisterNode(actor->node, actor);
    return 1;
}
