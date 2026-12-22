/* RAC5 role
 * Symbol: func_18B790
 * Name: ActivateCollapsingPlatform
 * Kind: descriptive
 * Subsystem: Collapsing platform / Activation
 * Confidence: high
 * Behavior: Activation of a Level10CollapsingPlatform. Turns six stored
 *   offsets and one actor reference into addresses, looks up the ground record
 *   under the platform position, clears its state and registers its collision
 *   node with a pool chosen by the size of its bounds. Returns 1, or 0 when a
 *   reference is empty, the actor has no model or no ground record is found.
 * Evidence: The class callback table names
 *   Level10CollapsingPlatform::activate; D_0020F9F4 is the base added to every
 *   stored reference and func_0823F0 fills the two bounds corners. The meaning
 *   of the six data references is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x18B790; one complete USA placement
 */

/* LEVEL_10.REL:0x18B790 */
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

extern unsigned int D_0020F9F4;
typedef struct {
    char unknown_00[0x68];
} Pool;

extern Pool D_00238AF8[];
extern int func_10F818(float *, float *);
extern int func_0823F0(void *, void *, void *);
extern void func_0958E0(Pool *, void *, float *, float *, unsigned int);

static __inline__ int check_actor(unsigned int *slot)
{
    unsigned int offset = *slot;
    LinkedActor *linked;

    if (offset == 0)
        return 0;
    linked = (LinkedActor *)(D_0020F9F4 + offset);
    if (linked->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)linked;
    return 1;
}

static __inline__ int check_offset(unsigned int *slot)
{
    unsigned int offset = *slot;

    if (offset == 0)
        return 0;
    *slot = D_0020F9F4 + offset;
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
    if (func_0823F0(first, second, actor)) {
        int far = far_pool(first, second);

        node->pool = far;
        func_0958E0(&D_00238AF8[far], node, first, second, flags);
    }
}

int func_18B790(Actor *actor)
{
    Parameters *p = actor->parameters;

    if (!check_offset(&p->base_offsets[0]))
        return 0;
    if (!check_offset(&p->base_offsets[1]))
        return 0;
    if (!check_offset(&p->base_offsets[2]))
        return 0;
    if (!check_offset(&p->base_offsets[3]))
        return 0;
    if (!check_offset(&p->base_offsets[4]))
        return 0;
    if (!check_offset(&p->base_offsets[5]))
        return 0;
    if (!check_actor(&p->actor_offset))
        return 0;
    if (func_10F818(actor->position, &actor->field_70) == -1)
        return 0;
    actor->state = 0;
    register_node(actor, actor->node);
    return 1;
}
