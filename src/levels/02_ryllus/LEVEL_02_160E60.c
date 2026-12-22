/* RAC5 role
 * Symbol: func_160E60
 * Name: SetGridObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Changes the state of a level object: starts its animation and
 *   sound, and takes it out of the collision grid or puts it back.
 * Evidence: It calls func_09BC40 (InsertIntoCollisionGrid). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x160E60; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x160E60 */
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
    struct Node node;
    char pad18[0x3C];
    void *sound;
};

struct Moby {
    char pad00[0x40];
    struct Model *model;
    unsigned char resource;
    unsigned char state;
    unsigned char phase;
    char pad47[0x11];
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
    int color;
};

extern void *D_0021C45C;
extern void *D_0021C460;
extern unsigned int D_00208C38;
extern struct Cell D_00246BF8[];
extern void func_0835F8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern int func_088610(Vec4 *low, Vec4 *high, void *owner);
extern void func_09BC40(struct Cell *cell, struct Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(void *sound, const void *position, float distance, void *link, unsigned int flags);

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
    unsigned int flags = base | 1;

    if (resource->field0C != 0) {
        flags = base | 0x81;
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

    if (func_088610(&low, &high, node->owner) != 0) {
        Insert(node, &low, &high, flags, IsFar(&low, &high));
    }
}

static inline void PlaySound(void *sound, void *link)
{
    SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(sound, link, 0.0f, 0, D_00208C38);
}

void func_160E60(struct Moby *moby, unsigned char from, unsigned char to)
{
    struct Data *data;

    if (from == to) {
        return;
    }
    data = moby->data;
    if (from == 8) {
        Unlink(&data->node);
    }
    switch (to) {
    case 0:
        func_0835F8(moby, 1, 0.15f, 0, 1, 0.0f);
        moby->phase = 0;
        moby->flags |= 0x40;
        moby->color = 0xFFFFFF;
        break;
    case 1:
        func_0835F8(moby, 1, 0.15f, 0, 1, 0.0f);
        moby->phase = 0;
        break;
    case 2:
        moby->phase = 0;
        break;
    case 3:
        func_0835F8(moby, 3, 0.5f, 0, 1, 0.0f);
        if (moby->resource == 0) {
            PlaySound(D_0021C45C, &data->sound);
        }
        break;
    case 4:
        moby->phase = 0;
        func_0835F8(moby, 1, 0.15f, 0, 1, 0.0f);
        if (moby->resource == 0 && from != 3) {
            PlaySound(D_0021C45C, &data->sound);
        }
        break;
    case 6:
        func_0835F8(moby, 2, 0.15f, 0, 1, 0.0f);
        if (moby->resource == 0) {
            PlaySound(D_0021C460, &data->sound);
        }
        break;
    case 8:
        Register(moby, &data->node, GetFlags(moby));
        func_0835F8(moby, 4, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        func_0835F8(moby, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 5:
    case 7:
        break;
    }
    moby->state = to;
}
