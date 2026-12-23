/* RAC5 role
 * Symbol: func_162028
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
 *   of MutantCow. func_18D998 enters a state, func_18D448 searches a target in
 *   a radius, func_18D648 moves the object to a point, func_1626C0 gets a
 *   radius of 1 before the removal by func_06F940, and func_086158 enters a
 *   node into the grid table D_001DE3F8. The meaning of bit 42 of the flags at
 *   0x960 of D_001E4090 is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x162028; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x162028 */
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

extern Pool D_001DE3F8[];
extern Player D_001E4090;

extern int rand(void);
extern int func_18D448(Moby *moby, int visible, float range);
extern void func_18D998(Moby *moby, unsigned char state);
extern void func_162A20(Moby *moby);
extern int func_06FB50(Moby *moby, int flag);
extern void func_105B30(Moby *out, void *pose, Moby *object);
extern void func_1034B0(void *dst, Moby *src);
extern int func_0748A0(Vec4 *low, Vec4 *high, Moby *owner);
extern void func_086158(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int bits);
extern int func_18D648(Moby *moby, Vec3 *target, int mode);
extern void func_1626C0(Moby *moby, float scale);
extern void func_06F940(Moby *moby, int notify);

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
    func_086158(&D_001DE3F8[large], node, low, high, bits);
}

static __inline__ void UpdateProxy(Node *node, unsigned int bits)
{
    Vec4 low;
    Vec4 high;

    if (func_0748A0(&low, &high, node->owner))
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
        func_105B30(moby, data->localFrame, data->ground);
        func_1034B0(data->groundFrame, data->ground);
        UpdateProxy(&data->node, ProxyBits(moby) | 0x10);
    }
}

void func_162028(Moby *moby)
{
    State *data = moby->data;

    if (moby->state < 5) {
        moby->life -= 1.0f;
        if (moby->life < 0.0f || (data->enemy && func_18D448(moby, 0, 2.0f)))
            func_18D998(moby, 5);
        if (data->ready && func_18D448(moby, 0, 10.0f) && DistanceSquared(&data->leader->pos, &moby->pos) > 100.0f) {
            func_162A20(moby);
            D_001E4090.abilities &= ~(1UL << 42);
        } else {
            D_001E4090.abilities |= 1UL << 42;
        }
    }

    switch (moby->state) {
    case 3:
        if (data->enemy && func_06FB50(moby, 0)) {
            data->ready = 1;
            if (data->ground == 0 && rand() >> 30)
                func_18D998(moby, 2);
            else
                func_18D998(moby, 1);
        }
        FollowGround(moby, data);
        break;
    case 1:
        if (func_06FB50(moby, 0)) {
            if (data->ground == 0 && rand() >> 30)
                func_18D998(moby, 2);
            else if (data->enemy && rand() >> 30)
                func_18D998(moby, 3);
            else
                func_18D998(moby, 1);
        }
        FollowGround(moby, data);
        break;
    case 2: {
        int arrived = func_18D648(moby, &data->home, 0);

        UpdateProxy(&data->node, ProxyBits(moby) | 0x10);
        if (arrived)
            func_18D998(moby, 1);
        break;
    }
    case 5:
        if (data->enemy)
            func_18D998(moby, 6);
        else
            func_18D998(moby, 7);
        FollowGround(moby, data);
        break;
    case 6:
        func_1626C0(moby, 1.0f);
        func_06F940(moby, 1);
        break;
    case 7: {
        int alpha = moby->tint.channel[3];

        alpha -= 7;
        if (alpha < 0) {
            func_06F940(moby, 1);
            break;
        }
        moby->tint.color = (alpha << 24) | 0xFFFFFF;
        FollowGround(moby, data);
        break;
    }
    }
}
