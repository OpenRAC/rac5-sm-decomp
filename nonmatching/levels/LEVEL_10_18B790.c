/* USA LEVEL_10:18B790, measured with pinned.
 * Linked 668/656 bytes; 166 differing words at fixed offsets, first word at +0x4.
 * Reopen with a source form that recovers the option-word and temporary-vector lifetimes.
 */

/* USA LEVEL_10.REL:0x18B790. Level10CollapsingPlatform initialization callback. */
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
extern char D_00238AF8[];
extern int func_10F818(float *, float *);
extern int func_0823F0(void *, void *, void *);
extern void func_0958E0(void *, void *, float *, float *, unsigned int);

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

static __inline__ unsigned int node_options(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int flags = base | 1;

    if (entry->option_0C != 0)
        flags = base | 0x81;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int far_pool(float *first, float *second)
{
    float dx = second[0] - first[0];
    float dz = second[2] - first[2];

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

int func_18B790(Actor *actor)
{
    Parameters *p = actor->parameters;
    Node *node;
    float first[4], second[4];
    unsigned int flags;
    int far;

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

    node = actor->node;
    actor->state = 0;
    node->kind = 2;
    node->owner = actor;
    node->backlink = 0;
    node->link = 0;
    flags = node_options(actor);
    if (func_0823F0(first, second, actor)) {
        far = far_pool(first, second);
        node->pool = far;
        func_0958E0(D_00238AF8 + 0x68 * far, node, first, second, flags);
    }
    return 1;
}
