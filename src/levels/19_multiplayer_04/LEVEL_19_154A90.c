/* RAC5 role
 * Symbol: func_154A90
 * Name: ChangeCreatureState
 * Kind: descriptive
 * Subsystem: Multiplayer / Creature states
 * Confidence: high
 * Behavior: Enters a new action state and stores its number in the object.
 *   Each state starts its own animation, in most cases with a blend of 0.15
 *   seconds. The idle and wander states also stop the motion values or pick a
 *   random goal inside the area of the creature, and set the timer to a random
 *   time of one to three seconds. State 20 takes the object out of the
 *   collision pool, picks its animation from a small table and sets flag 8 of
 *   the object, and state 0 starts its animation at a random time and
 *   continues as state 3.
 * Evidence: The callers in LEVEL_19 pass the old and the new state, for
 *   example 0x154EA8 and 0x155138. func_06FE08 starts an animation and
 *   func_06FD08 starts one at a random time, func_076E58 returns a random
 *   point of an emitter shape, func_0868F0 removes a pool node and func_065030
 *   frees the object. State 20 is probably the death of the creature; the
 *   names of the other states are not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x154A90; one complete USA placement
 */

/* LEVEL_19.REL:0x154A90 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Emitter Emitter;

typedef struct {
    float goal_x;
    float goal_z;
    int move_x;
    int move_z;
    Emitter *area;
    char pad_14[8];
    float speed;
    int turn;
    int step;
} Params;

typedef struct {
    unsigned short node;
    char pad_02;
    unsigned char pool;
    char pad_04[0x3C];
    int hits;
    char pad_44[4];
    float slowdown;
    int delay;
} Runtime;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    unsigned char phase;
    char pad_47[0xD];
    Params *params;
    Runtime *runtime;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
} Object;

typedef struct {
    char pad_00[0x68];
} Pool;

typedef struct {
    unsigned char animations[3];
    unsigned char blend;
} DeathSet;

extern DeathSet D_001D59F0;
extern Pool D_001DE578[];

extern int rand(void);
extern void func_065030(Object *object);
extern float func_06FB60(Object *object);
extern float func_06FD08(Object *object, unsigned int animation);
extern void func_06FE08(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern int func_06FF20(Object *object);
extern void func_076E58(Emitter *area, Vec3 *out);
extern void func_0868F0(Pool *pool, unsigned int index);

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ void PickGoal(Params *params)
{
    Vec3 point;

    func_076E58(params->area, &point);
    params->goal_x = point.x;
    params->goal_z = point.z;
}

static __inline__ void Stop(Params *params)
{
    params->speed = 0.0f;
    params->step = 0;
    params->turn = 0;
    params->move_x = 0;
    params->move_z = 0;
}

static __inline__ void Unregister(Pool *pool, Runtime *runtime)
{
    if (runtime->node != 0xFFFF) {
        func_0868F0(pool, runtime->node);
        runtime->node = 0xFFFF;
    }
}

static __inline__ void Die(Object *object)
{
    DeathSet set = D_001D59F0;

    object->phase = 0;
    object->flags |= 8;
    func_06FE08(object, set.animations[0], (float)set.blend * 0.01f, 0, 1, 0.0f);
}

void func_154A90(Object *object, int from, unsigned int to)
{
    Params *params = object->params;
    Runtime *runtime = object->runtime;

    switch (to) {
    case 0:
        func_06FD08(object, 10);
        to = 3;
        object->timer = RandomInt(60, 90);
        runtime->hits = 0;
        break;
    case 3:
        Stop(params);
        func_06FE08(object, 10, 0.15f, 0, 1, params->speed);
        object->timer = RandomInt(60, 90);
        runtime->hits = 0;
        break;
    case 4:
        func_06FE08(object, 11, 0.15f, 0, 1, 0.0f);
        runtime->hits = 0;
        break;
    case 5:
        func_06FE08(object, 16, 0.15f, 0, 1, 0.0f);
        PickGoal(params);
        object->timer = RandomInt(60, 90);
        runtime->hits = 0;
        break;
    case 6:
        if (func_06FF20(object) != 16)
            func_06FE08(object, 16, 0.15f, 0, 1, 0.0f);
        object->timer = RandomInt(30, 60);
        runtime->hits = 0;
        break;
    case 7:
        func_06FE08(object, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        func_06FE08(object, 2, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        object->timer = 150.0f;
        Stop(params);
        func_06FE08(object, 3, 0.15f, 0, 1, params->speed);
        break;
    case 10:
        func_06FE08(object, 4, 0.15f, 0, 1, 0.0f);
        runtime->slowdown = params->speed / (float)(int)(func_06FB60(object) * 30.0f);
        break;
    case 11:
        func_06FE08(object, 9, 0.15f, 0, 1, 0.0f);
        break;
    case 13:
        func_06FE08(object, 12, 0.15f, 0, 1, 0.0f);
        break;
    case 12:
        func_06FE08(object, 13, 0.15f, 0, 1, 0.0f);
        break;
    case 14:
        func_06FE08(object, 14, 0.15f, 0, 1, 0.0f);
        break;
    case 15:
        func_06FE08(object, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 19:
        runtime->delay = 90;
        func_06FE08(object, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 20:
        Unregister(&D_001DE578[runtime->pool], runtime);
        Die(object);
        break;
    case 21:
        func_065030(object);
        break;
    }
    object->state = to;
}
