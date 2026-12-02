/* USA LEVEL_05.REL:0x17C440. Resolves load-time object references and
 * initializes the object's bounds record before enabling its attached object.
 * Measured pinned at 808 of 824 bytes, with 199 differing words from +0x4.
 * Revisit the inlined fixup results and the persistent flag and record values.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries_04;
    char pad_08[0x37];
    unsigned char select_3F;
} Model;

typedef struct Object Object;

typedef union {
    unsigned int offset;
    Object *object;
} ObjectRef;

typedef struct {
    ObjectRef linked_00;
    unsigned int required_04;
    unsigned int optional_08;
    unsigned int required_0C;
    unsigned int alternate_10[2];
    ObjectRef alternate_18[2];
} Params;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0x0A];
    unsigned char kind_0E;
    unsigned char far_0F;
    Object *owner_10;
    struct Node *prev_14;
    Vec3 position_18;
    char pad_24[0x1C];
    void *resource_40;
    unsigned char pad_44;
    unsigned char enabled_45;
    char pad_46[2];
} Node;

struct Object {
    char pad_00[0x20];
    Vec3 direction_20;
    char pad_2C[4];
    Vec3 position_30;
    char pad_3C[4];
    Model *model_40;
    unsigned char index_44;
    char pad_45[0x0F];
    Params *params_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x0E];
    unsigned char timer_76;
    unsigned char timer_77;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern unsigned char *D_001F5E14;
extern Grid D_0021B3F8[];
extern void *memset(void *, int, unsigned int);
extern int func_07F460(Vec4 *, Vec4 *, Object *);
extern void func_092C68(Grid *, Node *, Vec4 *, Vec4 *, unsigned int);

static __inline__ int Resolve(unsigned int *offset)
{
    if (*offset == 0) {
        return 0;
    }
    *offset = (unsigned int)(D_001F5E14 + *offset);
    return 1;
}

static __inline__ int ResolveObject(ObjectRef *ref)
{
    Object *object;

    if (ref->offset == 0) {
        return 0;
    }
    object = (Object *)(D_001F5E14 + ref->offset);
    if (object->model_40 != 0) {
        ref->object = object;
        return 1;
    }
    ref->object = 0;
    return 0;
}

int func_17C440(Object *object)
{
    Params *params = object->params_54;
    Node *node = object->node_58;
    Object *linked;
    ModelEntry *entry;
    unsigned int base;
    unsigned int flags;
    unsigned int i;
    int has_offset;
    int has_object;
    int far;
    float dx;
    float dz;
    Vec4 start, end;

    if (!Resolve(&params->required_04)) {
        return 0;
    }
    if (!Resolve(&params->required_0C)) {
        return 0;
    }
    Resolve(&params->optional_08);
    ResolveObject(&params->linked_00);
    if (params->linked_00.object == 0) {
        for (i = 0; i < 2; ++i) {
            has_offset = Resolve(&params->alternate_10[i]);
            has_object = ResolveObject(&params->alternate_18[i]);
            if (has_offset) {
                if (!has_object) {
                    return 0;
                }
            } else if (has_object) {
                return 0;
            }
        }
    }

    memset(node, 0, 0x48);
    node->owner_10 = object;
    node->kind_0E = 2;
    node->prev_14 = 0;
    node->next_00 = 0;
    entry = &object->model_40->entries_04[object->index_44];
    base = object->flags_64 & 0x1420;
    flags = entry->flag_0C ? base | 0x81 : base | 1;
    if (entry->flag_10 != 0) {
        flags |= 0x100;
    }
    if (entry->flag_14 != 0) {
        flags |= 0x200;
    }
    if (object->model_40->select_3F == 1) {
        flags |= 0x800;
    }
    if (object->flags_64 & 8) {
        flags |= 0x400;
    }
    if (!func_07F460(&start, &end, object)) {
        return 0;
    }
    dx = end.x - start.x;
    dz = end.z - start.z;
    far = dx > 8.0f || dz > 8.0f;
    node->far_0F = far;
    func_092C68(&D_0021B3F8[far], node, &start, &end, flags);
    node->position_18.x = object->position_30.x + object->direction_20.x;
    node->position_18.y = object->position_30.y + object->direction_20.y;
    node->position_18.z = object->position_30.z + object->direction_20.z;
    linked = params->linked_00.object;
    node->resource_40 = 0;
    node->enabled_45 = linked != 0;
    object->timer_76 = 50;
    object->timer_77 = 50;
    if (linked != 0) {
        object->flags_64 |= 0x20;
        linked->flags_64 |= 0x400;
        linked->position_30.x = object->position_30.x;
        linked->position_30.y = object->position_30.y;
        linked->position_30.z = object->position_30.z;
        linked->position_30.y += 1.3370000123977661f;
    }
    return 1;
}
