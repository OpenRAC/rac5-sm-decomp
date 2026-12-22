/* RAC5 role
 * Symbol: func_14FC58
 * Name: SelectTarget
 * Kind: inferred
 * Subsystem: Enemies / Turret targeting
 * Confidence: medium
 * Behavior: Chooses what an actor aims at. With a stored position it lets
 *   func_14FFC8 handle it. Otherwise it searches the object list for the
 *   closest active object of kind 2 or 3, weighting the distance by a range
 *   value, then for the closest object of kind 1, then for a player within 6
 *   units, and finally keeps the previous player target while it is alive and
 *   within 18 units. It then switches the mode through func_150B48 and, when a
 *   new player target was picked, counts it with func_116D70.
 * Evidence: func_111F10 is accepted as the nearer of two candidates in the
 *   XZ plane, func_150B48 as the actor's mode switch, and func_116D70 raises a
 *   per-player counter. Target and turret are read from this use; the object
 *   kinds are not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x14FC58; one complete USA placement
 */

/* LEVEL_17.REL:0x14FC58 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xF4];
    int alive;
} PlayerInfo;

typedef struct {
    PlayerInfo *player;
} PlayerLink;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    char pad40[5];
    unsigned char kind;
    char pad46[0x58 - 0x46];
    PlayerLink *link;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x80 - 0x68];
} Object;

typedef struct {
    Object *target;
    void *position;
    char pad08[0x64 - 8];
    unsigned char isPlayer;
} State;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    char pad40[5];
    unsigned char mode;
    char pad46[0x58 - 0x46];
    State *state;
} Actor;

typedef struct {
    char pad00[0x59C];
    Object *object;
} Player;

extern Object *D_001B11BC;
extern Object *D_001B11C0;

extern void func_14FFC8(Actor *actor, void *position);
extern int func_14DC30(char *object);
extern int func_16A7E0(char *source);
extern Player *func_111F10(float *pos, float *distance2);
extern int func_037C08(char *object);
extern void func_150B48(Actor *actor, unsigned char mode, unsigned char next);
extern void func_116D70(char *item);

static __inline__ float DistanceXZ2(Vec4 *a, Vec4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void func_14FC58(Actor *actor)
{
    State *state = actor->state;
    Object *previous = state->target;
    Object *target;

    state->target = 0;
    if (state->position != 0) {
        func_14FFC8(actor, state->position);
    } else {
        Object *o;
        Object *other;
        Object *best = 0;
        float bestDistance = 1444.0f;
        float distance;

        for (o = D_001B11BC; o != D_001B11C0; o++) {
            if ((o->flags & 1) && (o->kind == 2 || o->kind == 3)) {
                unsigned int range = func_16A7E0((char *)func_14DC30((char *)o));

                distance = DistanceXZ2(&o->pos, &actor->pos);
                distance /= range * range;
                if (distance < bestDistance) {
                    bestDistance = distance;
                    best = o;
                }
            }
        }
        if (best != 0) {
            state->target = best;
            state->isPlayer = 0;
        }
        if (state->target == 0) {
            for (other = D_001B11BC; other != D_001B11C0; other++) {
                if (other->kind == 1) {
                    distance = DistanceXZ2(&other->pos, &actor->pos);
                    if (distance < bestDistance) {
                        bestDistance = distance;
                        best = other;
                    }
                }
            }
        }
        if (best != 0) {
            state->target = best;
            state->isPlayer = 0;
        }
        if (state->target == 0) {
            float playerDistance;
            Player *player = func_111F10(&actor->pos.x, &playerDistance);

            if (player != 0 && playerDistance < 36.0f) {
                state->target = player->object;
                state->isPlayer = 1;
            }
        }
        if (state->target == 0 && previous != 0 && (previous->flags & 1) && state->isPlayer != 0) {
            if (func_037C08((char *)previous->link->player) == 0 && previous->link->player->alive != 0) {
                if (DistanceXZ2(&actor->pos, &previous->pos) < 324.0f)
                    state->target = previous;
            }
        }
    }
    if (state->target != 0)
        func_150B48(actor, actor->mode, 2);
    else if (actor->mode == 2)
        func_150B48(actor, actor->mode, previous != 0);
    target = state->target;
    if (target != 0 && previous != target && (state->isPlayer != 0 || target->kind == 1))
        func_116D70((char *)target->link->player);
}
