/* RAC5 role
 * Symbol: func_1C13C0
 * Name: UpdateTrainingBot
 * Kind: descriptive
 * Subsystem: Enemies / TrainingBot
 * Confidence: high
 * Behavior: Runs one frame of the training bot. It removes a finished bot,
 *   counts down a delay and dispatches on the state byte from 0 to 15. Most
 *   states call their own handler. State 5 walks the path of the bot, clears a
 *   flag of its slot at the end of the path and asks for the next state; state
 *   12 takes a limited number of steps until its slot is marked; states 9, 11
 *   and 15 wait for the end of an animation. States 5 and 12 also move the
 *   collision proxy. It ends by setting the look weight to -1 and returns
 *   nothing.
 * Evidence: The class table names this body TrainingBot::update. func_1C1E90
 *   is the state change of the same class, func_1C3630 returns the next state,
 *   func_031268 advances along the path held by the walker, func_02FE68 steps
 *   by mode, func_07CAB8 tests the animation, and func_095270 inserts the box
 *   into the grid at D_0022F6F8.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C13C0; one complete USA placement
 */

/* LEVEL_01.REL:0x1C13C0 */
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
    char pad00[0x18];
    unsigned char flags;
    unsigned char marked;
    char pad1A[2];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Group;

typedef struct {
    char pad00[0x30];
    Group *group;
    char pad34[4];
    struct Path *path;
} Walker;

typedef struct {
    char pad00[0xC];
    float weight;
    Proxy proxy;
    char pad34[0x48];
    int delay;
    short steps;
    char pad82[2];
    unsigned char slot;
    char pad85[2];
    unsigned char point;
    unsigned char finished;
} Brain;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char state;
    char pad46[0xE];
    Walker *walker;
    Brain *brain;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    unsigned char c[4];
} Color;

typedef struct {
    char pad00[0x68];
} Pool;

extern "C" {
extern float D_0020D840;
extern float D_00229510[];
extern Color D_002295C0;
extern Pool D_0022F6F8[];

extern int func_02FE68(float amount, Walker *walker, Actor *actor, float *tuning, unsigned int flags);
extern int func_031268(Walker *walker, Actor *actor, float *tuning, struct Path *path, unsigned char *point, Color color, int flags);
extern void func_07C670(Actor *actor, int notify);
extern int func_07CAB8(Actor *actor, int mode);
extern void func_095270(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_095858(Pool *pool, unsigned int handle);
extern int func_1C1DF8(Actor *actor);
extern void func_1C1E90(Actor *actor, unsigned char from, unsigned char to);
extern void func_1C2358(Actor *actor);
extern void func_1C24E0(Actor *actor);
extern void func_1C2888(Actor *actor);
extern void func_1C2AD0(Actor *actor);
extern void func_1C2B38(Actor *actor);
extern void func_1C2B80(Actor *actor);
extern void func_1C2D98(Actor *actor);
extern void func_1C2F78(Actor *actor);
extern void func_1C3210(Actor *actor);
extern void func_1C32F0(Actor *actor);
extern void func_1C33F0(Actor *actor);
extern int func_1C3630(Actor *actor);
void func_1C13C0(Actor *actor);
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
        func_095858(pool, *handle);
        *handle = 0xFFFF;
    }
}

inline void Relink(Proxy *proxy, Vec4 *low, Vec4 *high, int next, unsigned int flags)
{
    Release(&D_0022F6F8[proxy->pool], &proxy->handle);
    proxy->pool = next;
    func_095270(&D_0022F6F8[next], proxy, low, high, flags);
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

inline Slot *GetSlot(Group *group, int index)
{
    return &group->slots[index];
}

inline void SetState(Actor *actor, unsigned char state)
{
    func_1C1E90(actor, actor->state, state);
}

void func_1C13C0(Actor *actor)
{
    Brain *brain = actor->brain;
    Walker *walker = actor->walker;

    if (brain->finished) {
        func_07C670(actor, 1);
        return;
    }
    if (brain->delay)
        brain->delay--;
    switch (actor->state) {
    case 0:
        func_1C2358(actor);
        break;
    case 1:
        func_1C24E0(actor);
        break;
    case 2:
        func_1C2888(actor);
        break;
    case 3:
        func_1C2AD0(actor);
        break;
    case 4:
        func_1C2B38(actor);
        break;
    case 5:
        if (func_031268(walker, actor, D_00229510, walker->path, &brain->point, D_002295C0, 0x40)) {
            if (walker->group)
                GetSlot(walker->group, brain->slot)->flags &= ~4;
            SetState(actor, func_1C3630(actor));
        }
        MoveProxy(&brain->proxy);
        break;
    case 6:
        func_1C2B80(actor);
        break;
    case 7:
        func_1C2D98(actor);
        break;
    case 8:
        func_1C2F78(actor);
        break;
    case 9:
        SetState(actor, func_1C3630(actor));
        break;
    case 10:
        func_1C3210(actor);
        break;
    case 11:
        if (func_07CAB8(actor, 0)) {
            if (func_1C1DF8(actor))
                SetState(actor, func_1C3630(actor));
            else
                SetState(actor, 12);
        }
        break;
    case 12:
        brain->steps--;
        if (func_1C1DF8(actor)) {
            SetState(actor, func_1C3630(actor));
        } else if (brain->steps > 0 && GetSlot(walker->group, brain->slot)->marked != 1) {
            int result = func_02FE68(D_0020D840, walker, actor, D_00229510, 0);

            MoveProxy(&brain->proxy);
            if (result != 1)
                SetState(actor, 0);
        } else {
            SetState(actor, 0);
        }
        break;
    case 14:
        func_1C32F0(actor);
        break;
    case 13:
        func_1C33F0(actor);
        break;
    case 15:
        if (func_07CAB8(actor, 0))
            brain->finished = 1;
        break;
    }
    brain->weight = -1.0f;
}
