/* USA LEVEL_05 0x18CF78, pinned / gnu-ee-trial, -O2 -G0.
 * 884/948 linked bytes, 236 differing words from the entry frame.
 * Recover the one-record registry lookup and original attachment accessor. */

typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int kind;
    Vec4 second;
    Vec4 first;
} Shape;

typedef struct {
    unsigned char type;
    Shape *shape;
} Attachment;

typedef struct {
    unsigned char pad_00[0x1C];
    void *data;
} Model;

typedef struct {
    unsigned char pad_00[4];
    Model *model;
    unsigned char pad_08[4];
    Attachment *first;
    Attachment *second;
    void *third;
    unsigned char pad_18[0x10];
    unsigned int flags;
    unsigned char pad_2C[8];
} ModelEntry;

typedef struct {
    unsigned char pad_00[4];
    ModelEntry *entries;
    unsigned char pad_08[0x37];
    unsigned char selector;
} ModelTable;

typedef struct {
    unsigned char pad_00[4];
    unsigned char mode;
} Config;

typedef struct {
    int link;
    unsigned char pad_04[0xA];
    unsigned char type;
    unsigned char tree;
    Object *owner;
    int index;
    unsigned int flags;
} Node;

struct Object {
    unsigned char pad_00[0x40];
    ModelTable *table;
    unsigned char entry;
    unsigned char pad_45[0xF];
    Config *config;
    Node *node;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned char pad_68[0xE];
    unsigned char b_76;
    unsigned char b_77;
};

typedef struct {
    unsigned char storage[0x68];
} Pool;

typedef struct {
    unsigned char pad_00[0x24];
    unsigned int key;
    unsigned char pad_28[0x1C];
} Class;

typedef struct {
    unsigned char pad_00[0x34];
    Class *entries;
    unsigned int count;
} Registry;

typedef struct {
    unsigned int key;
    Class *entry;
} ClassBinding;

extern Attachment D_0038E468;
extern Attachment D_0038E498;
extern Shape D_0038E440;
extern Shape D_0038E470;
extern const Vec4 D_00211D78;
extern const Vec4 D_00211D88;
extern const Vec4 D_00211D98;
extern Pool D_0021B3F8[];
extern Registry *D_001F5E10;
extern ClassBinding D_001F7908;

extern int func_07F460(Vec4 *, Vec4 *, Object *);
extern void func_092C68(Pool *, Node *, Vec4 *, Vec4 *, unsigned int);

static __inline__ void SetAttachment(Attachment *attachment, Shape *shape, const Vec4 *first)
{
    attachment->type = 1;
    attachment->shape = shape;
    shape->kind = 5;
    shape->first.x = first->x;
    shape->first.y = first->y;
    shape->first.z = first->z;
    shape->first.w = first->w;
    shape->second.x = D_00211D88.x;
    shape->second.y = D_00211D88.y;
    shape->second.z = D_00211D88.z;
    shape->second.w = D_00211D88.w;
}

int func_18CF78(Object *object)
{
    Node *node;
    unsigned int flags;
    Vec4 low;
    Vec4 high;
    Class *match;
    Registry *registry;
    unsigned int i;

    object->config->mode = 0;
    if (!object->table->entries[object->entry].model->data)
        return 0;
    object->table->entries[object->entry].third = 0;
    if (!object->table->entries[object->entry].second) {
        object->table->entries[object->entry].second = &D_0038E498;
        SetAttachment(object->table->entries[object->entry].second, &D_0038E470, &D_00211D78);
        object->table->entries[object->entry].flags = 0;
    }
    if (!object->table->entries[object->entry].first) {
        object->table->entries[object->entry].first = &D_0038E468;
        SetAttachment(object->table->entries[object->entry].first, &D_0038E440, &D_00211D98);
    }
    node = object->node;
    node->type = 2;
    node->owner = object;
    node->index = 0;
    node->link = 0;
    flags = (object->flags & 0x1420) | 1;
    if (object->table->entries[object->entry].first)
        flags |= 0x80;
    if (object->table->entries[object->entry].second)
        flags |= 0x100;
    if (object->table->entries[object->entry].third)
        flags |= 0x200;
    if (object->table->selector == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    if (func_07F460(&low, &high, object)) {
        int tree = high.x - low.x > 8.0f || high.z - low.z > 8.0f;
        node->tree = tree;
        func_092C68(&D_0021B3F8[tree], node, &low, &high, flags);
    }
    object->flags |= 0x20;
    registry = D_001F5E10;
    match = 0;
    for (i = 0; i < registry->count; i++) {
        if (registry->entries[i].key == D_001F7908.key) {
            match = &registry->entries[i];
            break;
        }
    }
    D_001F7908.entry = match;
    object->b_77 = 0x28;
    object->b_76 = 0x28;
    node->flags = 0;
    return 1;
}
