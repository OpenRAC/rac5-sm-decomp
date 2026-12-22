/* RAC5 role
 * Symbol: func_19EE68
 * Name: ActivateTinyCar
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl07TinyCar
 * Confidence: high
 * Behavior: Activate callback of the tiny car. It turns seven offsets stored
 *   in its parameters into pointers and returns 0 when one of them is missing.
 *   It then flags the linked object, disables the two target objects when
 *   D_0020A46C is set, clears the car's node, copies position and rotation
 *   into it, enters the car's box into the coarse or the fine collision grid,
 *   sets up two emitters from constant tables, starts mode 1 or 2 and returns
 *   1.
 * Evidence: The function is the activate slot of the Lvl07TinyCar class.
 *   Offsets are added to the resource base D_0021B094; func_083F28 gives the
 *   bounding box and func_0973F8 inserts the node into one of the two grids at
 *   D_00244FF8; func_0EB7D8 fills one emitter record. The meaning of the
 *   entries 0x8A and 0x8B passed to func_0277E0 is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19EE68; one complete USA placement
 */

/* LEVEL_07.REL:0x19EE68 */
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
    int path;
    int area;
    int linked;
    int second_linked;
    int checkpoint;
    int targets[2];
} Params;

typedef struct {
    float values[6];
    char pad_18[4];
} Emitter;

typedef struct {
    int next;
    char pad_04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    int link;
    char pad_18[0x0C];
    Vec3 position;
    Vec3 rotation;
    char pad_3C[0x10];
    Emitter emitters[2];
    char pad_84[4];
    unsigned char started;
    char pad_89[3];
} Node;

struct Object {
    char pad_00[0x20];
    Vec3 position;
    char pad_2C[4];
    Vec3 rotation;
    char pad_3C[4];
    Model *model;
    unsigned char index;
    unsigned char state;
    char pad_46[0x0E];
    Params *params;
    Node *node;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern int D_0021B094;
extern unsigned char D_0020A46C;
extern Grid D_00244FF8[];
extern float D_00239E90[2];
extern float D_00239E98[2];
extern float D_00239EA0[2];
extern float D_00239EA8[2];
extern void *memset(void *, int, unsigned int);
extern void func_0277E0(int index, unsigned char set, unsigned char clear);
extern int func_083F28(Vec4 *, Vec4 *, Object *);
extern void func_0973F8(Grid *, Node *, Vec4 *, Vec4 *, unsigned int);
extern void func_0EB7D8(Emitter *emitter, float a, float b, float c, float d);
extern void func_19FBE8(Object *object, int mode);

static __inline__ int Resolve(int *offset)
{
    if (*offset == 0) {
        return 0;
    }
    *offset = D_0021B094 + *offset;
    return 1;
}

static __inline__ int ResolveObject(int *offset)
{
    int address;

    if (*offset == 0) {
        return 0;
    }
    address = D_0021B094 + *offset;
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

    if (func_083F28(&low, &high, node->owner) != 0) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_0973F8(&D_00244FF8[far], node, &low, &high, flags);
    }
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int func_19EE68(Object *object)
{
    Params *params = object->params;
    Node *node = object->node;
    int mode;
    int i;

    if (!Resolve(&params->path)) {
        return 0;
    }
    if (!Resolve(&params->area)) {
        return 0;
    }
    if (!ResolveObject(&params->linked)) {
        return 0;
    }
    if (!ResolveObject(&params->second_linked)) {
        return 0;
    }
    if (!Resolve(&params->checkpoint)) {
        return 0;
    }
    if (!ResolveObject(&params->targets[0])) {
        return 0;
    }
    if (!ResolveObject(&params->targets[1])) {
        return 0;
    }
    ((Object *)params->linked)->flags |= 0x10;
    object->flags |= 0x1000;
    mode = 2;
    if (D_0020A46C != 0) {
        ((Object *)params->targets[0])->state = 0;
        ((Object *)params->targets[0])->flags |= 0x20;
        func_0277E0(0x8A, 0, 0xFF);
        ((Object *)params->targets[1])->state = 0;
        ((Object *)params->targets[1])->flags |= 0x20;
        func_0277E0(0x8B, 0, 0xFF);
    } else if (node->started == 0) {
        object->flags = (int)object->flags & ~0x1000;
        mode = 1;
    }
    memset(node, 0, 0x8C);
    Copy(&node->position, &object->position);
    Copy(&node->rotation, &object->rotation);
    InitNode(node, object, 2);
    AddNode(node, NodeFlags(object));
    for (i = 0; i < 2; i++) {
        func_0EB7D8(&node->emitters[i], D_00239E90[i], D_00239E98[i], D_00239EA0[i], D_00239EA8[i]);
    }
    func_19FBE8(object, mode);
    return 1;
}
