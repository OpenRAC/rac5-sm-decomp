/* RAC5 role
 * Symbol: func_18ACB8
 * Name: SetGridHazardState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Changes the state of a level object: picks a random delay, tests
 *   the ground below, stops its motion, starts its animation, or raises it and
 *   puts it in the collision grid.
 * Evidence: It calls func_09BC40 (InsertIntoCollisionGrid). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x18C050
 */

/* LEVEL_02.REL:0x18C050 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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

struct Moby;

struct Animation {
    char pad00[0xDC];
    void (*callback)(struct Moby *moby);
};

struct Vars {
    void *path;
};

struct Data {
    struct Node node;
    char start[0xC];
    struct Vec velocity;
    float gravity;
    float speed;
    float spin;
    float ground;
    unsigned char hit;
    unsigned char mirrored;
};

struct Moby {
    char pad00[0x30];
    struct Vec position;
    char pad3C[4];
    struct Model *model;
    unsigned char resource;
    unsigned char state;
    char pad46[2];
    struct Animation *animation;
    char pad4C[8];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

extern struct Cell D_00246BF8[];
extern int rand(void);
extern void func_18B8D0(struct Moby *moby);
extern float func_0834F8(struct Moby *moby, unsigned int animation);
extern void func_0835F8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern int func_015B60(void *start, void *path, struct Vec *position, unsigned char *hit, float *distance, int f, int g);
extern int func_083710(struct Moby *moby);
extern int func_088610(Vec4 *low, Vec4 *high, void *owner);
extern void func_09BC40(struct Cell *cell, struct Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static inline int RandomInt(int range, int low)
{
    int r = rand();

    return r % range + low;
}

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
    func_09BC40(&D_00246BF8[far], node, low, high, flags);
}

static inline unsigned int GetFlags(struct Moby *moby)
{
    struct Resource *resource = &moby->model->resources[moby->resource];
    unsigned int base = moby->flags & 0x1420;
    unsigned int other = base | 1;
    unsigned int flags = base | 0x81;

    if (resource->field0C == 0) {
        flags = other;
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

static inline void Clear(struct Vec *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline unsigned char RandomBit(void)
{
    return (rand() >> 30) != 0;
}

void func_18ACB8(struct Moby *moby, int state)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;
    Vec4 low;
    Vec4 high;
    unsigned char hit;
    float distance;
    unsigned int flags;

    switch (state) {
    case 0:
        func_0834F8(moby, 1);
        state = 1;
        moby->timer = RandomInt(50, 50);
        data->mirrored = RandomBit();
        break;
    case 1:
        moby->timer = RandomInt(50, 50);
        func_0835F8(moby, 1, 0.15f, 0, 1, 0.0f);
        func_015B60(data->start, vars->path, &moby->position, &hit, &distance, 0, 0);
        data->hit = hit;
        data->mirrored = RandomBit();
        break;
    case 3:
        data->speed = 0.0f;
        data->gravity = 0.0f;
        Clear(&data->velocity);
        if (func_083710(moby) != 0) {
            func_0835F8(moby, 0, 0.15f, 0, 1, 0.0f);
        }
        moby->timer = RandomInt(25, 12);
        break;
    case 4:
        if (func_083710(moby) != 0) {
            func_0835F8(moby, 0, 0.15f, 0, 1, 0.0f);
        }
        data->spin = 0.0f;
        moby->timer = 0.0f;
        break;
    case 5:
        if (func_083710(moby) != 0) {
            func_0835F8(moby, 1, 0.15f, 0, 1, 0.0f);
        }
        break;
    case 6:
        func_0835F8(moby, 2, 0.15f, 0, 1, 0.0f);
        break;
    case 7:
        moby->animation->callback = func_18B8D0;
        moby->flags |= 0x40000;
        break;
    case 8:
        Unlink(&data->node);
        moby->timer = 75.0f;
        moby->flags |= 0x20;
        break;
    case 9:
        data->ground = moby->position.y + 0.5f;
        moby->position.y += 20.0f;
        flags = GetFlags(moby) | 0x10;
        if (func_088610(&low, &high, data->node.owner) != 0) {
            Insert(&data->node, &low, &high, flags, IsFar(&low, &high));
        }
        moby->flags &= ~0x20;
        data->gravity = (0.16666667f * STEP);
        data->speed = 0.0f;
        break;
    case 2:
        break;
    }
    moby->state = state;
}
