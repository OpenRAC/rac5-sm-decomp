/* 672 of 676 bytes in USA LEVEL_02, first difference +0x0.
 * Revisit the in-place matrix operation and branch-specific local lifetimes.
 */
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
    char pad_04[8];
    float initial_y;
    unsigned int secondary;
    float scale;
    unsigned int color;
    char pad_1C;
    unsigned char upright;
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
    Vec4 x_axis, y_axis, z_axis, position;
    Model *model;
    unsigned char model_index, state;
    char pad_46[0xE];
    Config *config;
    Node *node;
    char pad_5C[8];
    unsigned int flags;
    unsigned int color;
    char pad_6C[0xA];
    unsigned char field_76, field_77;
};

extern unsigned int D_0021BD54;
extern Vec4 D_0022CE08;
extern void func_12BD50(float *out, float *matrix, float *rotation);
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

int func_19EF40(Object *object)
{
    Config *config = object->config;
    Node *node = object->node;
    ModelEntry *entry;
    unsigned int flags;
    unsigned int options;
    Vec4 start, end;

    object->state = 0;
    if (!resolve_resource(&config->primary))
        return 0;
    resolve_resource(&config->secondary);
    object->field_77 = object->field_76 = 0x20;

    config->upright = object->z_axis.x * D_0022CE08.x
                    + object->z_axis.y * D_0022CE08.y
                    + object->z_axis.z * D_0022CE08.z > 0.9f;
    config->initial_y = object->position.y;
    object->flags |= 0x40;
    if (!config->upright) {
        float scale = 1.75f;
        float rotation[3][3] = {
            { scale, 0.0f, 0.0f },
            { 0.0f, scale, 0.0f },
            { 0.0f, 0.0f, scale }
        };
        func_12BD50(&object->x_axis.x, &object->x_axis.x, &rotation[0][0]);
        config->color = object->color = 0xFF3535FF;
        config->scale = scale;
        return 1;
    }

    config->color = object->color = 0xFF0000FF;
    config->scale = 1.0f;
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
