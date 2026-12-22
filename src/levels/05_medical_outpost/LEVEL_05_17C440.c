/* RAC5 role
 * Symbol: func_17C440
 * Name: ActivateBoat
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl05Boat
 * Confidence: high
 * Behavior: Activate callback of the boat. It turns the offsets stored in
 *   its parameters into pointers and returns 0 when a required one is missing,
 *   or when only one half of a point and object pair is present. It then
 *   clears the boat's grid node, enters the boat's bounding box into the
 *   coarse or the fine collision grid, and, when an object is attached, raises
 *   that object 1.337 above the boat and sets a flag on both. It returns 1.
 * Evidence: The function is the activate slot of the Lvl05Boat class.
 *   Offsets are added to the resource base D_001F5E14; func_07F460 gives the
 *   bounding box, and func_092C68 inserts the node into one of the two grids
 *   at D_0021B3F8. The meaning of the two timers set to 50 is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17C440; one complete USA placement
 */

/* LEVEL_05.REL:0x17C440 */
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
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    int linked;
    int path;
    int optional;
    int bounds;
    int points[2];
    int objects[2];
} Params;

typedef struct {
    int next;
    char pad_04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    int link;
    Vec3 position;
    char pad_24[0x1C];
    int w40;
    char pad_44;
    unsigned char enabled;
    char pad_46[2];
} Node;

struct Object {
    char pad_00[0x20];
    Vec3 axis;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    unsigned char index;
    char pad_45[0x0F];
    Params *params;
    Node *node;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x0E];
    unsigned char timer_76;
    unsigned char timer_77;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern int D_001F5E14;
extern Grid D_0021B3F8[];
extern void *memset(void *, int, unsigned int);
extern int func_07F460(Vec4 *, Vec4 *, Object *);
extern void func_092C68(Grid *, Node *, Vec4 *, Vec4 *, unsigned int);

static __inline__ int Resolve(int *offset)
{
    if (*offset == 0) {
        return 0;
    }
    *offset = D_001F5E14 + *offset;
    return 1;
}

static __inline__ int ResolveObject(int *offset)
{
    int address;

    if (*offset == 0) {
        return 0;
    }
    address = D_001F5E14 + *offset;
    if (((Object *)address)->model == 0) {
        *offset = 0;
        return 0;
    }
    *offset = address;
    return 1;
}

static __inline__ void InitNode(Node *node, Object *owner, int kind)
{
    node->owner = owner;
    node->kind = kind;
    node->link = 0;
    node->next = 0;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;

    if (entry->flag_0C != 0) {
        flags = base | 0x81;
    }
    if (entry->flag_10 != 0) {
        flags |= 0x100;
    }
    if (entry->flag_14 != 0) {
        flags |= 0x200;
    }
    if (object->model->kind == 1) {
        flags |= 0x800;
    }
    if ((object->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, node->owner) != 0) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_092C68(&D_0021B3F8[far], node, &low, &high, flags);
    }
}

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int func_17C440(Object *object)
{
    Params *params = object->params;
    Node *node = object->node;
    Object *linked;
    unsigned int i;

    if (!Resolve(&params->path)) {
        return 0;
    }
    if (!Resolve(&params->bounds)) {
        return 0;
    }
    Resolve(&params->optional);
    ResolveObject(&params->linked);
    if (params->linked == 0) {
        for (i = 0; i < 2; i++) {
            int has_point = Resolve(&params->points[i]) != 0;
            int has_object = ResolveObject(&params->objects[i]) != 0;

            if (has_point && !has_object) {
                return 0;
            }
            if (has_object && !has_point) {
                return 0;
            }
        }
    }
    memset(node, 0, 0x48);
    InitNode(node, object, 2);
    AddNode(node, NodeFlags(object));
    Add(&node->position, &object->position, &object->axis);
    linked = (Object *)params->linked;
    node->w40 = 0;
    node->enabled = linked != 0;
    object->timer_77 = 50;
    object->timer_76 = 50;
    if (linked != 0) {
        object->flags |= 0x20;
        linked->flags |= 0x400;
        Copy(&linked->position, &object->position);
        linked->position.y += 1.337f;
    }
    return 1;
}
