/* RAC5 role
 * Symbol: func_1811D0
 * Name: ActivateLvl09Platform
 * Kind: descriptive
 * Subsystem: Objects / Lvl09Platform
 * Confidence: high
 * Behavior: Activates a platform. It registers the platform bounds in the
 *   near or far collision pool with flags taken from its model entry, sets its
 *   height to 13 and its state to 1, and turns four stored actor references
 *   and two plain references into pointers. It returns 0 as soon as one
 *   reference is empty or its actor has no model. Otherwise it sets flag 0x10
 *   on the last two actors and returns 1.
 * Evidence: This is the activate callback of the class Lvl09Platform.
 *   func_07E810 yields the bounds and func_091CC8 inserts the node into the
 *   table D_00216E78; references are offsets from D_001F0894. The roles of the
 *   individual references are not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1811D0; one complete USA placement
 */

/* LEVEL_09.REL:0x1811D0 */
typedef struct {
    unsigned char unknown_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    unsigned char unknown_18[0x1C];
} ModelEntry;

typedef struct {
    unsigned char unknown_00[4];
    ModelEntry *entries;
    unsigned char unknown_08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor Actor;

typedef struct {
    int link;
    unsigned char unknown_04[0xA];
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    int backlink;
    int field_18;
} Node;

typedef struct {
    unsigned char unknown_00[0x40];
    Model *model;
} LinkedActor;

typedef struct {
    unsigned int base_offsets[6];
    unsigned int actor_offset;
} Parameters;

struct Actor {
    unsigned char unknown_00[0x30];
    float position[4];
    Model *model;
    unsigned char model_index;
    unsigned char unknown_45;
    unsigned char state;
    unsigned char unknown_47[0xD];
    Parameters *parameters;
    Node *node;
    unsigned char unknown_5C[8];
    unsigned int flags;
    unsigned char unknown_68[8];
    float field_70;
    unsigned char unknown_74[2];
    unsigned char field_76;
};

typedef struct {
    unsigned char unknown_00[0x68];
} Pool;

extern unsigned int D_001F0894;
extern Pool D_00216E78[];
extern int func_07E810(void *, void *, void *);
extern void func_091CC8(Pool *, Node *, float *, float *, unsigned int);

static __inline__ int resolve_actor(unsigned int *slot)
{
    unsigned int offset = *slot;
    LinkedActor *linked;

    if (offset == 0)
        return 0;
    linked = (LinkedActor *)(D_001F0894 + offset);
    if (linked->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)linked;
    return 1;
}

static __inline__ int resolve_offset(unsigned int *slot)
{
    unsigned int offset = *slot;

    if (offset == 0)
        return 0;
    *slot = D_001F0894 + offset;
    return 1;
}

static __inline__ int far_pool(float *first, float *second)
{
    float dx = second[0] - first[0];
    float dz = second[2] - first[2];

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void register_node(Actor *actor, Node *node)
{
    float first[4];
    float second[4];
    ModelEntry *entry;
    unsigned int flags;

    node->owner = actor;
    node->kind = 2;
    node->backlink = 0;
    node->link = 0;
    entry = &actor->model->entries[actor->model_index];
    flags = (actor->flags & 0x1420) | 1;
    if (entry->option_0C != 0)
        flags |= 0x80;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_07E810(first, second, actor)) {
        int far = far_pool(first, second);

        node->pool = far;
        func_091CC8(&D_00216E78[far], node, first, second, flags);
    }
}

int func_1811D0(Actor *actor)
{
    Node *node = actor->node;
    Parameters *p = actor->parameters;

    register_node(actor, node);
    actor->field_76 = 0x28;
    actor->state = 1;
    actor->position[1] = 13.0f;
    if (!resolve_actor(&p->base_offsets[2]))
        return 0;
    if (!resolve_actor(&p->base_offsets[3]))
        return 0;
    if (!resolve_actor(&p->base_offsets[4]))
        return 0;
    if (!resolve_actor(&p->base_offsets[5]))
        return 0;
    if (!resolve_offset(&p->base_offsets[0]))
        return 0;
    if (!resolve_offset(&p->base_offsets[1]))
        return 0;
    ((Actor *)p->base_offsets[4])->flags |= 0x10;
    ((Actor *)p->base_offsets[5])->flags |= 0x10;
    node->field_18 = 0;
    return 1;
}
