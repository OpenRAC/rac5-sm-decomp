/* RAC5 role
 * Symbol: func_18A5C0
 * Name: UpdateFloatingCamera
 * Kind: descriptive
 * Subsystem: Enemies / Floating camera
 * Confidence: high
 * Behavior: Runs the current state of a floating camera once per frame. It
 *   follows its path and stops after a random time, turns from side to side
 *   while it looks around, and picks the next step at random. When the player
 *   comes within 10 units it starts to follow the player, attacks below 6
 *   units and gives up beyond 15 units. After it was destroyed it waits, and
 *   when the player check allows it, it comes down from above to its place and
 *   is registered in the collision grid again.
 * Evidence: This is the update callback of class FloatingCamera. func_18ACB8
 *   sets the state and its animation, func_18B090 moves the object along its
 *   path and func_18B3E8 pulls it toward the player and returns the distance.
 *   D_0024C650 is the player object. What func_06FC18 tests about the player
 *   before the object returns is not confirmed.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x18B958
 */

/* LEVEL_02.REL:0x18B958 */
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
    char pad18[0x18];
    float speed;
    float acceleration;
    float angle;
    float ground;
    char pad40[2];
    short delay;
} Data;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char resource;
    unsigned char state;
    char pad46[0x12];
    Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
} Moby;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSetup;

extern SpringSetup D_00238748;
extern SpringSetup D_00238758;
extern Cell D_00246BF8[];
extern Moby D_0024C650;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_06FC18(Moby *player);
extern int func_0833A0(Moby *moby, int track);
extern int func_088610(Vec4 *low, Vec4 *high, void *owner);
extern void func_09BC40(Cell *cell, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_12F6D8(Vec4 *outA, Vec4 *outB, Vec4 *a, Vec4 *b, float sine, float cosine);
extern void func_18ACB8(Moby *moby, int state);
extern void func_18B090(Moby *moby, SpringSetup *setup, float target);
extern float func_18B3E8(Moby *moby);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static inline int RandomBit(void)
{
    return (rand() >> 30) != 0;
}

static inline float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static inline void Turn(Moby *moby, float angle)
{
    float cosine = cosf(angle);
    float sine = SinFromCos(angle, cosine);

    func_12F6D8(&moby->right, &moby->forward, &moby->right, &moby->forward, sine, cosine);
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
    func_09BC40(&D_00246BF8[far], node, low, high, flags);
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

static inline Moby *GetPlayer(void)
{
    return &D_0024C650;
}

void func_18A5C0(Moby *moby)
{
    Data *data = moby->data;

    if (moby->state != 5 && moby->state != 6 && moby->state != 8 && moby->state != 9 && moby->state != 7) {
        if (DistanceSquared(&moby->position, &GetPlayer()->position) <= 100.0f) {
            func_18ACB8(moby, 5);
        }
    }
    switch (moby->state) {
    case 1:
        func_18B090(moby, &D_00238748, (0.16666667f * STEP));
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_18ACB8(moby, 2);
        }
        break;
    case 2:
        func_18B090(moby, &D_00238758, 0.0f);
        if (data->speed <= 0.012f) {
            func_18ACB8(moby, RandomBit() ? 3 : 4);
        }
        break;
    case 3:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_18ACB8(moby, RandomBit() ? 1 : 4);
        }
        break;
    case 4: {
        float angle;

        if (moby->timer < 3.1415927f) {
            moby->timer += (0.104719765f * STEP);
            angle = (-cosf(moby->timer) + 1.0f) * 0.5235988f;
        } else if (moby->timer < 6.2831855f) {
            moby->timer += (0.052359883f * STEP);
            angle = cosf(moby->timer) * -1.0471976f;
        } else {
            moby->timer += (0.104719765f * STEP);
            angle = (-cosf(moby->timer) - 1.0f) * 0.5235988f;
        }
        if (moby->timer >= 9.424778f) {
            angle = 0.0f;
            func_18ACB8(moby, RandomBit() ? 3 : 1);
        }
        Turn(moby, angle - data->angle);
        data->angle = angle;
        break;
    }
    case 5: {
        float distance;

        if (data->delay > 0) {
            data->delay--;
        }
        distance = func_18B3E8(moby);
        if (distance < 6.0f) {
            if (data->delay <= 0) {
                func_18ACB8(moby, 6);
            }
        } else if (distance > 15.0f) {
            func_18ACB8(moby, 4);
        }
        break;
    }
    case 6: {
        float distance = func_18B3E8(moby);

        if (func_0833A0(moby, 0)) {
            if (distance > 15.0f) {
                func_18ACB8(moby, 4);
            } else {
                func_18ACB8(moby, 5);
                data->delay = 25;
            }
        }
        break;
    }
    case 8:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            if (!func_06FC18(&D_0024C650)) {
                func_18ACB8(moby, 9);
            }
        }
        break;
    case 9: {
        Vec4 low;
        Vec4 high;
        unsigned int flags;

        moby->position.y -= data->speed;
        if (moby->position.y <= data->ground) {
            func_18ACB8(moby, 1);
        }
        flags = GetFlags(moby) | 0x10;
        if (func_088610(&low, &high, data->node.owner)) {
            Insert(&data->node, &low, &high, flags, IsFar(&low, &high));
        } else {
            Unlink(&data->node);
        }
        break;
    }
    }
}
