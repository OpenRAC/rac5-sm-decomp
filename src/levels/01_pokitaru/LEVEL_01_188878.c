/* RAC5 role
 * Symbol: func_188878
 * Name: ActivateLevel1Boat
 * Kind: descriptive
 * Subsystem: Moby classes / Level01Boat
 * Confidence: high
 * Behavior: Activate callback of the level 1 boat. It clears the ride state,
 *   turns the path and volume offsets into pointers and returns 0 when one is
 *   missing or the path has fewer than two points. It then places the boat on
 *   the first path point, turns it toward the second point, resolves two
 *   linked and up to eight passenger objects, enters the boat's box into the
 *   coarse or the fine collision grid and sets one bit for each listed
 *   passenger object that passes func_019478. It returns 1.
 * Evidence: The function is the activate slot of the Level01Boat class.
 *   Offsets are added to the resource base D_00206D94 and an object without a
 *   model is dropped; D_00217E88 is the up vector of the cross products, and
 *   func_081D90 and func_095570 place the node in one of the two grids at
 *   D_0022F6F8. That the eight objects are passengers is inferred from their
 *   count and the bit mask.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x188878; one complete USA placement
 */

/* LEVEL_01.REL:0x188878 */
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
    int w00;
    Vec4 *points;
    char pad_08[0x0C];
    unsigned short count;
} Path;

typedef struct {
    int passengers[8];
    int path;
    int optional;
    int linked[2];
    int volume;
    unsigned char first_count;
    unsigned char second_count;
} Params;

typedef struct {
    int next;
    char pad_04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    int link;
    Vec3 target;
    Vec3 velocity;
    Vec3 rotation;
    int w3C;
    int w40;
    int w44;
    int w48;
    unsigned char mode;
    unsigned char b4D;
    unsigned char usable;
    unsigned char b4F;
    unsigned char b50;
    signed char current;
} Node;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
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

extern int D_00206D94;
extern Vec3 D_00217E88;
extern Grid D_0022F6F8[];
extern float sqrtf(float x);
extern int func_019478(Object *object);
extern int func_081D90(Vec4 *, Vec4 *, Object *);
extern void func_095570(Grid *, Node *, Vec4 *, Vec4 *, unsigned int);

static __inline__ int Resolve(int *offset)
{
    if (*offset == 0) {
        return 0;
    }
    *offset = D_00206D94 + *offset;
    return 1;
}

static __inline__ int ResolveObject(int *offset)
{
    int address;

    if (*offset == 0) {
        return 0;
    }
    address = D_00206D94 + *offset;
    if (((Object *)address)->model == 0) {
        *offset = 0;
        return 0;
    }
    *offset = address;
    return 1;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = Sqrt(square);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Clear(Vec3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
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

    if (func_081D90(&low, &high, node->owner) != 0) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_095570(&D_0022F6F8[far], node, &low, &high, flags);
    }
}

int func_188878(Object *object)
{
    Params *params = object->params;
    Node *node = object->node;
    Path *path;
    unsigned int i;
    unsigned char count;
    unsigned char slot;

    Clear(&node->velocity);
    Clear(&node->rotation);
    node->mode = 2;
    node->current = -1;
    node->w3C = 0;
    node->w40 = 0;
    node->w44 = 0;
    node->b4D = 0;
    node->usable = 0;
    node->b4F = 0;
    node->b50 = 0;
    node->w48 = 0;
    if (!Resolve(&params->path)) {
        return 0;
    }
    path = (Path *)params->path;
    if (path->count < 2) {
        return 0;
    }
    if (!Resolve(&params->volume)) {
        return 0;
    }
    Copy(&object->position, &path->points[0]);
    Sub(&object->forward, &path->points[1], &path->points[0]);
    Copy((Vec4 *)&node->target, &path->points[1]);
    Normalize(&object->forward);
    Cross(&object->right, &D_00217E88, (Vec3 *)&object->forward);
    object->right.w = 0.0f;
    Normalize(&object->right);
    Cross(&object->up, (Vec3 *)&object->forward, (Vec3 *)&object->right);
    object->up.w = 0.0f;
    Resolve(&params->optional);
    for (i = 0; i < 2; i++) {
        ResolveObject(&params->linked[i]);
    }
    InitNode(node, object, 2);
    AddNode(node, NodeFlags(object));
    for (i = 0; i < 8; i++) {
        ResolveObject(&params->passengers[i]);
    }
    count = params->first_count + params->second_count;
    for (slot = 0; slot < count; slot++) {
        Object *passenger = (Object *)params->passengers[slot];

        if (passenger != 0 && func_019478(passenger) != 0) {
            node->usable |= 1 << slot;
        }
    }
    return 1;
}
