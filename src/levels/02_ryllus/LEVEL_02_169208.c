/* RAC5 role
 * Symbol: func_169208
 * Name: ActivateGroupMember
 * Kind: descriptive
 * Subsystem: Objects / Group behavior
 * Confidence: medium
 * Behavior: Does nothing unless the object is in state 0. Otherwise it
 *   claims a free entry for the object in a table of eight slots and in a
 *   table of cells 1 to 6 that belong to two other objects, or keeps the entry
 *   it already has, and stores both numbers, 255 meaning none. It then resets
 *   the state, the stored velocity and four motion values, starts action 6,
 *   registers the bounds in the small or large collision pool if this was not
 *   done yet, and sets the bit of the object in one shared byte. The second
 *   argument is not read.
 * Evidence: Both tables hold the object as owner in their first word.
 *   func_1698B8 changes the state, func_088610 and func_09BC40 compute and
 *   register the bounds, and func_027C68 sets bits in a byte of a global
 *   table. The class of the object and the meaning of the four motion values
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x169208; one complete USA placement
 */

/* LEVEL_02.REL:0x169208 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Actor Actor;

typedef struct Motion {
    char pad00[0x10];
    int w10;
    int w14;
    char pad18[8];
    int w20;
    int w24;
} Motion;

typedef struct Slot {
    Actor *owner;
    Motion *motion;
    int w08;
    int w0C;
    float w10;
    float w14;
    int w18;
} Slot;

typedef struct Cell {
    Actor *owner;
    int w04;
    int w08;
    unsigned char used;
    char pad0D[3];
} Cell;

typedef struct CellTable {
    Cell cells[7];
} CellTable;

typedef struct SlotHolder {
    char pad00[0x54];
    Slot *slots;
} SlotHolder;

typedef struct CellHolder {
    char pad00[0x54];
    CellTable *table;
} CellHolder;

typedef struct Params {
    char pad00[0x10];
    SlotHolder *slots;
    char pad14[4];
    CellHolder *cells;
    char pad1C[4];
    Motion motion;
    char pad48[4];
    unsigned char b4C;
    char pad4D[0x58 - 0x4D];
    unsigned char slot;
    char pad59;
    unsigned char cell;
    unsigned char b5B;
    unsigned char b5C;
    unsigned char b5D;
    unsigned char number;
} Params;

typedef struct Node {
    int link;
    char pad04[0xA];
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    int backlink;
} Node;

typedef struct Runtime {
    int w00;
    Node node;
    char pad1C[0x38 - 0x1C];
    Vec3 velocity;
} Runtime;

typedef struct ModelEntry {
    char pad00[0xC];
    int solid;
    int mask1;
    int mask2;
    char pad18[0x34 - 0x18];
} ModelEntry;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

struct Actor {
    char pad00[0x40];
    Model *model;
    unsigned char modelIndex;
    unsigned char state;
    char pad46[0x54 - 0x46];
    Params *params;
    Runtime *runtime;
    char pad5C[8];
    int flags;
    char pad68[8];
    int w70;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern Vec3 D_0022CDF8;
extern Pool D_00246BF8[];

extern void func_16B840(Actor *actor, int a, int b);
extern void func_1698B8(Actor *actor, int a, int b);
extern int func_088610(float *lo, float *hi, Actor *actor);
extern void func_09BC40(Pool *pool, Node *node, float *lo, float *hi, unsigned int flags);
extern void func_027C68(int a, int b, int c);

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline unsigned int ClaimSlot(SlotHolder *holder, Actor *actor, Motion *motion, float time)
{
    Slot *slots = holder->slots;
    unsigned int i;
    unsigned int k;

    for (i = 0; i < 8; i++) {
        if (slots[i].owner == actor)
            return i;
    }
    for (k = 0; k < 8; k++) {
        if (slots[k].owner == 0) {
            slots[k].owner = actor;
            slots[k].motion = motion;
            slots[k].w10 = time;
            slots[k].w14 = time;
            actor->flags |= 0x10;
            return k;
        }
    }
    return 0xFF;
}

static inline unsigned char ClaimCell(CellHolder *holder, Actor *actor)
{
    CellTable *table = holder->table;

    unsigned char i;

    for (i = 1; i < 7; i++) {
        if (table->cells[i].owner == actor)
            return i;
    }
    for (i = 1; i < 7; i++) {
        if (table->cells[i].owner == 0) {
            table->cells[i].owner = actor;
            table->cells[i].used = 0;
            return i;
        }
    }
    return 0xFF;
}

static inline void ResetMotion(Motion *motion)
{
    motion->w20 = 0;
    motion->w24 = 0;
    motion->w10 = 0;
    motion->w14 = 0;
}

static inline int IsLarge(float *lo, float *hi)
{
    float dx = hi[0] - lo[0];
    float dz = hi[2] - lo[2];

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->modelIndex];
    unsigned int flags;

    flags = (actor->flags & 0x1420) | 1 | (entry->solid ? 0x80 : 0);
    if (entry->mask1 != 0)
        flags |= 0x100;
    if (entry->mask2 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if (((unsigned int)actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void RegisterNode(Node *node, Actor *actor, unsigned int extra)
{
    float lo[4];
    float hi[4];
    unsigned int flags;

    node->owner = actor;
    node->kind = 2;
    node->backlink = 0;
    node->link = 0;
    flags = NodeFlags(actor) | extra;
    if (func_088610(lo, hi, node->owner)) {
        int pool = IsLarge(lo, hi);

        node->pool = pool;
        func_09BC40(&D_00246BF8[pool], node, lo, hi, flags);
    }
}

void func_169208(Actor *actor, int mode)
{
    if (actor->state == 0) {
        Params *params = actor->params;
        Runtime *rt;

        params->slot = ClaimSlot(params->slots, actor, &params->motion, 0.3f);
        params->cell = ClaimCell(params->cells, actor);
        params->b5B = 0;
        func_16B840(actor, 0, params->b4C);
        func_1698B8(actor, actor->state, 6);
        params->b5C = 0;
        actor->flags &= ~8;
        params->b5D = 0;
        actor->w70 = 0;
        rt = actor->runtime;
        Copy(&rt->velocity, &D_0022CDF8);
        ResetMotion(&params->motion);
        if (rt->node.owner != actor)
            RegisterNode(&rt->node, actor, 0x10);
        func_027C68(0x18, (unsigned char)(1 << params->number), 0);
    }
}
