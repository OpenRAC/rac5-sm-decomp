/* RAC5 role
 * Symbol: func_1563C0
 * Name: HandleCarriedCogMessage
 * Kind: descriptive
 * Subsystem: Moby / Multiplayer
 * Confidence: medium
 * Behavior: Message handler of a cog that can be carried. Message 0 stores
 *   the holder and enters state 3, message 1 files the object in the collision
 *   grid again when it is registered there, message 2 enters state 2, and
 *   messages 3 and 4 set and clear a flag of the grid node. The result is 1
 *   when the request is refused: in state 1, or when the holder of a message 1
 *   passes func_036BE8.
 * Evidence: No direct call exists; the accepted activate function of
 *   LevelMP03Cog, LEVEL_18:0x155CC8, registers this address for the class.
 *   func_156620 is the accepted state change of the same object, func_073F50
 *   computes the box and func_085AA0 inserts the node. The accepted
 *   LEVEL_19:0x15AE80 handles the same five messages for another object. The
 *   meaning of flag 8 of the node is inferred from that sibling only.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1563C0; one complete USA placement
 */

/* LEVEL_18.REL:0x1563C0 */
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
    char pad04[8];
    unsigned short flags;
    char pad0E[1];
    unsigned char far;
    void *owner;
    struct Node **previous;
};

struct Cell {
    char pad00[0x68];
};

struct Data {
    char *holder;
    struct Node node;
    char pad1C[0x10];
    unsigned char registered;
};

struct Moby {
    char pad00[0x40];
    struct Model *model;
    unsigned char resource;
    unsigned char state;
    char pad46[0x12];
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
};

struct Sender {
    char pad00[0x58];
    char **holder;
};

extern struct Cell D_001DE778[];
extern int func_036BE8(char *holder);
extern void func_156620(struct Moby *moby, unsigned char state);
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

static inline void Disable(struct Node *node)
{
    node->flags |= 8;
}

static inline void Enable(struct Node *node)
{
    node->flags &= ~8;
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
    Unlink(node);
    node->far = far;
    func_085AA0(&D_001DE778[far], node, low, high, flags);
}

static inline unsigned int GetFlags(struct Moby *moby)
{
    struct Resource *resource = &moby->model->resources[moby->resource];
    unsigned int flags = (moby->flags & 0x1420) | 1;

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
    if ((moby->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static inline void Register(struct Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_073F50(&low, &high, node->owner) != 0) {
        Insert(node, &low, &high, flags, IsFar(&low, &high));
    } else {
        Unlink(node);
    }
}

int func_1563C0(struct Moby *moby, struct Sender *sender, int message)
{
    struct Data *data = moby->data;

    if (message == 0) {
        if (moby->state == 1) {
            return 1;
        }
        data->holder = *sender->holder;
        func_156620(moby, 3);
        return 0;
    } else if (message == 1) {
        if (moby->state == 1) {
            return 1;
        }
        if (data->holder != 0 && func_036BE8(data->holder) != 0) {
            return 1;
        }
        if (data->registered != 0) {
            Register(&data->node, GetFlags(moby));
        }
        return 0;
    } else if (message == 2) {
        func_156620(moby, 2);
        return 0;
    } else if (message == 3) {
        if (data->registered != 0) {
            Disable(&data->node);
        }
    } else if (message == 4) {
        if (data->registered != 0) {
            Enable(&data->node);
        }
    }
    return 0;
}
