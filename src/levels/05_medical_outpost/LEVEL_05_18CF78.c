/* RAC5 role
 * Symbol: func_18CF78
 * Name: MirrorActivate
 * Kind: descriptive
 * Subsystem: Actors / Mirror
 * Confidence: high
 * Behavior: Prepares a mirror object when its model has data and returns 1,
 *   or returns 0 otherwise. It clears the state byte, gives the model its two
 *   default bounding shapes when they are missing, fills the collision node
 *   with the object and its flags, and stores the node in the small or the
 *   large spatial tree depending on whether the bounds are wider than 8 units.
 *   It marks the object as active, looks up the class entry for the key in
 *   D_001F7908 and sets both opacity bytes to 40.
 * Evidence: The class callback names this body Mirror::activate. func_07F460
 *   returns the bounds of the object, func_092C68 inserts the node with these
 *   bounds, and the class entries are 0x44 bytes with the key at 0x24. The
 *   meaning of the shape kind 5 is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18CF78; one complete USA placement
 */

/* LEVEL_05.REL:0x18CF78 */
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
    union {
        unsigned int flags;
        struct {
            unsigned int low : 3;
            unsigned int collide : 1;
            unsigned int middle : 1;
            unsigned int active : 1;
        } bits;
    } state;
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
extern struct {
    Registry *classes;
} D_001F5E10;
extern ClassBinding D_001F7908[];

extern int func_07F460(Vec4 *, Vec4 *, Object *);
extern void func_092C68(Pool *, Node *, Vec4 *, Vec4 *, unsigned int);

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void SetShape(Shape *shape, const Vec4 *first, const Vec4 *second)
{
    shape->kind = 5;
    Copy(&shape->first, first);
    Copy(&shape->second, second);
}

static inline Class *FindClass(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001F5E10.classes->count; i++) {
        Class *entry = &D_001F5E10.classes->entries[i];

        if (entry->key == key)
            return entry;
    }
    return 0;
}

static inline void AddNode(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags)
{
    func_092C68(pool, node, low, high, flags);
}

int func_18CF78(Object *object)
{
    Vec4 low;
    Vec4 high;
    Node *node;
    ModelEntry *entry;
    unsigned int flags;
    unsigned int i;
    int tree;
    float width;
    float depth;

    object->config->mode = 0;
    if (object->table->entries[object->entry].model->data == 0)
        return 0;
    object->table->entries[object->entry].third = 0;
    if (object->table->entries[object->entry].second == 0) {
        object->table->entries[object->entry].second = &D_0038E498;
        object->table->entries[object->entry].second->type = 1;
        object->table->entries[object->entry].second->shape = &D_0038E470;
        SetShape(&D_0038E470, &D_00211D78, &D_00211D88);
        object->table->entries[object->entry].flags = 0;
    }
    if (object->table->entries[object->entry].first == 0) {
        object->table->entries[object->entry].first = &D_0038E468;
        object->table->entries[object->entry].first->type = 1;
        object->table->entries[object->entry].first->shape = &D_0038E440;
        SetShape(&D_0038E440, &D_00211D98, &D_00211D88);
    }
    node = object->node;
    node->type = 2;
    node->owner = object;
    node->index = 0;
    node->link = 0;
    entry = &object->table->entries[object->entry];
    flags = (object->state.flags & 0x1420) | 1;
    if (entry->first)
        flags |= 0x80;
    if (entry->second)
        flags |= 0x100;
    if (entry->third)
        flags |= 0x200;
    if (object->table->selector == 1)
        flags |= 0x800;
    if (object->state.bits.collide)
        flags |= 0x400;
    if (func_07F460(&low, &high, object)) {
        width = high.x - low.x;
        depth = high.z - low.z;
        if (width > 8.0f || depth > 8.0f)
            tree = 1;
        else
            tree = 0;
        node->tree = tree;
        AddNode(&D_0021B3F8[tree], node, &low, &high, flags);
    }
    object->state.flags |= 0x20;
    for (i = 0; i < 1; i++) {
        D_001F7908[i].entry = FindClass(D_001F7908[i].key);
    }
    object->b_76 = 0x28;
    object->b_77 = 0x28;
    node->flags = 0;
    return 1;
}
