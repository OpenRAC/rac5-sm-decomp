/* RAC5 role
 * Symbol: func_181BE0
 * Name: UpdateEnemyBotFlingerVehicle
 * Kind: descriptive
 * Subsystem: Moby / EnemyBotFlingerVehicle
 * Confidence: high
 * Behavior: Updates an enemy bot flinger vehicle: draws its target line,
 *   chooses and runs the current behavior and keeps the object in the
 *   collision grid.
 * Evidence: It is the registered update callback of the class
 *   EnemyBotFlingerVehicle (config/levels/class_callbacks.tsv). It calls
 *   func_09D490 (InsertIntoCollisionGrid). Its case table has 5 entries. The
 *   meaning of the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x181BE0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x181BE0 */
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
    char pad000[0xB4];
    char motion[0x18];
    struct Node node;
    char pad0E4[0x2C];
    float target[10];
    float muzzle[3];
    float aim[5];
    struct Moby *enemy;
    char pad15C[8];
    unsigned char moving;
};

struct Moby {
    char pad00[0x30];
    float position[4];
    struct Model *model;
    unsigned char resource;
    unsigned char state;
    unsigned char mode;
    char pad47[0x11];
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
};

extern float D_00259228;
extern char D_00278930[];
extern struct Cell D_0027E978[];
extern void func_080010(float width, float *target, float *muzzle, float *aim, int mode);
extern void func_137B60(float *matrix, struct Moby *moby, int flag);
extern int func_182E30(struct Moby *moby);
extern void func_182108(struct Moby *moby, unsigned char mode);
extern void func_1821E0(struct Moby *moby);
extern void func_1822D0(struct Moby *moby);
extern void func_182480(struct Moby *moby, float *matrix);
extern void func_1826F8(struct Moby *moby, float *matrix);
extern void func_034FD0(void *motion, struct Moby *moby, void *tuning, float steer, float throttle);
extern int func_203FC0(struct Moby *moby);
extern int func_089D30(Vec4 *low, Vec4 *high, void *owner);
extern void func_09D490(struct Cell *cell, struct Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_036AD0(struct Moby *moby, float *position, struct Moby *source);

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
    func_09D490(&D_0027E978[far], node, low, high, flags);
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
    if ((moby->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static inline void Register(struct Moby *moby, struct Node *node)
{
    unsigned int flags = GetFlags(moby) | 0x10;
    Vec4 low;
    Vec4 high;

    if (func_089D30(&low, &high, node->owner) != 0) {
        Insert(node, &low, &high, flags, IsFar(&low, &high));
    } else {
        Unlink(node);
    }
}

void func_181BE0(struct Moby *moby)
{
    float matrix[12];
    struct Data *data = moby->data;
    int mode;

    if (data->enemy != 0) {
        if ((data->enemy->flags & 6) != 0) {
            data->enemy = 0;
        } else {
            func_080010(D_00259228, data->target, data->muzzle, data->aim, 2);
        }
    }
    if (data->moving != 0) {
        func_137B60(matrix, moby, 0);
    }
    if (moby->mode == 0 || moby->mode == 4) {
        mode = func_182E30(moby);
        if (mode != moby->mode) {
            func_182108(moby, mode);
        }
    }
    switch (moby->mode) {
    case 0:
        func_1821E0(moby);
        break;
    case 4:
        func_1822D0(moby);
        break;
    case 1:
        func_182480(moby, matrix);
        break;
    case 2:
        func_1826F8(moby, matrix);
        break;
    case 3:
        func_034FD0(data->motion, moby, D_00278930, 0.0f, 0.0f);
        if (func_203FC0(moby) != 0) {
            func_182108(moby, 0);
        }
        break;
    }
    Register(moby, &data->node);
    if ((moby->flags & 0x200) == 0) {
        func_036AD0(moby, moby->position, moby);
    }
}
