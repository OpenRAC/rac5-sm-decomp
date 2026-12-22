/* RAC5 role
 * Symbol: func_15B170
 * Name: SetCarriedObjectState
 * Kind: inferred
 * Subsystem: Moby / Multiplayer
 * Confidence: medium
 * Behavior: Changes the state of a multiplayer object that can be carried:
 *   updates its flags and links, plays a sound and puts it in the collision
 *   grid or takes it out.
 * Evidence: It calls func_086608 (InsertIntoCollisionGrid). Its case table
 *   has 7 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15B170; one complete USA placement
 */

/* LEVEL_19.REL:0x15B170 */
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

struct Vars {
    char *base;
};

struct Data {
    struct Node node;
    char pad18[0x40];
    float offset[16];
    float *parent;
    struct Moby *partner;
    char *carrier;
    char *target;
    char padA8[1];
    unsigned char solid;
};

struct Moby {
    float matrix[16];
    struct Model *model;
    unsigned char resource;
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    int flags;
};

extern struct {
    struct Moby *moby;
} D_001BEFEC;
extern struct {
    struct Sound *sound;
} D_001BEFFC;
extern struct Cell D_001DE578[];
extern void func_15BB18(struct Moby *moby);
extern void func_15C020(char *base);
extern void func_117C90(char *carrier);
extern void func_073660(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);
extern int func_1039C0(float *out, float *matrix);
extern void func_104488(float *out, float *a, float *b);
extern int func_0749E8(Vec4 *low, Vec4 *high, void *owner);
extern void func_086608(struct Cell *cell, struct Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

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
    if (((unsigned int)moby->flags >> 3) & 1) {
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
    }
}

static inline void PlaySound(struct Moby *moby, struct Sound *sound)
{
    if (sound != 0) {
        func_073660(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static inline void SetOffset(struct Data *data, struct Moby *moby)
{
    float inverse[16];

    func_1039C0(inverse, data->parent);
    func_104488(data->offset, moby->matrix, inverse);
}

void func_15B170(struct Moby *moby, unsigned char state, int quiet)
{
    struct Data *data = moby->data;
    struct Vars *vars = moby->vars;
    int solid = 0;

    if (moby->state == 1 && quiet == 0) {
        func_15BB18(data->partner);
        D_001BEFEC.moby = data->partner;
        func_15B170(data->partner, 1, 0);
    }
    switch (state) {
    case 0:
    case 1:
        moby->flags |= 0x420;
        data->parent = 0;
        data->carrier = 0;
        solid = 0;
        break;
    case 2:
        moby->flags |= 0x420;
        data->parent = 0;
        data->carrier = 0;
        solid = 0;
        if (vars->base != 0) {
            func_15C020(vars->base);
        }
        moby->phase = 0;
        break;
    case 3:
        moby->flags &= ~0x20;
        moby->flags &= ~0x400;
        data->parent = 0;
        data->carrier = 0;
        data->target = 0;
        solid = 1;
        break;
    case 4:
        moby->flags &= ~0x20;
        moby->flags |= 0x400;
        data->parent = 0;
        solid = 0;
        break;
    case 5:
        moby->flags &= ~0x20;
        moby->flags &= ~0x400;
        data->parent = 0;
        data->target = 0;
        solid = 1;
        break;
    case 6:
        moby->flags &= ~0x20;
        moby->flags |= 0x400;
        solid = 1;
        func_117C90(data->carrier);
        PlaySound(moby, D_001BEFFC.sound);
        SetOffset(data, moby);
        data->node.flags &= ~8;
        break;
    }
    if (solid != data->solid) {
        if (solid) {
            Register(moby, &data->node, GetFlags(moby));
        } else {
            Unlink(&data->node);
        }
        data->solid = solid;
    }
    moby->state = state;
}
