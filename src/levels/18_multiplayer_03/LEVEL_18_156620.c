/* RAC5 role
 * Symbol: func_156620
 * Name: SetCarriedObjectState
 * Kind: inferred
 * Subsystem: Moby / Multiplayer
 * Confidence: medium
 * Behavior: Changes the state of a carried multiplayer object: releases or
 *   follows its holder, and adds it to the collision grid or removes it.
 * Evidence: It calls func_159968 (InitAttachSlot), func_085AA0
 *   (InsertIntoCollisionGrid). Its case table has 5 entries. The meaning of
 *   the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x156620; one complete USA placement
 */

/* LEVEL_18.REL:0x156620 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

struct Resource {
    char pad00[0xC];
    int field0C;
    int field10;
    int field14;
    char pad18[0x1C];
};

struct Model {
    char pad00[4];
    struct Resource *resources;
    char pad08[0x37];
    unsigned char solid;
};

struct Node {
    struct Node *next;
    char pad04[0xB];
    unsigned char far;
    void *owner;
    struct Node **previous;
};

struct Cell {
    char pad00[0x68];
};

struct Vars {
    char *base;
    unsigned char row;
};

struct Data {
    char *holder;
    struct Node node;
    int field1C;
    float delay;
    unsigned int column;
    char pad28[4];
    unsigned char registered;
    unsigned char slot;
};

struct Moby {
    char pad00[0x40];
    struct Model *model;
    unsigned char resource;
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    int flags;
};

extern struct Cell D_001DE778[];
extern int func_036BE8(char *holder);
extern void func_1162C8(char *holder);
extern void func_159968(char *base, struct Moby *moby, unsigned char slot);
extern void func_11CAE8(int column, int row, unsigned char value);
extern void func_1163C0(char *holder);
extern void func_020B88(char *holder, int value);
extern void func_156C50(struct Moby *moby);
extern int func_073F50(Vec4 *low, Vec4 *high, void *owner);
extern void func_085AA0(struct Cell *cell, struct Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static inline void Unlink(struct Node *node)
{
    if (node->previous != 0) {
        *node->previous = node->next;
        if (node->next != 0) {
            node->next->previous = node->previous;
        }
        node->previous = 0;
    }
}

static inline int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static inline void Insert(struct Node *node, Vec4 *low, Vec4 *high, unsigned int flags, int far)
{
    node->far = far;
    func_085AA0(&D_001DE778[far], node, low, high, flags);
}

static inline void Register(struct Moby *moby, struct Node *node)
{
    struct Resource *resource = &moby->model->resources[moby->resource];
    Vec4 low;
    Vec4 high;
    unsigned int flags;

    flags = (moby->flags & 0x1420) | 1;
    if (resource->field0C != 0) {
        flags |= 0x80;
    }
    if (resource->field10 != 0) {
        flags |= 0x100;
    }
    if (resource->field14 != 0) {
        flags |= 0x200;
    }
    if (moby->model->solid == 1) {
        flags |= 0x800;
    }
    if (((unsigned int)moby->flags >> 3) & 1) {
        flags |= 0x400;
    }
    if (func_073F50(&low, &high, node->owner) != 0) {
        Insert(node, &low, &high, flags, IsFar(&low, &high));
    }
}

void func_156620(struct Moby *moby, unsigned char state)
{
    struct Vars *vars;
    struct Data *data;
    char *base;
    int active;

    if (state == moby->state) {
        return;
    }
    vars = moby->vars;
    data = moby->data;
    base = vars->base;
    moby->flags &= ~0x400;
    active = 0;
    switch (state) {
    case 2:
        data->field1C = 0;
        if (data->holder != 0 && func_036BE8(data->holder) != 0 && moby->state != 1) {
            func_1162C8(data->holder);
        }
        active = 0;
        break;
    case 1:
        moby->flags |= 0x400;
        func_159968(base, moby, data->slot);
        if (data->column != 0xBAADB33F && data->column != 0x89719487) {
            func_11CAE8(data->column, vars->row, 1);
        }
        if (data->holder != 0) {
            func_1163C0(data->holder);
        }
        data->delay = 9.0f;
        active = 0;
        break;
    case 0:
        active = 1;
        break;
    case 3:
        func_020B88(data->holder, 18);
        moby->flags |= 0x400;
        active = 0;
        break;
    case 4:
        func_156C50(moby);
        active = 1;
        break;
    }
    moby->state = state;
    if (active != (data->registered != 0)) {
        if (active) {
            Register(moby, &data->node);
        } else {
            Unlink(&data->node);
        }
        data->registered = active;
    }
}
