/* RAC5 role
 * Symbol: func_14ED30
 * Name: MoveCompanion
 * Kind: descriptive
 * Subsystem: Actor / Companion
 * Confidence: medium
 * Behavior: Moves an actor that keeps a place near the player. func_14E7B0
 *   gives the target point and its distance; below 3 units the speed is eased
 *   toward 0.115 and beyond toward 0.767 by the spring D_002653C8, and the
 *   actor advances by at most the distance while func_016F88 turns it. A
 *   countdown of 1 to 89 frames picks a new horizontal offset of length 0.3.
 *   The point slightly above the actor is then pushed out of the level by
 *   func_020148 and out of the shapes of the player model by func_01F5D8,
 *   written back to the actor, and the collision node of the actor is filed
 *   again.
 * Evidence: D_002843D0 is the player record and its model leads to the shape
 *   list given to func_01F5D8; the node flags 8 is set around the level test
 *   only. func_14E7B0 places the target in the basis of D_002843D0. Which
 *   companion (Clank or a gadget) uses it is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x14ED30; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x14ED30 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct ModelEntry {
    char pad00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad18[0x1C];
} ModelEntry;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor {
    char pad00[0x10];
    Vec3 up;
    char pad1C[0x14];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char model_index;
    char pad45[0x1F];
    unsigned int flags;
} Actor;

typedef struct Node Node;

struct Node {
    Node *next;
    char pad04[8];
    unsigned short kind;
    char pad0E;
    unsigned char pool;
    Actor *owner;
    Node *prev;
};

typedef struct Follower {
    Node node;
    char pad18[0xC];
    Vec3 turn;
    float speed;
    float acceleration;
    char pad38[0x28];
    Vec3 offset;
    char pad6C[4];
    int timer;
    char pad74[0x74];
    unsigned int node_flags;
} Follower;

typedef struct Spring {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct ShapeList {
    unsigned char count;
    char pad01[3];
    void *shapes;
} ShapeList;

typedef struct Variant {
    char pad00[0x10];
    ShapeList *shapes;
} Variant;

typedef struct ObjectClass {
    char pad00[4];
    Variant *variants;
} ObjectClass;

typedef struct Object {
    char pad00[0x40];
    ObjectClass *class_40;
} Object;

typedef struct Player {
    char pad000[0x59C];
    Object *model;
} Player;

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern float D_00237E1C;
extern Spring D_002653C8;
extern float D_002653E8;
extern Player D_002843D0;
extern Pool D_0027E978[2];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void func_14E7B0(Actor *actor, Follower *follower, Vec3 *out, float *distance);
extern void func_016F88(Actor *actor, Vec3 *direction, Vec3 *turn, float *settings);
extern int func_020148(Vec3 *out, Vec3 *normal, Vec3 *position, int mask, int value, float radius);
extern void func_01F5D8(Vec3 *position, void *shapes, int count, Object *object, float radius);
extern int func_089D30(Vec3 *low, Vec3 *high, Actor *actor);
extern void func_09D490(Pool *pool, Node *node, Vec3 *low, Vec3 *high, unsigned int flags);

static inline const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline int MinInt(int a, int b)
{
    return *MinRef(&a, &b);
}

static inline float Min(float a, float b)
{
    return a < b ? a : b;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static inline void Approach(float *value, float target, float *speed, const Spring *spring)
{
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int steps = MinInt((int)(D_00237E1C * 59.99880218505859f), 2);
    int i;

    for (i = 0; i < steps; i++) {
        float next = (target - *value) * stiffness - *speed * damping;

        *speed = next;
        if (next > limit)
            *speed = limit;
        else if (next < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline int RandomInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

static inline void SetCircle(Vec3 *out, float angle)
{
    out->x = cosf(angle);
    out->z = sinf(angle);
}

static inline void ScaleFlat(Vec3 *v, float s)
{
    v->x *= s;
    v->z *= s;
}

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option_0C == 0)
        flags = plain;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline int IsLarge(Vec3 *low, Vec3 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Unlink(Node *node)
{
    if (node->prev != 0) {
        node->prev->next = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}

static inline void Relink(Node *node, Vec3 *low, Vec3 *high, int large, unsigned int flags)
{
    Unlink(node);
    node->pool = large;
    func_09D490(&D_0027E978[large], node, low, high, flags);
}

static inline void Refresh(Node *node, unsigned int flags)
{
    Vec3 low;
    Vec3 high;

    if (func_089D30(&low, &high, node->owner))
        Relink(node, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(node);
}

void func_14ED30(Actor *actor, Follower *follower)
{
    Vec3 target;
    Vec3 point;
    Vec3 normal;
    float distance;
    Player *player;
    ShapeList *shapes;

    func_14E7B0(actor, follower, &target, &distance);
    if (distance > 0.0f) {
        Sub(&point, &target, &actor->pos);
        Scale(&point, 1.0f / distance);
        if (distance > 0.1f && distance <= 3.0f) {
            Approach(&follower->speed, 0.11500000953674316f, &follower->acceleration, &D_002653C8);
            AddScaled(&actor->pos, &point, Min(follower->speed, distance));
            func_016F88(actor, &point, &follower->turn, &D_002653E8);
        } else if (distance > 0.1f) {
            Approach(&follower->speed, 0.7666667103767395f, &follower->acceleration, &D_002653C8);
            AddScaled(&actor->pos, &point, Min(follower->speed, distance));
            func_016F88(actor, &point, &follower->turn, &D_002653E8);
        } else {
            follower->speed = 0.0f;
            follower->acceleration = 0.0f;
        }
    }
    follower->timer--;
    if (follower->timer == 0) {
        SetCircle(&follower->offset, RandomUnit() * 2.0f * 3.1415927410125732f);
        ScaleFlat(&follower->offset, 0.3f);
        follower->timer = RandomInt(1, 90);
    }
    Copy(&point, &actor->pos);
    AddScaled(&point, &actor->up, 0.21457000076770782f);
    player = &D_002843D0;
    follower->node.kind |= 8;
    func_020148(&point, &normal, &point, 40, 0, 0.5f);
    follower->node.kind &= ~8;
    shapes = player->model->class_40->variants->shapes;
    func_01F5D8(&point, shapes->shapes, shapes->count, player->model, 0.5f);
    AddScaled(&point, &actor->up, -0.21457000076770782f);
    Copy(&actor->pos, &point);
    Refresh(&follower->node, NodeFlags(actor) | follower->node_flags);
}
