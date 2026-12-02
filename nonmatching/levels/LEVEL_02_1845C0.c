/* 460 of 472 bytes at three USA placements, first difference +0x10.
 * Revisit the axis conversion and bounds-vector lifetimes.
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
    Vec4 x_axis;
    Vec4 y_axis;
    Vec4 z_axis;
    Vec4 position;
    Model *model;
    unsigned char model_index;
    char pad_45[3];
    float *pose;
    char pad_4C[0xC];
    Node *node;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float parameter;
    unsigned short effect;
    char pad_76;
    unsigned char field_77;
};

extern Pool D_00246BF8[];
extern unsigned short D_0021C944;
extern float D_0023FB48;
extern void func_083428(Object *, float, unsigned int);
extern int func_088610(void *, void *, void *);
extern void func_09BC40(Pool *, Node *, Vec4 *, Vec4 *, unsigned int);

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

int func_1845C0(Object *object)
{
    Node *node;
    Vec4 *axis = &object->z_axis;
    Vec4 saved;
    Vec4 start, end;
    ModelEntry *entry;
    unsigned int flags, options, masked;

    object->field_77 = 40;
    node = object->node;
    saved.x = axis->x;
    saved.y = axis->y;
    saved.z = axis->z;
    axis->x = -object->x_axis.x;
    axis->y = -object->x_axis.y;
    axis->z = -object->x_axis.z;
    object->x_axis.x = saved.x;
    object->x_axis.y = saved.y;
    object->x_axis.z = saved.z;
    func_083428(object, 0.0f, 0);

    object->pose[2] = 0.5f;
    object->flags |= 0x400;
    node->kind = 2;
    node->owner = object;
    node->previous = 0;
    node->next = 0;

    entry = &object->model->entries[object->model_index];
    flags = object->flags;
    masked = flags & 0x1420;
    options = masked | 0x81;
    if (entry->a_0C == 0)
        options = masked | 1;
    if (entry->b_10)
        options |= 0x100;
    if (entry->c_14)
        options |= 0x200;
    if (object->model->category == 1)
        options |= 0x800;
    if ((flags >> 3) & 1)
        options |= 0x400;
    options |= 0x10;

    if (func_088610(&start, &end, object))
        register_node(node, &start, &end, options);

    object->effect = D_0021C944;
    object->parameter = D_0023FB48;
    return 1;
}
