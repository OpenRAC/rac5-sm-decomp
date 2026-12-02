/* 728 of 784 bytes in USA LEVEL_02, with the first difference at +0x0.
 * Revisit the slot lookup and the lifetime of the scan position.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;
typedef struct Node Node;

typedef struct {
    char pad_00[0xC];
    int a_0c, b_10, c_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char category;
} Model;

struct Node {
    Node *next;
    char pad_04[0xB];
    unsigned char far;
    Object *owner;
    Node *previous;
};

typedef struct {
    Object *object;
    char pad_04[0xC];
} ObjectEntry;

typedef struct {
    char pad_00[0x54];
    ObjectEntry *entries;
} ObjectSet;

typedef struct {
    char pad_00[0x2C];
    void *region;
    char pad_30[0x1C];
    char *reaction;
    char pad_50[0x10];
    ObjectSet *objects;
    char pad_64[4];
    unsigned char reaction_index;
} Settings;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    Node *node;
    char pad_5c[8];
    unsigned int flags;
    char pad_68[8];
    float time;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_00246BF8[];
extern char D_0023D938[];
extern int func_08B060(void *, const Vec4 *);
extern int func_180D98(char *, unsigned int, char *);
extern void func_1B5FC0(Object *, unsigned char, unsigned char);
extern int func_088610(void *, void *, void *);
extern void func_09BC40(Pool *, Node *, Vec4 *, Vec4 *, unsigned int);

static __inline__ int has_near_object(Object *object, Settings *settings)
{
    ObjectSet *set = settings->objects;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        Object *other = set->entries[i].object;
        if (other != 0 && (other->flags & 0x20) == 0) {
            Vec4 position;

            position.x = other->position.x;
            position.y = other->position.y;
            position.z = other->position.z;
            position.w = other->position.w;
            if (func_08B060(settings->region, &position)) {
                float dx = object->position.x - position.x;
                float dz = object->position.z - position.z;
                if (dx * dx + dz * dz <= 625.0f)
                    return 1;
            }
        }
    }
    return 0;
}

static __inline__ unsigned int node_flags(const Object *object)
{
    const ModelEntry *entry = &object->model->entries[object->model_index];
    unsigned int flags = object->flags;
    unsigned int options = (flags & 0x1420) | 1;

    if (entry->a_0c)
        options |= 0x80;
    if (entry->b_10)
        options |= 0x100;
    if (entry->c_14)
        options |= 0x200;
    if (object->model->category == 1)
        options |= 0x800;
    if (flags & 8)
        options |= 0x400;
    return options | 0x10;
}

static __inline__ void unlink_node(Node *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

void func_1B6B48(Object *object)
{
    Settings *settings = object->settings;
    Vec4 start, end;
    Node *node;
    unsigned int flags;

    object->time -= 1.0f;
    if (has_near_object(object, settings))
        func_1B5FC0(object, object->state, 4);
    else if (object->time <= 0.0f)
        func_1B5FC0(object, object->state, 1);
    else if (func_180D98(settings->reaction, settings->reaction_index, D_0023D938))
        func_1B5FC0(object, object->state, 1);

    flags = node_flags(object);
    node = object->node;
    if (func_088610(&start, &end, node->owner)) {
        int far = end.x - start.x > 8.0f || end.z - start.z > 8.0f;
        unlink_node(node);
        node->far = far;
        func_09BC40(&D_00246BF8[far], node, &start, &end, flags);
    } else {
        unlink_node(node);
    }
}
