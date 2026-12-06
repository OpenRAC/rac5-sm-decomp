/* Initialize the Rykan column and register its active proxy. */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int a_0C, b_10, c_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char category;
} Model;

typedef struct {
    char pad_00[0x40];
    void *model;
} Resource;

typedef struct {
    unsigned int primary;
    float height;
    char pad_08[4];
    float initial_y;
    char pad_10[0x14];
    unsigned int secondary;
} Config;

typedef struct Object Object;

typedef struct {
    void *next;
    char pad_04[10];
    unsigned char kind, far;
    Object *owner;
    void *previous;
} Node;

typedef struct {
    char pad_00[0x68];
} Pool;

struct Object {
    char pad_00[0x34];
    float y;
    char pad_38[8];
    Model *model;
    unsigned char model_index, state;
    char pad_46[0xE];
    Config *config;
    Node *node;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xE];
    unsigned char field_76, field_77;
};

extern unsigned int D_0021BD54;
extern Pool D_00246BF8[];
extern int func_088610(void *, void *, void *);
extern void func_09BC40(Pool *, Node *, Vec4 *, Vec4 *, unsigned int);

static __inline__ int resolve_resource(unsigned int *slot)
{
    unsigned int offset = *slot;
    Resource *resource;

    if (offset == 0)
        return 0;
    resource = (Resource *)(D_0021BD54 + offset);
    if (resource->model == 0) {
        *slot = 0;
        return 0;
    }

    *slot = (unsigned int)resource;
    return 1;
}

static __inline__ int is_far(Vec4 *start, Vec4 *end)
{
    float dx = end->x - start->x;
    float dz = end->z - start->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void register_node(Node *node, Vec4 *start, Vec4 *end, unsigned int options, int far)
{
    node->far = far;
    func_09BC40(&D_00246BF8[far], node, start, end, options);
}

int func_1A0928(Object *object)
{
    Config *config = object->config;
    Node *node = object->node;
    ModelEntry *entry;
    unsigned int flags;
    unsigned int options;
    Vec4 start, end;

    if (!resolve_resource(&config->primary))
        return 0;
    if (config->height > 3.0f)
        return 0;
    resolve_resource(&config->secondary);

    config->initial_y = object->y;
    object->state = 0;
    node->kind = 2;
    node->owner = object;
    node->previous = 0;
    node->next = 0;

    entry = &object->model->entries[object->model_index];
    flags = object->flags;
    options = (flags & 0x1420) | 1;
    if (entry->a_0C)
        options |= 0x80;
    if (entry->b_10)
        options |= 0x100;
    if (entry->c_14)
        options |= 0x200;
    if (object->model->category == 1)
        options |= 0x800;
    if ((flags >> 3) & 1)
        options |= 0x400;

    if (func_088610(&start, &end, object))
        register_node(node, &start, &end, options, is_far(&start, &end));

    object->field_77 = object->field_76 = 0x10;
    return 1;
}
