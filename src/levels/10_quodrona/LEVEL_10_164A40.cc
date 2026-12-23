/* RAC5 role
 * Symbol: func_164A40
 * Name: UpdateSteeredObjectMode
 * Kind: inferred
 * Subsystem: Objects / Movement
 * Confidence: medium
 * Behavior: Runs one frame of a level object by its mode byte. It counts a
 *   timer down to below zero and copies the inverse of flag 0x200 of the
 *   object to flag 0x20 of a linked object. Mode 1 steps along the path, mode
 *   3 walks to the hero position kept inside the allowed volume, modes 2, 4, 5
 *   and 6 turn toward the target, mode 7 only moves the collision proxy, and
 *   mode 9 fades the object and passes its color to the linked object. Returns
 *   nothing.
 * Evidence: func_02FD88 steps an actor along its path, func_019938 copies a
 *   global position, func_030D70 clamps it, func_0134B0 turns, func_0955E0 and
 *   func_095BC8 insert and remove the box in the grid at D_00238AF8, and
 *   func_074618 lowers the alpha byte. The caller LEVEL_10:0x163DF8 is only
 *   known through a pointer; the class is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x164A40; one complete USA placement
 */

/* LEVEL_10.REL:0x164A40 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char kind;
} Model;

struct Actor;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char pool;
    Actor *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_pool;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad24[0x28];
    Actor *linked;
    float timer;
    float heading;
} Brain;

typedef struct {
    Vec2 position;
    float turn;
    float turn_rate;
} Walker;

typedef struct {
    unsigned int low : 5;
    unsigned int bit_05 : 1;
    unsigned int middle : 3;
    unsigned int bit_09 : 1;
    unsigned int high : 22;
} ActorBits;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    char pad46[0xE];
    Walker *walker;
    Brain *brain;
    char pad5C[8];
    union {
        unsigned int flags;
        ActorBits bits;
    };
    unsigned int color;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern "C" {
extern float D_002167C0;
extern int D_00218318;
extern float D_00228F28[];
extern float D_00228F34[];
extern Pool D_00238AF8[];

extern float func_0134B0(Actor *actor, float *turn, float *turn_rate, float *tuning);
extern void func_019938(Vec4 *position);
extern int func_02FD88(float radius, Walker *walker, Actor *actor, float *tuning, unsigned int flags);
extern int func_030D70(Walker *walker, Vec4 *position, int flag);
extern void func_074618(Actor *actor, int amount);
extern void func_0955E0(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_095BC8(Pool *pool, unsigned int handle);
void func_164A40(Actor *actor);
}

inline void Set(Vec2 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

inline void Add(Vec4 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

inline unsigned int NodeFlags(Actor *actor)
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
    if (actor->model->kind == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

inline void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_095BC8(pool, *handle);
        *handle = 0xFFFF;
    }
}

inline void Relink(Proxy *proxy, Vec4 *low, Vec4 *high, int next, unsigned int flags)
{
    Release(&D_00238AF8[proxy->pool], &proxy->handle);
    proxy->pool = next;
    func_0955E0(&D_00238AF8[next], proxy, low, high, flags);
}

inline void MoveProxy(Proxy *proxy)
{
    Actor *owner = proxy->owner;
    Vec4 low;
    Vec4 high;

    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    Relink(proxy, &low, &high, proxy->next_pool, NodeFlags(owner) | proxy->flags);
}

void func_164A40(Actor *actor)
{
    Brain *brain = actor->brain;
    Walker *walker = actor->walker;

    if (brain->timer >= 0.0f)
        brain->timer -= 1.0f;
    if (brain->linked)
        brain->linked->bits.bit_05 = !actor->bits.bit_09;
    switch (actor->mode) {
    case 1:
        func_02FD88(D_002167C0, walker, actor, D_00228F28, 2);
        MoveProxy(&brain->proxy);
        break;
    case 3: {
        Vec4 position;

        func_019938(&position);
        func_030D70(walker, &position, 0);
        Set(&walker->position, position.x, position.z);
        func_02FD88(D_002167C0, walker, actor, D_00228F28, 0);
        MoveProxy(&brain->proxy);
        break;
    }
    case 2:
    case 4:
    case 5:
    case 6:
        brain->heading = func_0134B0(actor, &walker->turn, &walker->turn_rate, D_00228F34);
        break;
    case 7:
        MoveProxy(&brain->proxy);
        break;
    case 9:
        func_074618(actor, D_00218318);
        if ((actor->flags & 6) == 0 && brain->linked) {
            brain->linked->flags |= 0x40;
            brain->linked->color = actor->color;
        }
        break;
    case 8:
        break;
    }
}
