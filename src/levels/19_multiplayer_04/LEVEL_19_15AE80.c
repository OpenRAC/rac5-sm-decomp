/* RAC5 role
 * Symbol: func_15AE80
 * Name: HandleCarriedObjectMessage
 * Kind: inferred
 * Subsystem: Moby / Multiplayer
 * Confidence: medium
 * Behavior: Message handler of a multiplayer object that can be carried:
 *   take, move, release, show or hide; the result tells whether the request
 *   was refused.
 * Evidence: It calls func_086608 (InsertIntoCollisionGrid). Its case table
 *   has 5 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15AE80; one complete USA placement
 */

/* LEVEL_19.REL:0x15AE80 */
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

struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

struct Data {
    struct Node node;
    char pad18[0x88];
    char *carrier;
    char padA4[5];
    unsigned char solid;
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
    char **carrier;
};

extern char *D_001A3294;
extern struct {
    struct Sound *sound;
} D_001BEFF8;
extern struct Cell D_001DE578[];
extern void func_073660(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);
extern void func_15B170(struct Moby *moby, unsigned char state, int quiet);
extern int func_0749E8(Vec4 *low, Vec4 *high, void *owner);
extern void func_086608(struct Cell *cell, struct Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_15BBC8(struct Moby *moby);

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
    Unlink(node);
    node->far = far;
    func_086608(&D_001DE578[far], node, low, high, flags);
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

static inline void Register(struct Moby *moby, struct Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0749E8(&low, &high, node->owner) != 0) {
        Insert(node, &low, &high, flags, IsFar(&low, &high));
    } else {
        Unlink(node);
    }
}

static inline void PlaySound(struct Moby *moby, struct Sound *sound)
{
    if (sound != 0) {
        func_073660(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

int func_15AE80(struct Moby *moby, struct Sender *sender, int message)
{
    struct Data *data = moby->data;

    switch (message) {
    case 0:
        if (moby->state == 6 || moby->state == 1) {
            return 1;
        }
        data->carrier = D_001A3294;
        PlaySound(moby, D_001BEFF8.sound);
        func_15B170(moby, 4, 0);
        return 0;
    case 1:
        if (data->solid != 0) {
            Register(moby, &data->node, GetFlags(moby));
        }
        data->carrier = *sender->carrier;
        func_15BBC8(moby);
        if (moby->state == 6 || moby->state == 1 || !(moby->flags & 1)) {
            return 1;
        }
        break;
    case 2:
        if (moby->state == 6 || moby->state == 1) {
            return 1;
        }
        data->carrier = D_001A3294;
        func_15B170(moby, 5, 0);
        return 0;
    case 3:
        if (data->solid != 0) {
            data->node.flags |= 8;
        }
        return 0;
    case 4:
        if (data->solid != 0) {
            data->node.flags &= ~8;
        }
        return 0;
    }
    return 0;
}
