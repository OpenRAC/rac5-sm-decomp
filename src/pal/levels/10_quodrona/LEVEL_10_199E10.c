/* RAC5 role
 * Symbol: func_199E10
 * Name: UpdatePsychicBoss
 * Kind: inferred
 * Subsystem: Enemies / Quodrona boss
 * Confidence: high
 * Behavior: Per-frame update of the Quodrona boss. It counts two timers down
 *   and acts on the current state: in states 3 and 4 he keeps a distance
 *   between 10 and 12 units to the target, in states 8 and 13 he moves
 *   sideways, and in the attack states an object is created once when 15
 *   frames are left while he keeps turning to the target. State 19 also stores
 *   a throw velocity of 20 units along the direction in D_0023E540. A second
 *   state value makes him sink to the ground or float up to a height that
 *   swings with a cosine. At the end his box is moved to the matching list of
 *   the collision grid.
 * Evidence: func_1A6AF8 creates the hands and func_1A5718 the girder that
 *   LEVEL_10 0x1A6728 and 0x1A5F60 update, and LEVEL_10 0x199130 is the damage
 *   handler of the same object. func_199E10 is called every frame by LEVEL_10
 *   0x199030. The meaning of the call to func_0BD728 at the end and the names
 *   of the single states are not established.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x19B2C0
 */

