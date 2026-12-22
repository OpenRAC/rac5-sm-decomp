/* RAC5 role
 * Symbol: func_17E7C8
 * Name: UpdateElectroBall
 * Kind: descriptive
 * Subsystem: Weapons / ElectroBall
 * Confidence: high
 * Behavior: Update callback of the ElectroBall class. Counts down the life
 *   timer and ends the object when it runs out or when its target has one of
 *   the flags 2 or 4; otherwise it moves to the target's position. With a
 *   nonzero range it looks for up to two nearby objects and passes the ones
 *   that can react to func_17F228. For each of its two effect handles it
 *   starts a new effect with func_17ED28 after a random delay below seven
 *   frames when the old one is gone, and moves the effect to its own position.
 * Evidence: The class table names this slot ElectroBall::update. func_01CD48
 *   fills the list of nearby objects, func_17F1F0 checks a handle and
 *   func_17ED28 returns a new one. func_0412D8 always returns 0 here, so
 *   objects for which func_016A28 is nonzero are skipped.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x17E7C8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x17E7C8 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;


typedef struct Class {
    char pad_00[0x20];
    int (*reaction)(float, Obj *, int, int, float *, float *, Obj *);
} Class;

typedef struct State {
    int kind;
    unsigned int handles[2];
    float delay[2];
    Obj *target;
    float speed;
    char pad_1C[8];
    float range;
} State;

struct Obj {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Class *class_info;
    char pad_44[0x14];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

extern void func_082F58(Obj *, int notify);
extern void func_087080(Obj *, Vec3 *position, int, int);
extern unsigned int func_01CD48(Obj **, int, Vec3 *, int, int, int, int, float);
extern int func_016A28(Obj *);
extern int func_0412D8(int kind, Obj *skip);
extern void func_17F228(Obj *, Obj *);
extern Obj *func_17F1F0(unsigned int handle);
extern int func_17ED28(Vec3 *origin, float speed);
extern void func_17EC20(unsigned int handle, Vec3 *position);
extern int rand(void);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void ZapNearby(Obj *obj, State *state)
{
    Obj *nearby[2];
    unsigned int count;
    unsigned int i;

    count = func_01CD48(nearby, 2, &obj->position, 0x129, 0x101, 2, 1, state->range);
    for (i = 0; i < count; ++i) {
        if (nearby[i]->class_info->reaction != 0 &&
            (!func_016A28(nearby[i]) || func_0412D8(nearby[i]->state->kind, obj)))
            func_17F228(obj, nearby[i]);
    }
}

static __inline__ void FollowTarget(Obj *obj, State *state)
{
    Vec3 pos;

    func_087080(state->target, &pos, 0, 0);
    Copy(&obj->position, &pos);
}

static __inline__ void UpdateArcs(Obj *obj, State *state)
{
    unsigned int i;

    for (i = 0; i < 2; ++i) {
        if (func_17F1F0(state->handles[i]) == 0) {
            state->delay[i] -= 1.0f;
            if (state->delay[i] <= 0.0f) {
                state->handles[i] = func_17ED28(&obj->position, state->speed);
                state->delay[i] = (float)rand() * 7.0f * 4.656612873077393e-10f;
            }
        }
        func_17EC20(state->handles[i], &obj->position);
    }
}

void func_17E7C8(Obj *obj)
{
    State *state = obj->state;

    if (obj->timer > 0.0f) {
        obj->timer -= 1.0f;
        if (obj->timer <= 0.0f) {
            func_082F58(obj, 1);
            return;
        }
    }
    if (state->target != 0) {
        if (state->target->flags & 6) {
            func_082F58(obj, 1);
            return;
        }
        FollowTarget(obj, state);
    }
    if (state->range != 0.0f)
        ZapNearby(obj, state);
    UpdateArcs(obj, state);
}
