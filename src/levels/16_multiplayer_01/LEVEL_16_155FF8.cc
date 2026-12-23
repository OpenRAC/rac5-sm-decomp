/* RAC5 role
 * Symbol: func_155FF8
 * Name: EnterRobotState
 * Kind: inferred
 * Subsystem: Multiplayer / Robot AI
 * Confidence: medium
 * Behavior: Changes the state of a multiplayer robot. The same state is
 *   ignored. Each new state starts its animation and sets its timers: random
 *   waits, a faster walk, a goal point away from the target, a retreat point
 *   behind the robot, the aim point at the target's height, or a shot when
 *   both muzzles see the target. Without a free line of sight it changes to
 *   state 17 instead of 15.
 * Evidence: The state byte at 0x45, the target pointer at 0x50 and the flags
 *   at 0x0C are used the same way in its accepted siblings; func_0247D0 is the
 *   accepted line test between two points, func_156DE8 finds a random point
 *   around the actor and func_02E968 moves a goal point into its volume. The
 *   class name is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x155FF8; one complete USA placement
 */

/* LEVEL_16.REL:0x155FF8 */
typedef struct Vec2 {
    float x, y;
} Vec2;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Sound Sound;

typedef struct Goal {
    float x;
    float z;
    float speed_x;
    float speed_z;
    char pad10[0xC];
    float f1C;
    float f20;
    float f24;
} Goal;

typedef struct Info {
    void *owner;
    Goal goal;
    char pad2C[8];
    float speed;
    char pad38;
    unsigned char step;
} Info;

typedef struct Hero {
    char pad000[0x2E0];
    float height;
} Hero;

typedef struct HeroRef {
    Hero *hero;
} HeroRef;

typedef struct Target {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x1C];
    HeroRef *ref;
} Target;

typedef struct State {
    char pad00[0xC];
    short flags;
    char pad0E[0x2A];
    Vec3 aim;
    char pad44[0xC];
    Target *target;
    char pad54[0x10];
    Sound *sound;
    char pad68[8];
    unsigned char fired;
} State;

typedef struct Node {
    char pad00[8];
    float rate;
} Node;

typedef struct Actor {
    char pad00[0x20];
    Vec4 front;
    Vec4 pos;
    char pad40[5];
    unsigned char state;
    unsigned char phase;
    char pad47;
    Node *node;
    char pad4C[8];
    Info *info;
    State *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
} Actor;

extern "C" int rand(void);
extern "C" void SND_StopPositionalSound(Sound *sound, int now) __asm__("SND_StopPositionalSound__FP14SND_Positionalb");
extern "C" int func_0247D0(Vec3 *from, Vec3 *to);
extern "C" int func_02E968(Goal *goal, Vec4 *pos, int check);
extern "C" void func_06FCA8(Actor *actor, unsigned int animation, float blend, int c, int d, float start);
extern "C" int func_06FDC0(Actor *actor);
extern "C" void func_1044F0(Vec3 *out, Actor *matrix, Vec3 *in);
extern "C" void func_156DE8(float low, float high, Actor *actor, Vec4 *out);

static inline float RandF(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.6566128730773926e-10f * range + low;
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy4(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline float GetHeight(Target *target)
{
    return target->ref->hero->height + 0.6f;
}

static inline unsigned char CanSee(State *data, Vec3 *from, Vec3 *to)
{
    unsigned char seen;

    data->flags |= 8;
    seen = func_0247D0(from, to);
    data->flags &= ~8;
    return seen;
}

static inline void ResetGoal(Goal *goal)
{
    goal->f1C = 0.0f;
    goal->f24 = 0.0f;
    goal->f20 = 0.0f;
    goal->speed_x = 0.0f;
    goal->speed_z = 0.0f;
}

extern "C" void func_155FF8(Actor *actor, int state)
{
    Info *info = actor->info;
    State *data = actor->data;

    if (state == actor->state)
        return;
    if (state != 19)
        data->fired = 0;
    switch (state) {
    case 10:
        actor->timer = RandF(2.0f, 4.0f);
        func_06FCA8(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 11:
        func_06FCA8(actor, 13, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        info->speed *= 1.5f;
        func_06FCA8(actor, 14, 0.125f, 0, 1, 0.0f);
        actor->node->rate = RandF(0.8f, 1.2f);
        break;
    case 13:
        if (func_06FDC0(actor) != 5)
            func_06FCA8(actor, 5, 0.05f, 0, 1, 0.0f);
        break;
    case 15: {
        Vec3 muzzle;
        Vec3 target;

        muzzle.x = -0.608f;
        muzzle.y = 1.304f;
        muzzle.z = 1.149f;
        func_1044F0(&muzzle, actor, &muzzle);
        Copy(&target, &data->target->pos);
        target.y = GetHeight(data->target);
        if (CanSee(data, &muzzle, &target)) {
            muzzle.x = 0.588f;
            muzzle.y = 1.274f;
            muzzle.z = 1.149f;
            func_1044F0(&muzzle, actor, &muzzle);
            if (CanSee(data, &muzzle, &target)) {
                func_06FCA8(actor, 0, 0.125f, 0, 1, 0.0f);
                break;
            }
        }
        actor->state = 15;
        func_155FF8(actor, 17);
        return;
    }
    case 16:
        Copy(&data->aim, &data->target->pos);
        data->aim.y = GetHeight(data->target);
        info->step = 0;
        func_06FCA8(actor, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 18:
        func_06FCA8(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 17: {
        Vec4 point;
        float blend;

        func_156DE8(2.5f, 4.0f, actor, &point);
        info->goal.x = point.x;
        info->goal.z = point.z;
        actor->timer = 1.0f;
        blend = 0.125f;
        if (actor->state == 19)
            blend = 0.5f;
        func_06FCA8(actor, 5, blend, 0, 1, 0.0f);
        break;
    }
    case 19:
        actor->phase = 0;
        func_06FCA8(actor, 7, 0.125f, 0, 1, 0.0f);
        break;
    case 20:
        func_06FCA8(actor, 17, 0.125f, 0, 1, 0.0f);
        actor->timer = 2.0f;
        break;
    case 21:
        if (actor->state != 6)
            func_06FCA8(actor, 12, 0.125f, 0, 1, 0.0f);
        break;
    case 22:
        SND_StopPositionalSound(data->sound, 1);
        actor->flags |= 8;
        if (rand() & 1)
            func_06FCA8(actor, 11, 0.125f, 0, 1, 0.0f);
        else
            func_06FCA8(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 23:
        actor->timer = 3.0f;
        func_06FCA8(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 24:
        func_06FCA8(actor, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 31:
        func_06FCA8(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 32: {
        Goal *goal = &info->goal;
        Vec2 offset;
        Vec4 pos;

        info->step = 0;
        ResetGoal(goal);
        offset.x = actor->front.x * -3.0f;
        offset.y = actor->front.z * -3.0f;
        Copy4(&pos, &actor->pos);
        pos.x += offset.x;
        pos.z += offset.y;
        func_02E968(goal, &pos, 1);
        goal->x = pos.x;
        goal->z = pos.z;
        actor->timer = 0.0f;
        func_06FCA8(actor, 1, 0.125f, 0, 1, actor->timer);
        break;
    }
    }
    actor->state = state;
}
