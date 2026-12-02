/* 480 of 516 bytes in USA LEVEL_02, first difference +0x0.
 * Recover the single-ID loop shape from the initializer context.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int a_0C, b_10, c_14;
    char pad_18[8];
    unsigned int id;
    char pad_24[0x10];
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
    char pad_04[0xC];
    int sound;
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
    unsigned char model_index, state, variant;
    char pad_47[0xD];
    Config *config;
    Node *node;
    int level_id;
    char pad_60[4];
    unsigned int flags;
};

extern unsigned int D_0021BD54;
extern unsigned int D_0023C308;
extern int func_028FB8(int);
extern int func_130418(unsigned int);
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

static __inline__ void register_node(Node *node, Vec4 *start, Vec4 *end, unsigned int options)
{
    int far = is_far(start, end);
    node->far = far;
    func_09BC40(&D_00246BF8[far], node, start, end, options);
}

int func_1AB130(Object *object)
{
    Config *config = object->config;
    Node *node = object->node;
    ModelEntry *entry;
    unsigned int flags;
    unsigned int options;
    Vec4 start, end;

    if (!resolve_resource(&config->primary))
        return 0;
    if (func_028FB8(object->level_id))
        return 0;

    object->variant = 0xFF;
    if (D_0023C308 == object->model->entries[object->model_index].id)
        object->variant = 0;
    if (object->variant == 0xFF)
        return 0;

    config->sound = func_130418(0x35A61DB1);
    node->owner = object;
    node->kind = 2;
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
        register_node(node, &start, &end, options);

    return 1;
}
