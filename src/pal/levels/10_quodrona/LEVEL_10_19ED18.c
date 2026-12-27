/* RAC5 role
 * Symbol: func_19ED18
 * Name: UpdateGiantMovement
 * Kind: descriptive
 * Subsystem: Characters / Giant Otto boss
 * Confidence: medium
 * Behavior: Advances the actor's timers by one tick and runs the movement
 *   step of its current mode: turning toward the player, steering straight at
 *   the player's position, backing away inside 20 units or approaching beyond
 *   35 units while rising, being pushed along a decaying direction, sinking to
 *   the ground, or being launched along a stored motion with a parabolic
 *   height. It then sets the vertical position to the base height plus the
 *   current height.
 * Evidence: The caller is the update callback of the class OttoGiant.
 *   D_0023E540 plus 0x30 is the position that func_19F240 also steers toward,
 *   func_030D70 keeps a point inside the walk volume, and func_0305C0 steers
 *   with the tuning record D_0022E3B8. The names of the modes and the meaning
 *   of func_0BD728 are still unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1A01C8
 */

/* LEVEL_10.REL:0x1A01C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct Volume Volume;

typedef struct {
    Vec2 target;
    float x_rate;
    float z_rate;
    Volume *volume;
} Steering;

typedef struct {
    char pad_00[0x5C];
    int action;
    float action_timer;
    char pad_64[4];
    float ticks;
    float base_height;
    float mode_ticks;
    float height;
    char pad_78[4];
    Vec4 motion;
    char pad_8C[8];
    float travel_timer;
    float push;
    Vec4 push_direction;
    char pad_AC[0x5C];
    Vec2 heading;
    char pad_110[8];
    int heading_mode;
} State;

typedef struct {
    char pad_00[0x20];
    Vec4 facing;
    Vec4 position;
    char pad_40[5];
    unsigned char mode;
    char pad_46[0xE];
    Steering *steering;
    State *state;
    char pad_5C[0x14];
    float timer;
} Actor;

typedef struct {
    char pad_00[0x30];
    Vec4 position;
} Player;

extern Player D_0023E540;
extern float D_002167C0;
extern float D_0022E388[];
extern float D_0022E3B8[];
extern float D_0022E418[];

extern float func_19F240(Actor *actor);
extern int func_030D70(Steering *steering, Vec4 *position, int check);
extern int func_02FD88(float amount, Steering *steering, Actor *actor, float *tuning, unsigned int flags);
extern int func_07D0E8(Actor *actor, int layer);
extern void func_19D420(Actor *actor, int action, float blend);
extern void func_19EAC8(Actor *actor);
extern int func_0305C0(Steering *steering, Vec4 *position, Vec2 *heading, float *tuning, unsigned int flags);
extern void func_013620(Actor *actor, float *x_rate, float *z_rate, Vec4 *target, float *spring);
extern int func_084E90(Volume *volume, Vec4 *position);
extern void func_19F5F0(Actor *actor);
extern void func_0BD728(void);

static __inline__ void Copy3(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Subtract(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec4 *d, float k, Vec4 *a)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Add(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec4 *d, Vec4 *a, Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Set2(Vec2 *d, float x, float z)
{
    d->x = x;
    d->z = z;
}

static __inline__ void Flatten(Vec2 *d, Vec4 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static __inline__ void FlattenNegated(Vec2 *d, Vec4 *s)
{
    d->x = -s->x;
    d->z = -s->z;
}

static __inline__ Player *GetPlayer(void)
{
    return &D_0023E540;
}

static __inline__ const float *Clamp(const float *x, const float *low, const float *high)
{
    return *x < *low ? low : *high < *x ? high : x;
}

void func_19ED18(Actor *actor)
{
    Vec4 goal;
    Vec4 position;
    Vec4 offset;
    State *state;
    Steering *steering;

    state = actor->state;
    steering = actor->steering;
    actor->timer -= 1.0f;
    state->ticks += 1.0f;
    state->mode_ticks += 1.0f;
    state->action_timer -= 1.0f;
    state->travel_timer -= 1.0f;
    switch (actor->mode) {
    case 1:
    case 2:
        func_19F240(actor);
        break;
    case 3:
        Copy3(&goal, &GetPlayer()->position);
        func_030D70(steering, &goal, 0);
        Set2(&steering->target, goal.x, goal.z);
        func_02FD88(D_002167C0, steering, actor, D_0022E388, 0);
        break;
    case 6:
    case 7:
    case 10:
        if (state->action == 0x1D && func_07D0E8(actor, 0) != 0)
            func_19D420(actor, 0x1E, 0.15f);
        if (func_19F240(actor) > 0.0f) {
            float distance;

            Copy3(&position, &GetPlayer()->position);
            Subtract(&offset, &position, &actor->position);
            distance = offset.x * offset.x + offset.z * offset.z;
            if (distance < 400.0f) {
                if (state->heading_mode != 2) {
                    state->heading_mode = 2;
                    FlattenNegated(&state->heading, &actor->facing);
                }
                func_19EAC8(actor);
            } else if (distance > 1225.0f) {
                if (state->heading_mode != 1) {
                    state->heading_mode = 1;
                    Flatten(&state->heading, &actor->facing);
                }
                func_030D70(steering, &position, 0);
                Set2(&steering->target, position.x, position.z);
                func_0305C0(steering, &actor->position, &state->heading, D_0022E3B8, 0);
            }
        }
        state->height += 0.24f;
        if (state->height >= 7.0f)
            state->height = 7.0f;
        break;
    case 9:
        func_013620(actor, &steering->x_rate, &steering->z_rate, &state->push_direction, D_0022E418);
        state->push -= (0.04444445f * STEP * STEP);
        if (state->push < 0.0f)
            state->push = 0.0f;
        Scale(&position, -state->push, &state->push_direction);
        Add(&actor->position, &actor->position, &position);
        if (steering->volume != 0)
            func_084E90(steering->volume, &actor->position);
        state->height += 0.24f;
        if (state->height >= 7.0f)
            state->height = 7.0f;
        func_19F5F0(actor);
        break;
    case 11:
        func_19F240(actor);
        state->height -= 0.24f;
        if (state->height < 0.0f)
            state->height = 0.0f;
        break;
    case 12: {
        float low;
        float high;
        float fraction;
        float ratio;
        float height;

        func_19F240(actor);
        fraction = actor->timer / 25.0f;
        low = 0.0f;
        high = 1.0f;
        ratio = *Clamp(&fraction, &low, &high);
        height = ratio * 20.0f;
        state->height = height - height * ratio;
        AddScaled(&position, &actor->position, &state->motion, (0.6666667f * STEP));
        func_030D70(steering, &position, 0);
        Copy3(&actor->position, &position);
        break;
    }
    }
    actor->position.y = state->base_height + state->height;
    if (actor->mode != 0 && actor->mode != 13)
        func_0BD728();
}
