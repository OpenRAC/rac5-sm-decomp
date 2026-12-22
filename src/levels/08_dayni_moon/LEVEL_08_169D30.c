/* RAC5 role
 * Symbol: func_169D30
 * Name: UpdateBouncySprout
 * Kind: descriptive
 * Subsystem: Moby / BouncySprout
 * Confidence: high
 * Behavior: Updates a bouncy sprout: grows it to its size in ten frames,
 *   puts it in the collision grid, and shakes the controller when it opens and
 *   closes.
 * Evidence: It is the registered update callback of the class BouncySprout
 *   (config/levels/class_callbacks.tsv). It calls func_1E8100
 *   (PushPointOutOfBox), func_09D490 (InsertIntoCollisionGrid), func_1E8040
 *   (UpdateTargetPresenceTimer). Its case table has 5 entries. The meaning of
 *   the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x169D30; one complete USA placement
 */

/* LEVEL_08.REL:0x169D30 */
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

struct Vec {
    float x;
    float y;
    float z;
};

struct Data {
    void *owner;
    struct Node node;
    unsigned int frames;
};

struct Moby {
    char pad00[0x40];
    struct Model *model;
    unsigned char resource;
    unsigned char state;
    unsigned char kind;
    char pad47[0x11];
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
};

extern struct Vec D_00267B28[];
extern struct Cell D_0027E978[];
extern void func_1E8100(struct Moby *moby, struct Vec *scale);
extern int func_089D30(Vec4 *low, Vec4 *high, void *owner);
extern void func_09D490(struct Cell *cell, struct Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_1E8040(struct Moby *moby, void *owner);
extern void func_084AC8(struct Moby *moby, float start, unsigned int animation);
extern void func_0038B8(int a, int b, float x, float y);
extern int func_084A40(struct Moby *moby, int flag);
extern void func_003A20(int a, int b, float value);
extern void func_0845F8(struct Moby *moby, int notify);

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
    func_09D490(&D_0027E978[far], node, low, high, flags);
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

    if (func_089D30(&low, &high, node->owner) != 0) {
        Insert(node, &low, &high, flags, IsFar(&low, &high));
    }
}

static inline void AddFlags(struct Node *node, unsigned short flags)
{
    node->flags |= flags;
}

void func_169D30(struct Moby *moby)
{
    struct Data *data = moby->data;
    void *owner = data->owner;
    struct Vec scale;
    struct Vec *full;
    float ratio;

    switch (moby->state) {
    case 0:
        data->frames++;
        if (data->frames <= 10.0f) {
            full = &D_00267B28[moby->kind];
            ratio = data->frames / 10.0f;
            scale.x = ratio * full->x;
            scale.z = ratio * full->z;
            scale.y = full->y;
            func_1E8100(moby, &scale);
        } else if (data->frames == 11.0f) {
            Register(moby, &data->node, GetFlags(moby));
        }
        if (func_084A40(moby, 0) != 0) {
            moby->state = 1;
        }
        break;
    case 1:
        if (func_1E8040(moby, owner) != 0) {
            AddFlags(&data->node, 0x1008);
            func_084AC8(moby, 0.0f, 3);
            moby->state = 4;
        }
        break;
    case 2:
        func_0038B8(20, 0, -2.0f, 1.0f);
        if (func_084A40(moby, 0) != 0) {
            func_084AC8(moby, 0.0f, 2);
            moby->state = 3;
        }
        break;
    case 3:
        func_003A20(20, 0, 1.0f);
        if (func_084A40(moby, 0) != 0) {
            moby->state = 1;
        }
        break;
    case 4:
        if (func_084A40(moby, 0) != 0) {
            func_0845F8(moby, 1);
        }
        break;
    }
}
