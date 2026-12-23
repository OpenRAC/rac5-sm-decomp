/* RAC5 role
 * Symbol: func_1C1258
 * Name: SetCreatureState
 * Kind: inferred
 * Subsystem: Enemies / Behavior state
 * Confidence: high
 * Behavior: Clears a mark on the slot of the actor when it leaves state 1,
 *   then enters the new state: starts its animation, stops the movement or
 *   picks a new target point, and sets a timer, random for the pause states.
 *   State 0 continues as state 3 after a random start frame. State 20 leaves
 *   the collision pool and starts an animation from a four byte preset. The
 *   new state number is stored in the actor.
 * Evidence: func_084C98 starts an animation by index, func_08CF40 gives a
 *   random point of a region, func_09D778 removes a node from the pools at
 *   D_0027E978 and D_00271738 holds the preset. The names of the 22 states are
 *   not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C1258; one complete USA placement
 */

/* LEVEL_08.REL:0x1C1258 */
typedef struct Actor Actor;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} SlotOwner;

typedef struct {
    char pad_00[4];
    Vec3 *position;
} PositionSource;

typedef struct {
    float x;
    float z;
    float step_x;
    float step_z;
    void *region;
    char pad_14[8];
    Vec3 velocity;
    char pad_28[8];
    SlotOwner *owner;
    char pad_34[4];
    void *path;
    char pad_3C;
    unsigned char active;
    char pad_3E[2];
    PositionSource *source;
} Steering;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char pool_index;
    char pad_04[0x40];
    float rate;
    int delay;
    unsigned char slot_index;
    unsigned char path_flag;
} State;

typedef struct {
    char pad_00[8];
    float speed;
} Pose;

typedef struct {
    unsigned char animation;
    char pad_01[2];
    unsigned char blend_percent;
} BlendPreset;

typedef struct {
    char pad_00[0x68];
} Pool;

struct Actor {
    char pad_00[0x45];
    unsigned char state;
    unsigned char phase;
    char pad_47;
    Pose *pose;
    char pad_4C[8];
    Steering *steering;
    State *record;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

extern const BlendPreset D_00271738;
extern Pool D_0027E978[];

extern int rand(void);
extern float func_084B98(Actor *actor, unsigned int index);
extern void func_0314D0(Steering *steering, Actor *actor, void *path, unsigned char *flag);
extern void func_084C98(Actor *actor, unsigned int index, float blend, int restart, int loop, float start);
extern void func_08CF40(void *region, Vec3 *point);
extern int func_084DB0(Actor *actor);
extern float func_0849E8(Actor *actor);
extern void func_09D778(Pool *pool, unsigned int handle);
extern void func_21D820(Actor *actor, float scale);
extern void func_07B030(Actor *actor);

static __inline__ void Play(Actor *actor, int index)
{
    func_084C98(actor, index, 0.15f, 0, 1, 0.0f);
}

static __inline__ int RandomInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void FollowPath(Steering *steering, Actor *actor, unsigned char *flag)
{
    func_0314D0(steering, actor, steering->path, flag);
}

static __inline__ void SetPoint(Steering *steering, Vec3 *point)
{
    steering->x = point->x;
    steering->z = point->z;
}

static __inline__ void PickPoint(Steering *steering)
{
    Vec3 point;

    func_08CF40(steering->region, &point);
    SetPoint(steering, &point);
}

static __inline__ void Stop(Steering *steering)
{
    steering->velocity.x = 0.0f;
    steering->velocity.z = 0.0f;
    steering->velocity.y = 0.0f;
    steering->step_x = 0.0f;
    steering->step_z = 0.0f;
}

static __inline__ void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09D778(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_1C1258(Actor *actor, int from, int to)
{
    Steering *steering = actor->steering;
    State *state = actor->record;

    if (from == 1) {
        Slot *slot = &steering->owner->slots[state->slot_index];

        slot->flags &= ~4;
    }
    switch (to) {
    case 0:
        func_084B98(actor, 10);
        actor->timer = RandomInt(60, 90);
        to = 3;
        break;
    case 1:
        FollowPath(steering, actor, &state->path_flag);
        func_084B98(actor, 3);
        break;
    case 3:
        Stop(steering);
        func_084C98(actor, 10, 0.15f, 0, 1, steering->velocity.x);
        actor->timer = RandomInt(60, 90);
        break;
    case 4:
        Play(actor, 11);
        break;
    case 5:
        Play(actor, 16);
        PickPoint(steering);
        actor->timer = RandomInt(60, 90);
        break;
    case 6:
        if (func_084DB0(actor) != 16)
            Play(actor, 16);
        actor->timer = rand() % 30 + 30;
        break;
    case 7:
        Play(actor, 0);
        break;
    case 8:
        Play(actor, 2);
        break;
    case 9:
        actor->timer = 150.0f;
        Stop(steering);
        func_084C98(actor, 3, 0.15f, 0, 1, steering->velocity.x);
        break;
    case 10:
        Play(actor, 4);
        state->rate = steering->velocity.x / (float)(int)(func_0849E8(actor) * 30.0f);
        break;
    case 11:
        Play(actor, 9);
        break;
    case 13:
        Play(actor, 12);
        break;
    case 12:
        Play(actor, 13);
        break;
    case 14:
        Play(actor, 14);
        break;
    case 15:
        Play(actor, 1);
        break;
    case 16:
        Play(actor, 15);
        actor->pose->speed = RandomRange(0.8f, 1.2f);
        break;
    case 17:
        if (func_084DB0(actor) != 3)
            Play(actor, 3);
        SetPoint(steering, steering->source->position);
        break;
    case 18:
        Play(actor, 10);
        break;
    case 19:
        state->delay = 90;
        Play(actor, 5);
        break;
    case 20: {
        BlendPreset preset;

        Release(&D_0027E978[state->pool_index], &state->handle);
        preset = D_00271738;
        actor->flags |= 8;
        actor->phase = 0;
        func_084C98(actor, preset.animation, preset.blend_percent * 0.01f, 0, 1, 0.0f);
        break;
    }
    case 21:
        if (steering->active == 0)
            func_21D820(actor, 0.6f);
        func_07B030(actor);
        break;
    case 2:
        break;
    }
    actor->state = to;
}