/* LEVEL_10.REL:0x19B2C0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0xC];
    int field0C;
    int field10;
    int field14;
    char pad18[0x1C];
} Resource;

typedef struct {
    char pad00[4];
    Resource *resources;
    char pad08[0x37];
    unsigned char solid;
} Model;

typedef struct Node {
    struct Node *next;
    char pad04[0xB];
    unsigned char far;
    void *owner;
    struct Node **previous;
} Node;

typedef struct {
    char pad00[0x68];
} Cell;

typedef struct {
    Node node;
    int animation;
    int hover;
    float age;
    float strength;
    char pad28[8];
    float shield;
    char pad34[4];
    float delay;
    unsigned short step;
    unsigned short pattern;
    void *hands;
    void *girder;
    Vec3 velocity;
    char pad54[0x104];
    float base;
    float height;
    float fall;
} Data;

typedef struct {
    char pad00[0x64];
    int flags;
} Goal;

typedef struct {
    float x;
    float z;
    float turn;
    float turnRate;
    char pad10[0x1C];
    Goal *goal;
} Path;

typedef struct {
    Matrix matrix;
    Model *model;
    unsigned char resource;
    unsigned char state;
    unsigned char started;
    char pad47[0xD];
    Path *path;
    Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
} Moby;

typedef struct {
    float limits[3];
    float tuning[3];
} Steering;

typedef struct {
    char pad000[0x1B4];
    Vec3 direction;
} Camera;

extern float D_002167C0;
extern unsigned char *D_002117E0[];
extern unsigned int D_001FCFB8;
extern float D_0022DD30[];
extern float D_0022DD38[];
extern Steering D_0022DD50;
extern Steering D_0022DD80;
extern Steering D_0022DDB0;
extern Vec3 D_0022DDE0[];
extern Vec3 D_0022DE48;
extern Cell D_00238AF8[];
extern Camera D_0023E540;

extern int rand(void);
extern float cosf(float x);
extern float func_0134B0(Moby *moby, float *turn, float *turnRate, float *tuning);
extern void func_019938(Vec4 *out);
extern Matrix *func_0199C8(void);
extern int func_027B98(void);
extern int func_02FD88(float amount, Path *path, Moby *moby, Steering *steering, unsigned int flags);
extern int func_030D70(Path *path, Vec4 *position, int flag);
extern void func_07CCA0(void *object, int notify);
extern int func_07D0E8(Moby *moby, int track);
extern int func_0823F0(Vec4 *low, Vec4 *high, void *owner);
extern void func_0958E0(Cell *cell, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_0B33B0(int owner, unsigned char flag, float value, float amount);
extern void func_0B3438(unsigned char mode, float value, float amount);
extern void func_0BD728(void);
extern void func_123D68(Vec4 *out, Matrix *matrix, Vec3 *point);
extern void func_1993F0(Moby *moby, int animation, float amount);
extern void func_19AB50(Moby *moby);
extern void *func_1A5718(Matrix *matrix, Moby *owner);
extern void *func_1A62B0(Moby *owner, Vec3 *position, float height);
extern void *func_1A6AF8(Moby *key, Moby *owner, float height, int flag);

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void SetGoal(Path *path, float x, float z)
{
    path->x = x;
    path->z = z;
}

static inline int RandomBelow(int count)
{
    return rand() % count;
}

static inline int Chance(float percent)
{
    return RandomBelow(100) < percent;
}

static inline Camera *GetCamera(void)
{
    return &D_0023E540;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static inline void Scale3(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Unlink(Node *node)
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

static inline void Insert(Node *node, Vec4 *low, Vec4 *high, unsigned int flags, int far)
{
    Unlink(node);
    node->far = far;
    func_0958E0(&D_00238AF8[far], node, low, high, flags);
}

static inline unsigned int GetFlags(Moby *moby)
{
    Resource *resource = &moby->model->resources[moby->resource];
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

void func_199E10(Moby *moby)
{
    Path *path = moby->path;
    Data *data = moby->data;
    Vec4 position;
    Vec4 other;

    if (moby->state >= 2) {
        func_19AB50(moby);
        func_0B33B0(0x189B, 75, D_0022DD30[func_027B98()], data->strength);
        func_0B3438(75, D_0022DD38[func_027B98()], data->shield);
    }
    if (data->delay > 0.0f) {
        data->delay -= 1.0f;
    }
    if (moby->timer > 0.0f) {
        moby->timer -= 1.0f;
    }
    switch (moby->state) {
    case 2:
        if (data->animation == 11 && func_07D0E8(moby, 0)) {
            func_1993F0(moby, 0, 0.0f);
        }
        break;
    case 3:
    case 4: {
        float distance;

        if (func_0134B0(moby, &path->turn, &path->turnRate, D_0022DD80.tuning) > 0.0f) {
            func_019938(&position);
            Sub(&other, &moby->matrix.position, &position);
            distance = other.x * other.x + other.z * other.z;
            if (distance > 144.0f) {
                func_030D70(path, &position, 0);
                SetGoal(path, position.x, position.z);
                func_02FD88(D_002167C0, path, moby, &D_0022DD80, 0);
            } else if (distance < 100.0f) {
                AddScaled(&position, &position, &moby->matrix.forward, -10.0f);
                func_030D70(path, &position, 0);
                SetGoal(path, position.x, position.z);
                func_02FD88(D_002167C0, path, moby, &D_0022DDB0, 0);
            }
        }
        break;
    }
    case 8:
    case 13: {
        Matrix *target = func_0199C8();
        Vec4 offset;
        float side;

        Copy(&position, &target->position);
        Sub(&offset, &moby->matrix.position, &position);
        side = offset.x * target->right.x + offset.z * target->right.z;
        if (side > 0.0f) {
            Scale(&offset, &target->right, 10.0f);
        } else {
            Scale(&offset, &target->right, -10.0f);
        }
        Add(&position, &moby->matrix.position, &offset);
        func_030D70(path, &position, 0);
        SetGoal(path, position.x, position.z);
        func_02FD88(D_002167C0, path, moby, &D_0022DD50, 0);
        break;
    }
    case 9:
    case 15:
        if (!moby->started && moby->timer <= 12.5f) {
            unsigned int index;

            if (moby->state == 9) {
                index = Chance(50.0f);
            } else {
                index = D_002117E0[data->pattern][data->step];
                data->step++;
            }
            func_1A62B0(moby, &D_0022DDE0[index], data->base + D_0022DDE0[index].y);
            moby->started = 1;
        }
        func_0134B0(moby, &path->turn, &path->turnRate, D_0022DD80.tuning);
        if (data->animation == 3 && func_07D0E8(moby, 0)) {
            func_1993F0(moby, 4, 0.0f);
        }
        break;
    case 11:
        if (data->hands == 0 && moby->timer <= 12.5f) {
            data->hands = func_1A6AF8(moby, moby, data->base, 0);
        }
        func_0134B0(moby, &path->turn, &path->turnRate, D_0022DD80.tuning);
        break;
    case 17:
        if (data->hands == 0 && moby->timer <= 12.5f) {
            data->hands = func_1A6AF8(moby, moby, data->base, 1);
        }
        func_0134B0(moby, &path->turn, &path->turnRate, D_0022DD80.tuning);
        break;
    case 10:
    case 12:
    case 14:
    case 16:
    case 18:
    case 20:
        func_0134B0(moby, &path->turn, &path->turnRate, D_0022DD80.tuning);
        break;
    case 19:
        if (!moby->started && moby->timer <= 12.5f) {
            Matrix matrix;

            matrix.forward.x = moby->matrix.forward.x;
            matrix.forward.y = moby->matrix.forward.y;
            matrix.forward.z = moby->matrix.forward.z;
            matrix.forward.w = moby->matrix.forward.w;
            matrix.right.x = moby->matrix.right.x;
            matrix.right.y = moby->matrix.right.y;
            matrix.right.z = moby->matrix.right.z;
            matrix.right.w = moby->matrix.right.w;
            matrix.up.x = moby->matrix.up.x;
            matrix.up.y = moby->matrix.up.y;
            matrix.up.z = moby->matrix.up.z;
            matrix.up.w = moby->matrix.up.w;
            matrix.position.x = moby->matrix.position.x;
            matrix.position.y = moby->matrix.position.y;
            matrix.position.z = moby->matrix.position.z;
            matrix.position.w = moby->matrix.position.w;
            func_123D68(&matrix.position, &matrix, &D_0022DE48);
            if (data->girder != 0) {
                func_07CCA0(data->girder, 1);
            }
            data->girder = func_1A5718(&matrix, moby);
            Scale3(&data->velocity, &GetCamera()->direction, 20.0f);
            data->velocity.y = 0.0f;
            moby->started = 1;
        }
        func_0134B0(moby, &path->turn, &path->turnRate, D_0022DD80.tuning);
        if (data->animation == 13 && func_07D0E8(moby, 0)) {
            func_1993F0(moby, 14, 0.0f);
        }
        break;
    case 23:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            if (path->goal != 0) {
                path->goal->flags |= 0x200000;
            }
        }
        break;
    }
    switch (data->hover) {
    case 1:
    case 4:
        data->fall += (0.0033333339f * STEP * STEP);
        if (data->fall > (0.33333334f * STEP)) {
            data->fall = (0.33333334f * STEP);
        }
        data->height -= data->fall;
        if (data->height < 0.0f) {
            data->height = 0.0f;
        }
        break;
    case 2:
    case 3:
    case 5: {
        float limit = 1.0f;

        limit += cosf(D_001FCFB8 / 100.0f * 6.2831855f - 3.1415927f) * 0.2f;
        data->height += (1.0f / 25.0f);
        if (data->height > limit) {
            data->height = limit;
        }
        break;
    }
    }
    {
        unsigned int flags;

        moby->matrix.position.y = data->base + data->height;
        flags = GetFlags(moby) | 0x10;
        if (func_0823F0(&position, &other, data->node.owner)) {
            Insert(&data->node, &position, &other, flags, IsFar(&position, &other));
        } else {
            Unlink(&data->node);
        }
    }
    data->age += 1.0f;
    switch (moby->state) {
    case 0:
    case 1:
    case 23:
        break;
    default:
        func_0BD728();
        break;
    }
}
