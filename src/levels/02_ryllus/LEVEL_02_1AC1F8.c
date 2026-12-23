/* RAC5 role
 * Symbol: func_1AC1F8
 * Name: MutantCow_Update
 * Kind: descriptive
 * Subsystem: Allies / MutantCow
 * Confidence: high
 * Behavior: Per-frame update of a mutant cow. While the state is below 5 it
 *   counts the life down and enters state 5 when the life is over or an enemy
 *   is within 2 units, and it sets or clears bit 42 of the player flags by the
 *   distance to its owner. State 3 waits for the first animation, state 1
 *   chooses a random idle state, state 2 walks to the home point, state 5
 *   chooses how to end, state 6 explodes and state 7 fades out. Every state
 *   except the explosion keeps the cow on its ground object and in the
 *   collision grid.
 * Evidence: The class callback table names this function as the update slot
 *   of MutantCow. func_1EFE48 enters a state, func_1EF8F8 searches a target in
 *   a radius, func_1EFAF8 moves the object to a point, func_1AC890 gets a
 *   radius of 1 before the removal by func_082F58, and func_09BC40 enters a
 *   node into the grid table D_00246BF8. The meaning of bit 42 of the flags at
 *   0x960 of D_0024C650 is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AC1F8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1AC1F8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x0C];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Shape;

typedef struct {
    char pad00[4];
    Shape *shapes;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char pad00[0x68];
} Pool;

struct Moby;

typedef struct Node {
    struct Node *next;
    char pad04[0x0B];
    unsigned char large;
    struct Moby *owner;
    struct Node **previous;
} Node;

typedef struct {
    struct Moby *leader;
    Node node;
    char pad1C[0x44];
    Vec3 home;
    char pad6C[4];
    struct Moby *enemy;
    char pad74[4];
    struct Moby *ground;
    char groundFrame[0x30];
    char localFrame[0x30];
    unsigned char ready;
} State;

typedef struct Moby {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char shape;
    unsigned char state;
    char pad46[0x12];
    State *data;
    char pad5C[8];
    int flags;
    union {
        unsigned int color;
        unsigned char channel[4];
    } tint;
    char pad6C[4];
    float life;
} Moby;

typedef struct {
    char pad000[0x960];
    unsigned long abilities;
} Player;

extern Pool D_00246BF8[];
extern Player D_0024C650;

extern int rand(void);
extern int func_1EF8F8(Moby *moby, int visible, float range);
extern void func_1EFE48(Moby *moby, unsigned char state);
extern void func_1ACBF8(Moby *moby);
extern int func_0833A0(Moby *moby, int flag);
extern void func_12E8A8(Moby *out, void *pose, Moby *object);
extern void func_129ED0(void *dst, Moby *src);
extern int func_088610(Vec4 *low, Vec4 *high, Moby *owner);
extern void func_09BC40(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int bits);
extern int func_1EFAF8(Moby *moby, Vec3 *target, int mode);
extern void func_1AC890(Moby *moby, float scale);
extern void func_082F58(Moby *moby, int notify);

static __inline__ unsigned int ProxyBits(Moby *moby)
{
    Model *model = moby->model;
    Shape *shape = model->shapes + moby->shape;
    unsigned int base = moby->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int bits = base | 0x81;

    if (shape->w0C == 0)
        bits = alt;
    if (shape->w10)
        bits |= 0x100;
    if (shape->w14)
        bits |= 0x200;
    if (model->kind == 1)
        bits |= 0x800;
    if (((unsigned int)moby->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ void Unlink(Node *node)
{
    if (node->previous) {
        *node->previous = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Insert(Node *node, Vec4 *low, Vec4 *high, unsigned int bits, unsigned int large)
{
    Unlink(node);
    node->large = large;
    func_09BC40(&D_00246BF8[large], node, low, high, bits);
}

static __inline__ void UpdateProxy(Node *node, unsigned int bits)
{
    Vec4 low;
    Vec4 high;

    if (func_088610(&low, &high, node->owner))
        Insert(node, &low, &high, bits, IsLarge(&low, &high));
    else
        Unlink(node);
}

static __inline__ float DistanceSquared(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void FollowGround(Moby *moby, State *data)
{
    if (data->ground) {
        func_12E8A8(moby, data->localFrame, data->ground);
        func_129ED0(data->groundFrame, data->ground);
        UpdateProxy(&data->node, ProxyBits(moby) | 0x10);
    }
}

void func_1AC1F8(Moby *moby)
{
    State *data = moby->data;

    if (moby->state < 5) {
        moby->life -= 1.0f;
        if (moby->life < 0.0f || (data->enemy && func_1EF8F8(moby, 0, 2.0f)))
            func_1EFE48(moby, 5);
        if (data->ready && func_1EF8F8(moby, 0, 10.0f) && DistanceSquared(&data->leader->pos, &moby->pos) > 100.0f) {
            func_1ACBF8(moby);
            D_0024C650.abilities &= ~(1UL << 42);
        } else {
            D_0024C650.abilities |= 1UL << 42;
        }
    }

    switch (moby->state) {
    case 3:
        if (data->enemy && func_0833A0(moby, 0)) {
            data->ready = 1;
            if (data->ground == 0 && rand() >> 30)
                func_1EFE48(moby, 2);
            else
                func_1EFE48(moby, 1);
        }
        FollowGround(moby, data);
        break;
    case 1:
        if (func_0833A0(moby, 0)) {
            if (data->ground == 0 && rand() >> 30)
                func_1EFE48(moby, 2);
            else if (data->enemy && rand() >> 30)
                func_1EFE48(moby, 3);
            else
                func_1EFE48(moby, 1);
        }
        FollowGround(moby, data);
        break;
    case 2: {
        int arrived = func_1EFAF8(moby, &data->home, 0);

        UpdateProxy(&data->node, ProxyBits(moby) | 0x10);
        if (arrived)
            func_1EFE48(moby, 1);
        break;
    }
    case 5:
        if (data->enemy)
            func_1EFE48(moby, 6);
        else
            func_1EFE48(moby, 7);
        FollowGround(moby, data);
        break;
    case 6:
        func_1AC890(moby, 1.0f);
        func_082F58(moby, 1);
        break;
    case 7: {
        int alpha = moby->tint.channel[3];

        alpha -= 7;
        if (alpha < 0) {
            func_082F58(moby, 1);
            break;
        }
        moby->tint.color = (alpha << 24) | 0xFFFFFF;
        FollowGround(moby, data);
        break;
    }
    }
}
