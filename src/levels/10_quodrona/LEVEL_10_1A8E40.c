/* RAC5 role
 * Symbol: func_1A8E40
 * Name: EnterActorState
 * Kind: descriptive
 * Subsystem: Enemies / State changes
 * Confidence: medium
 * Behavior: Prepares an actor for the state it is about to enter and then
 *   switches it. State 3 picks a random time and side, starts the matching
 *   turn animation, faces the actor to its target and becomes state 21. States
 *   10, 19, 22 and 24 stop the walker and start a standing animation, state 18
 *   picks a time and the side away from the viewer with a chance of a quarter
 *   to swap it, state 21 starts a turn animation, state 23 moves the walker to
 *   a stored place, state 17 sets a wait of 150 and state 9 grants an amount.
 *   Other states are passed on unchanged.
 * Evidence: func_1E26D0 stores the state at +0x45 of the actor. func_07D258
 *   and func_07D358 start an animation, func_18CB90 activates a linked object
 *   and func_1E0240 scales an amount for an object. The update
 *   LEVEL_10:0x1A9778 of the same class calls this with the states chosen by
 *   LEVEL_10:0x1A93C0. The names of the states are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A8E40; one complete USA placement
 */

/* LEVEL_10.REL:0x1A8E40 */
typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Actor Actor;

typedef struct {
    Vec2 position;
    float turn;
    float turn_rate;
    char pad_10[0xC];
    float unknown_1C;
    float unknown_20;
    float unknown_24;
    char pad_28[0x14];
    Actor *place;
    Actor *target;
    char pad_44[8];
    Actor *linked;
} Walker;

typedef struct {
    char pad_00[0x6B];
    unsigned char animation;
    char pad_6C[4];
    Vec2 heading;
    char pad_78[4];
    unsigned char frames;
    unsigned char left;
    char pad_7E;
    unsigned char wait;
} Brain;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[5];
    unsigned char state;
    unsigned char unknown_46;
    char pad_47[0xD];
    Walker *walker;
    Brain *brain;
};

extern unsigned char *D_001FCFAC;
extern Vec4 D_00220E08;
extern float D_00234298;

extern int rand(void);
extern float sqrtf(float x);
extern Actor *func_003200(void);
extern float func_07D258(Actor *actor, unsigned int animation);
extern void func_07D358(Actor *actor, unsigned int animation, float x, int a, int b, float y);
extern void func_18CB90(Actor *linked);
extern void func_1E0240(Actor *actor, int a, int c, float scale);
extern void func_1E26D0(Actor *actor, unsigned int state);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ int RandomFrames(int low, int range)
{
    return low + rand() % range;
}

static __inline__ int RandomSide(void)
{
    return (rand() >> 30) != 0;
}

static __inline__ void Clear(Vec2 *v)
{
    v->x = 0.0f;
    v->z = 0.0f;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SubtractXZ(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void Subtract2(Vec2 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ float Dot2(const Vec2 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void NormalizeXZ(Vec4 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (scale < 2.3841858e-7f)
        return;
    length = Sqrt(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void Orient(Actor *actor)
{
    NormalizeXZ(&actor->forward);
    Copy(&actor->up, &D_00220E08);
    Cross(&actor->right, &actor->up, &actor->forward);
}

static __inline__ void Reset(float *value)
{
    *value = 0.0f;
}

static __inline__ void Stop(Walker *walker)
{
    Reset(&walker->turn_rate);
    Reset(&walker->unknown_1C);
    Reset(&walker->unknown_24);
    Reset(&walker->unknown_20);
    walker->turn = 0.0f;
}

static __inline__ void Stand(Actor *actor, Brain *brain, int animation, float blend)
{
    Clear(&brain->heading);
    brain->animation = animation;
    func_07D358(actor, animation, blend, 0, 1, 0.0f);
}

static __inline__ void ChooseSide(Brain *brain)
{
    int left;

    brain->frames = RandomFrames(45, 30);
    left = RandomSide();
    brain->left = left;
    if (left)
        brain->animation = 9;
    else
        brain->animation = 10;
}

void func_1A8E40(Actor *actor, int state)
{
    Walker *walker = actor->walker;
    Brain *brain = actor->brain;

    switch (state) {
    case 3:
        ChooseSide(brain);
        func_07D258(actor, brain->animation);
        actor->forward.y = 0.0f;
        SubtractXZ(&actor->forward, &walker->target->position, &actor->position);
        Orient(actor);
        state = 21;
        break;
    case 10:
        Stop(walker);
        Stand(actor, brain, 4, D_00234298);
        break;
    case 18:
        brain->frames = RandomFrames(22, 8);
        if (actor->state != 18) {
            Actor *hero = func_003200();
            Vec2 offset;

            Subtract2(&offset, &actor->position, &hero->position);
            brain->left = Dot2(&offset, &hero->right) < 0.0f;
            if (Random() <= 0.25f)
                brain->left ^= 1;
        }
        break;
    case 17:
        brain->wait = 150;
        break;
    case 24:
        func_18CB90(walker->linked);
        /* fall through */
    case 19:
    case 22:
        Stop(walker);
        Stand(actor, brain, 8, D_00234298);
        actor->unknown_46 = 0;
        break;
    case 21:
        ChooseSide(brain);
        func_07D358(actor, brain->animation, D_00234298, 0, 1, 0.0f);
        break;
    case 23:
        walker->position.x = walker->place->position.x;
        walker->position.z = walker->place->position.z;
        break;
    case 9:
        func_1E0240(actor, *(int *)(D_001FCFAC + 0x13730), 32, 0.2f);
        break;
    }
    func_1E26D0(actor, state);
}
