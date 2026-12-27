/* RAC5 role
 * Symbol: func_14AC80
 * Name: AgentOfDoom_RunState
 * Kind: descriptive
 * Subsystem: Allies / AgentOfDoom
 * Confidence: high
 * Behavior: Runs the handler of the state in the byte at 0x45. State 0 waits
 *   on a timer and then starts to walk or to jump, state 1 walks to the home
 *   point, state 2 moves along a jump curve above the home point and lands,
 *   state 3 waits for the end of the landing, state 4 follows the player or
 *   leaves for another state, and the other states call one routine each.
 *   States 0 and 2 also keep the actor on a moving ground object and enter it
 *   into the collision grid.
 * Evidence: The update callback of AgentOfDoom at 0x1395A0 calls this
 *   function with the object and its state record. func_14B7E8 returns the
 *   next state and func_14BA58 enters it, func_14D028 moves the actor to a
 *   point, func_139898 applies the matrix of the ground object, and
 *   func_09D490 enters a node into the grid table D_0027E978. That D_002843D0
 *   is the player is inferred from its use as the point to follow.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x14BF58
 */

/* LEVEL_08.REL:0x14BF58 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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

typedef struct {
    Vec4 axes[3];
    Vec3 pos;
    float w;
} Matrix;

typedef struct Actor {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char shape;
    unsigned char state;
    unsigned char variant;
    char pad47[0x1D];
    int flags;
} Actor;

typedef struct State {
    struct State *next;
    char pad04[0x0B];
    unsigned char large;
    Actor *owner;
    struct State **previous;
    char pad18[0x10];
    Vec3 up;
    char pad34[0x28];
    int command;
    Vec3 home;
    char pad6C[4];
    int timer;
    Actor *ground;
    char groundFrame[0x30];
    char localFrame[0x40];
    unsigned int extraBits;
} State;

extern Pool D_0027E978[];
extern float D_002652B8[];
extern float D_002652F8[];
extern Matrix D_002843D0;

extern "C" int rand(void);
extern "C" int func_14B7E8(Actor *actor);
extern "C" void func_14BA58(Actor *actor, unsigned char state, int force);
extern "C" void func_139898(Actor *out, void *pose, Actor *object);
extern "C" void func_134E80(void *dst, Actor *src);
extern "C" int func_089D30(Vec4 *low, Vec4 *high, Actor *owner);
extern "C" void func_09D490(Pool *pool, State *node, Vec4 *low, Vec4 *high, unsigned int bits);
extern "C" int func_14D028(Actor *actor, Vec3 *target, float *steering);
extern "C" int func_084DB0(Actor *actor);
extern "C" float func_084A18(Actor *actor);
extern "C" void func_14CFA8(Actor *actor);
extern "C" int func_084A40(Actor *actor, int flag);
extern "C" void func_084C98(Actor *actor, unsigned int animation, float blend, int c, int d, float start);
extern "C" void func_14C038(Actor *actor);
extern "C" void func_14C320(Actor *actor);
extern "C" void func_14C920(Actor *actor);
extern "C" void func_14CBF8(Actor *actor);
extern "C" void func_14AAF0(Actor *actor, State *state);
extern "C" void func_14D508(Actor *actor);

static inline void Vec3_Copy(Vec3 *r, Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static inline void Vec3_AddScaled(Vec3 *r, Vec3 *a, Vec3 *b, float s)
{
    r->x = a->x + b->x * s;
    r->y = a->y + b->y * s;
    r->z = a->z + b->z * s;
}

static inline unsigned int ProxyBits(Actor *actor)
{
    Model *model = actor->model;
    Shape *shape = model->shapes + actor->shape;
    unsigned int base = actor->flags & 0x1420;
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
    if (((unsigned int)actor->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void Unlink(State *node)
{
    if (node->previous) {
        *node->previous = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Insert(State *node, Vec4 *low, Vec4 *high, unsigned int bits, unsigned int large)
{
    Unlink(node);
    node->large = large;
    func_09D490(&D_0027E978[large], node, low, high, bits);
}

static inline void UpdateProxy(State *node, unsigned int bits)
{
    Vec4 low;
    Vec4 high;

    if (func_089D30(&low, &high, node->owner))
        Insert(node, &low, &high, bits, IsLarge(&low, &high));
    else
        Unlink(node);
}

static inline void FollowGround(Actor *actor, State *state)
{
    func_139898(actor, state->localFrame, state->ground);
    func_134E80(state->groundFrame, state->ground);
}

static inline bool CanLeave(int command)
{
    return command == 0 || command == 1 || command == 5 || command == 6;
}

static inline Vec3 *GetPosition(Matrix *matrix)
{
    return &matrix->pos;
}

extern "C" void func_14AC80(Actor *actor, State *state)
{
    switch (actor->state) {
    case 0: {
        int next = func_14B7E8(actor);

        if (next == 0) {
            if (state->timer == 0) {
                if (state->ground)
                    func_14BA58(actor, 2, 0);
                else
                    func_14BA58(actor, (rand() >> 30) ? 1 : 2, 0);
            } else {
                state->timer--;
            }
        } else {
            func_14BA58(actor, next, 0);
        }
        if (state->ground) {
            FollowGround(actor, state);
            UpdateProxy(state, ProxyBits(actor) | state->extraBits);
        }
        break;
    }
    case 1: {
        int next = func_14B7E8(actor);

        if (next == 0 && state->timer > 0) {
            state->timer--;
            if (func_14D028(actor, &state->home, D_002652B8))
                func_14BA58(actor, 0, 0);
        } else {
            func_14BA58(actor, next, 0);
        }
        break;
    }
    case 2: {
        float height;

        if (func_084DB0(actor) == 5 && func_084A18(actor) < 0.33333334f) {
            func_14CFA8(actor);
            break;
        }
        state->timer++;
        height = state->timer * (0.12472192f * STEP) - state->timer * state->timer * (0.0055555562f * STEP * STEP);
        if (height <= 0.0f) {
            Vec3_Copy(&actor->pos, &state->home);
            func_14BA58(actor, 3, 0);
        } else {
            Vec3_AddScaled(&actor->pos, &state->home, &state->up, height);
            if (actor->variant == 0 && func_084A40(actor, 0))
                func_084C98(actor, 6, 0.15f, 0, 1, 0.0f);
        }
        if (state->ground)
            FollowGround(actor, state);
        UpdateProxy(state, ProxyBits(actor) | state->extraBits);
        break;
    }
    case 3:
        func_14CFA8(actor);
        if (func_084A40(actor, 0))
            func_14BA58(actor, func_14B7E8(actor), 0);
        break;
    case 4: {
        int next = func_14B7E8(actor);

        if (next == 4 || !CanLeave(state->command))
            func_14D028(actor, GetPosition(&D_002843D0), D_002652F8);
        else
            func_14BA58(actor, next, 0);
        break;
    }
    case 5:
        func_14C038(actor);
        break;
    case 7:
        func_14C320(actor);
        break;
    case 8:
        func_14C920(actor);
        break;
    case 9:
        func_14CBF8(actor);
        break;
    case 10:
        func_14AAF0(actor, state);
        func_14D508(actor);
        break;
    }
}
