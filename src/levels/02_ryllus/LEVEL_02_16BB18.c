/* RAC5 role
 * Symbol: func_16BB18
 * Name: RespawnPoolActors
 * Kind: descriptive
 * Subsystem: Level objects / Actor pool
 * Confidence: medium
 * Behavior: Goes through the eight actors of the pool. For each one that is
 *   switched off it counts frames, and after 150 frames it switches the actor
 *   on again, updates the use count of its model and restarts it with
 *   func_169208. It then looks for the spawn point with the highest path
 *   position that is still a margin behind the path position of the player and
 *   beyond that of the home position, copies that point or the home position
 *   to the actor and sets its motion to the new place.
 * Evidence: LEVEL_02 0x16C088, the update of ClankBotController, calls it
 *   each frame. func_034758 and func_034880 return the index of the nearest
 *   path point for a position, func_034688 places a motion record on the path,
 *   and D_0024C650 is the player record used in that caller. What the actors
 *   are is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16BB18; one complete USA placement
 */

/* LEVEL_02.REL:0x16BB18 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x40];
    unsigned short active_count;
} Model;

typedef struct {
    char pad_00[0x2C];
    unsigned char node;
} Motion;

typedef struct {
    Vec4 home;
    char pad_10[0x10];
    Motion motion;
} Params;

typedef struct {
    char pad_00[0x30];
    Vec4 position;
    Model *model;
    char pad_44[0x10];
    Params *params;
    char pad_58[0xC];
    int flags;
} Actor;

typedef struct {
    Actor *owner;
    char pad_04[0x18];
} Slot;

typedef struct {
    Slot slots[8];
    unsigned int timers[8];
    char pad_100[0xF];
    unsigned char margin;
    char pad_110;
    unsigned char point_count;
    char pad_112[0xE];
    Vec4 points[1];
} State;

typedef struct {
    char pad_00[0x54];
    State *state;
} Object;

typedef struct {
    char pad_00[0x30];
    Vec4 position;
} Player;

extern Player D_0024C650;

extern void func_169208(Actor *actor, int mode);
extern int func_034758(Motion *motion, Vec4 *position);
extern int func_034880(Motion *motion, Vec4 *position, unsigned char *last);
extern unsigned char func_034688(Motion *motion, Vec4 *position, int flag);

static __inline__ void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ Player *GetPlayer(void)
{
    return &D_0024C650;
}

static __inline__ void SetActive(Actor *actor, int active)
{
    if ((actor->flags & 1) != active) {
        if (actor->model != 0)
            actor->model->active_count++;
    }
    actor->flags |= 1;
}

static __inline__ void Place(State *state, Params *params, Actor *actor)
{
    int goal = func_034758(&params->motion, &GetPlayer()->position);
    int nearest = func_034880(&params->motion, &params->home, 0);

    if (goal - state->margin >= nearest) {
        int farthest = -1;
        signed char best = -1;
        unsigned int i;

        for (i = 0; i < state->point_count; i++) {
            int node = func_034880(&params->motion, &state->points[i], 0);

            if (node > farthest && goal - state->margin >= node) {
                farthest = node;
                best = i;
            }
        }
        if (best != -1 && farthest > nearest)
            Copy(&actor->position, &state->points[best]);
        else
            Copy(&actor->position, &params->home);
    } else {
        Copy(&actor->position, &params->home);
    }
    func_034688(&params->motion, &actor->position, 0);
}

void func_16BB18(Object *object)
{
    State *state = object->state;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        Actor *actor = state->slots[i].owner;
        Params *params;

        if (actor != 0 && !(actor->flags & 1) && ++state->timers[i] > 150) {
            state->timers[i] = 0;
            SetActive(actor, 1);
            actor->flags &= ~0x20;
            actor->flags |= 0x10;
            actor->flags &= ~8;
            params = actor->params;
            func_169208(actor, 1);
            Place(state, params, actor);
        }
    }
}
