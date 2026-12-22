/* RAC5 role
 * Symbol: func_16E838
 * Name: ChangeCreatureState
 * Kind: descriptive
 * Subsystem: Multiplayer / Creature states
 * Confidence: high
 * Behavior: Does nothing when the old and the new state are equal. Otherwise
 *   it stops the motion values, starts the animation of the new state with a
 *   blend of 0.25 seconds and sets what that state needs: a random waiting
 *   time, a random goal in the home or patrol area outside the blocked
 *   regions, or a random animation speed. State 19 sets flag 8 of the object
 *   and takes it out of the collision pool. It stores the new state and then
 *   claims the slot of the object when the state is an action state, or frees
 *   it when it is not. Leaving state 14 sets a timer that depends on the
 *   level.
 * Evidence: LEVEL_17 0x16E148 and 0x16DF40 call it with the old and the new
 *   state. func_0703D8 starts an animation, func_0773E8 returns a random point
 *   of an emitter shape, func_171CB8 tests a point against trigger volumes,
 *   func_086E80 removes a pool node, and func_143BA0 and func_143E48 work on
 *   the 28-byte slots of the owner. What a slot stands for is not established,
 *   and state 19 is only probably the death of the creature.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16E838; one complete USA placement
 */

/* LEVEL_17.REL:0x16E838 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Emitter Emitter;
typedef struct Region Region;

typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} Owner;

typedef struct {
    float goal_x;
    float goal_z;
    int move_x;
    int move_z;
    char pad_10[8];
    Region *blocked;
    int speed;
    int turn;
    int step;
    char pad_28[4];
    Emitter *area;
    Owner *owner;
    Emitter *home;
} Params;

typedef struct {
    char pad_00[0x1C];
    unsigned short node;
    char pad_1E;
    unsigned char pool;
    char pad_20[0x34];
    unsigned char slot;
} Runtime;

typedef struct {
    char pad_00[8];
    float rate;
} Player;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    unsigned char phase;
    char pad_47;
    Player *player;
    char pad_4C[8];
    Params *params;
    Runtime *runtime;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
} Object;

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_001CF6F8[];

extern int rand(void);
extern float func_0242E0(void);
extern void func_065600(Object *object);
extern float func_0702D8(Object *object, unsigned int animation);
extern void func_0703D8(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern int func_0704F0(Object *object);
extern int func_070540(Object *object);
extern void func_0773E8(Emitter *area, Vec3 *out);
extern void func_086E80(Pool *pool, unsigned int index);
extern void func_143BA0(Owner *owner, int slot);
extern void func_143E48(Owner *owner, int slot);
extern void *func_171CB8(Region *region, Vec3 *point);

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void Stop(Params *params)
{
    params->speed = 0;
    params->step = 0;
    params->turn = 0;
    params->move_x = 0;
    params->move_z = 0;
}

static __inline__ void PickGoal(Params *params)
{
    Vec3 point;

    do {
        if (params->home != 0)
            func_0773E8(params->home, &point);
        else
            func_0773E8(params->area, &point);
    } while (func_171CB8(params->blocked, &point) != 0);
    params->goal_x = point.x;
    params->goal_z = point.z;
}

static __inline__ void Unregister(Pool *pool, Runtime *runtime)
{
    if (runtime->node != 0xFFFF) {
        func_086E80(pool, runtime->node);
        runtime->node = 0xFFFF;
    }
}

static __inline__ Slot *GetSlot(Owner *owner, int index)
{
    return &owner->slots[index];
}

void func_16E838(Object *object, unsigned char from, unsigned char to)
{
    Params *params;
    Runtime *runtime;
    int holds;

    if (from == to)
        return;
    params = object->params;
    runtime = object->runtime;
    if (from == 14)
        object->timer = func_0242E0() * 15.0f;
    holds = 0;
    Stop(params);
    switch (to) {
    case 0:
        func_0702D8(object, 6);
        to = 2;
        object->timer = RandomInt(90, 150);
        break;
    case 2:
        func_0703D8(object, 6, 0.25f, 0, 1, 0.0f);
        object->timer = RandomInt(90, 150);
        break;
    case 3:
        PickGoal(params);
        object->timer = RandomInt(90, 150);
        break;
    case 4:
        object->timer = RandomInt(45, 90);
        if (func_0704F0(object) != 11)
            func_0703D8(object, 11, 0.25f, 0, 1, 0.0f);
        break;
    case 5:
        object->timer = RandomBelow(9);
        if (object->timer > 0.0f)
            break;
        to = 6;
        /* fall through */
    case 6:
        func_0703D8(object, 11, 0.25f, 0, 1, 0.0f);
        break;
    case 7:
        func_0703D8(object, 7, 0.25f, 0, 1, 0.0f);
        object->player->rate = RandomRange(0.5f, 1.5f);
        break;
    case 8:
        func_0703D8(object, 9, 0.25f, 0, 1, 0.0f);
        break;
    case 9:
        holds = 1;
        func_0703D8(object, 8, 0.25f, 0, 1, 0.0f);
        break;
    case 10:
        holds = 1;
        func_0703D8(object, 10, 0.25f, 0, 1, 0.0f);
        break;
    case 11:
        holds = 1;
        if (func_0704F0(object) != 11)
            func_0703D8(object, 11, 0.25f, 0, 1, 0.0f);
        break;
    case 12:
        holds = 1;
        func_0703D8(object, 10, 0.25f, 0, 1, 0.0f);
        break;
    case 13:
        holds = 1;
        if (func_0704F0(object) != 11)
            func_0703D8(object, 11, 0.25f, 0, 1, 0.0f);
        break;
    case 14:
        holds = 1;
        func_0703D8(object, 0, 0.25f, 0, 1, 0.0f);
        break;
    case 15:
        holds = 1;
        if (!func_070540(object))
            func_0703D8(object, 6, 0.25f, 0, 1, 0.0f);
        break;
    case 16:
        func_0703D8(object, 10, 0.25f, 0, 1, 0.0f);
        break;
    case 17:
        func_0703D8(object, 5, 0.25f, 0, 1, 0.0f);
        break;
    case 19:
        object->phase = 0;
        func_0703D8(object, 1, 0.25f, 0, 1, 0.0f);
        object->flags |= 8;
        Unregister(&D_001CF6F8[runtime->pool], runtime);
        break;
    case 20:
        func_0703D8(object, 3, 0.25f, 0, 1, 0.0f);
        break;
    case 21:
        func_065600(object);
        break;
    }
    object->state = to;
    if (runtime->slot != 0xFF) {
        if (GetSlot(params->owner, runtime->slot)->flags & 1) {
            if (!holds)
                func_143E48(params->owner, runtime->slot);
        } else {
            if (holds)
                func_143BA0(params->owner, runtime->slot);
        }
    }
}
