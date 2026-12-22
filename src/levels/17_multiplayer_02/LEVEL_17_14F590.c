/* RAC5 role
 * Symbol: func_14F590
 * Name: HoverMineActivate
 * Kind: descriptive
 * Subsystem: Actors / Hover mine
 * Confidence: high
 * Behavior: Activation callback of the hover mine class. It clears the
 *   0x68-byte state, raises the object by one unit, initialises the grid node
 *   in the state and files it in region 0 or 1 of D_001CF6F8 according to the
 *   size of its bounds. It then sets two state values to 1.0 and staggers the
 *   object's timer: the shared counter D_001B11C4 is incremented, the timer
 *   becomes 0.5 divided by it, and the counter wraps at 20. It always returns
 *   1.
 * Evidence: The class table names this slot HoverMine::activate. func_074FD0
 *   supplies the bounds and func_086B98 receives the region entry, node,
 *   bounds and flags; the meaning of the single flag bits and of the two state
 *   values is still unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x14F590; one complete USA placement
 */

/* LEVEL_17.REL:0x14F590 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int at0C;
    int at10;
    int at14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char bytes[0x68];
} Region;

typedef struct {
    int link;
    char pad04[0xA];
    unsigned char type;
    unsigned char far;
    Obj *owner;
    int at14;
} Node;

typedef struct {
    char pad00[0x10];
    float at10;
    float at14;
    char pad18[0x1C];
    Node node;
    char pad4C[0x1C];
} State;

struct Obj {
    char pad00[0x30];
    Vec4 pos;
    Model *model;
    unsigned char modelIndex;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
    unsigned int at68;
    char pad6C[4];
    float timer;
    unsigned short at74;
    char pad76;
    unsigned char at77;
};

extern Region D_001CF6F8[];
extern unsigned int D_001B11C4[1];

extern void *memset(void *dst, int value, unsigned int size);
extern int func_074FD0(void *a, void *b, void *c);
extern void func_086B98(Region *region, Node *node, Vec4 *lo, Vec4 *hi, int flags);

static __inline__ int IsFar(Vec4 *lo, Vec4 *hi)
{
    float dx = hi->x - lo->x;
    float dz = hi->z - lo->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InitNode(Node *node, Obj *owner)
{
    node->owner = owner;
    node->type = 2;
    node->at14 = 0;
    node->link = 0;
}

static __inline__ void InsertNode(Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags, int far)
{
    node->far = far;
    func_086B98(&D_001CF6F8[far], node, lo, hi, flags);
}

int func_14F590(Obj *obj)
{
    State *state = obj->state;
    Node *node = &state->node;
    ModelEntry *entry;
    unsigned int flags;
    unsigned int mask;
    Vec4 lo;
    Vec4 hi;

    memset(state, 0, sizeof(*state));
    obj->pos.y += 1.0f;
    InitNode(node, obj);
    entry = &obj->model->entries[obj->modelIndex];
    flags = (obj->flags & 0x1420) | 1 | (entry->at0C != 0 ? 0x80 : 0);
    if (entry->at10 != 0)
        flags |= 0x100;
    if (entry->at14 != 0)
        flags |= 0x200;
    if (obj->model->kind == 1)
        flags |= 0x800;
    if ((obj->flags >> 3) & 1)
        flags |= 0x400;
    mask = flags | 0x1000;
    if (func_074FD0(&lo, &hi, node->owner))
        InsertNode(node, &lo, &hi, mask, IsFar(&lo, &hi));

    obj->at74 = 1;
    state->at10 = state->at14 = 1.0f;
    D_001B11C4[0]++;
    obj->timer = 0.5f / (float)D_001B11C4[0];
    D_001B11C4[0] %= 20;
    obj->at68 = 0xFFFFFFFF;
    obj->at77 = 0x40;
    return 1;
}
