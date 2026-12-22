/* RAC5 role
 * Symbol: func_199AB0
 * Name: SetActorState
 * Kind: descriptive
 * Subsystem: Dayni Moon / Actor states
 * Confidence: high
 * Behavior: Moves an actor from one state to another and does nothing when
 *   both are the same. Leaving state 6 sets a random timer in the proxy
 *   record. Each of the thirteen new states starts its own animation, and some
 *   also clear the movement values, pick a random goal point in the actor's
 *   area, set a random countdown or animation speed, release the collision
 *   proxy, or free the actor. State 0 is stored as state 2; all others are
 *   stored as given.
 * Evidence: The update LEVEL_08_199EA0 and the event handler LEVEL_08_1992C8
 *   call it with the actor, the byte at 0x45 and the new state. func_084C98
 *   starts an animation, func_084DB0 returns the current one, func_08CF40
 *   picks a random point in an emitter shape and func_09D778 removes a proxy
 *   from a grid. The actor is probably the ram whose setup follows in the
 *   module, which is not proven here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x199AB0; one complete USA placement
 */

/* LEVEL_08.REL:0x199AB0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char animation;
    unsigned char pad01[2];
    unsigned char blend;
} Reaction;

typedef struct {
    char pad00[8];
    float speed;
} Animator;

typedef struct Emitter Emitter;

typedef struct {
    float goal_x;
    float goal_z;
    float turn;
    float turn_rate;
    char pad10[0x1C - 0x10];
    float time;
    float speed;
    float steer;
    char pad28[8];
    Emitter *area;
} Drive;

typedef struct {
    unsigned short handle;
    unsigned char pad02;
    unsigned char grid;
    char pad04[0x40];
    short timer;
} Proxy;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    unsigned char progress;
    char pad47;
    Animator *animator;
    char pad4C[8];
    Drive *drive;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float countdown;
} Object;

typedef struct {
    char pad00[0x68];
} Grid;

extern Reaction D_0026D848;
extern Grid D_0027E978[];

extern int rand(void);
extern void func_07B030(Object *object);
extern float func_084B98(Object *object, unsigned int animation);
extern void func_084C98(Object *object, unsigned int animation, float blend, int a, int b, float time);
extern int func_084DB0(Object *object);
extern void func_08CF40(Emitter *area, Vec3 *out);
extern void func_09D778(Grid *grid, unsigned int handle);
extern void func_1997D0(Object *object);
extern void func_21D820(Object *object, float scale);

static __inline__ int RandomInt(int low, int count)
{
    return rand() % count + low;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void ReleaseHandle(Grid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09D778(grid, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void Release(Proxy *proxy)
{
    ReleaseHandle(&D_0027E978[proxy->grid], &proxy->handle);
}

static __inline__ void PickGoal(Drive *drive)
{
    Vec3 position;

    func_08CF40(drive->area, &position);
    drive->goal_x = position.x;
    drive->goal_z = position.z;
}

void func_199AB0(Object *object, unsigned char state, unsigned char next)
{
    Drive *drive = object->drive;
    Proxy *proxy = object->proxy;

    if (next == state)
        return;
    if (state == 6)
        proxy->timer = rand() % 60 + 120;
    switch (next) {
    case 0:
        func_084B98(object, 9);
        object->countdown = RandomInt(60, 30);
        next = 2;
        break;
    case 2:
        drive->time = 0.0f;
        drive->steer = 0.0f;
        drive->speed = 0.0f;
        drive->turn = 0.0f;
        drive->turn_rate = 0.0f;
        func_084C98(object, 9, 0.15f, 0, 1, drive->time);
        object->countdown = RandomInt(60, 30);
        break;
    case 3:
        func_084C98(object, 10, 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        func_084C98(object, 11, 0.15f, 0, 1, 0.0f);
        PickGoal(drive);
        object->countdown = RandomInt(60, 30);
        break;
    case 5:
        object->countdown = RandomInt(30, 30);
        if (func_084DB0(object) != 11)
            func_084C98(object, 11, 0.15f, 0, 1, 0.0f);
        break;
    case 6:
        func_084C98(object, 0, 0.15f, 0, 1, 0.0f);
        object->animator->speed = RandomFloat(0.5f, 1.5f);
        break;
    case 9:
        func_084C98(object, 7, 0.15f, 0, 1, 0.0f);
        func_1997D0(object);
        break;
    case 10:
        func_084C98(object, 8, 0.15f, 0, 1, 0.0f);
        object->animator->speed = RandomFloat(0.8f, 1.2f);
        break;
    case 11: {
        Reaction reaction;

        Release(proxy);
        reaction = D_0026D848;
        object->progress = 0;
        object->flags |= 8;
        func_084C98(object, reaction.animation, reaction.blend * 0.01f, 0, 1, 0.0f);
        func_1997D0(object);
        break;
    }
    case 7:
        if (func_084DB0(object) != 11)
            func_084C98(object, 11, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        object->countdown = 0.0f;
        func_084C98(object, 1, 0.15f, 0, 1, object->countdown);
        break;
    case 12:
        func_21D820(object, 0.1f);
        func_07B030(object);
        break;
    case 1:
        break;
    }
    object->state = next;
}
