/* RAC5 role
 * Symbol: func_15C058
 * Name: UpdateElectroBall
 * Kind: descriptive
 * Subsystem: Weapons / ElectroBall
 * Confidence: high
 * Behavior: Update callback of the ElectroBall class. Counts down the life
 *   timer and ends the object when it runs out or when its target has one of
 *   the flags 2 or 4; otherwise it moves to the target's position. With a
 *   nonzero range it looks for up to two nearby objects and passes the ones
 *   that can react to func_15CAB8. For each of its two effect handles it
 *   starts a new effect with func_15C5B8 after a random delay below seven
 *   frames when the old one is gone, and moves the effect to its own position.
 * Evidence: The class table names this slot ElectroBall::update. func_01AEF8
 *   fills the list of nearby objects, func_15CA80 checks a handle and
 *   func_15C5B8 returns a new one. func_035730 always returns 0 here, so
 *   objects for which func_014F70 is nonzero are skipped.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x15C058; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x15C058 */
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

extern void func_073A88(Obj *, int notify);
extern void func_077BB0(Obj *, Vec3 *position, int, int);
extern unsigned int func_01AEF8(Obj **, int, Vec3 *, int, int, int, int, float);
extern int func_014F70(Obj *);
extern int func_035730(int kind, Obj *skip);
extern void func_15CAB8(Obj *, Obj *);
extern Obj *func_15CA80(unsigned int handle);
extern int func_15C5B8(Vec3 *origin, float speed);
extern void func_15C4B0(unsigned int handle, Vec3 *position);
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

    count = func_01AEF8(nearby, 2, &obj->position, 0x129, 0x101, 2, 1, state->range);
    for (i = 0; i < count; ++i) {
        if (nearby[i]->class_info->reaction != 0 &&
            (!func_014F70(nearby[i]) || func_035730(nearby[i]->state->kind, obj)))
            func_15CAB8(obj, nearby[i]);
    }
}

static __inline__ void FollowTarget(Obj *obj, State *state)
{
    Vec3 pos;

    func_077BB0(state->target, &pos, 0, 0);
    Copy(&obj->position, &pos);
}

static __inline__ void UpdateArcs(Obj *obj, State *state)
{
    unsigned int i;

    for (i = 0; i < 2; ++i) {
        if (func_15CA80(state->handles[i]) == 0) {
            state->delay[i] -= 1.0f;
            if (state->delay[i] <= 0.0f) {
                state->handles[i] = func_15C5B8(&obj->position, state->speed);
                state->delay[i] = (float)rand() * 7.0f * 4.656612873077393e-10f;
            }
        }
        func_15C4B0(state->handles[i], &obj->position);
    }
}

void func_15C058(Obj *obj)
{
    State *state = obj->state;

    if (obj->timer > 0.0f) {
        obj->timer -= 1.0f;
        if (obj->timer <= 0.0f) {
            func_073A88(obj, 1);
            return;
        }
    }
    if (state->target != 0) {
        if (state->target->flags & 6) {
            func_073A88(obj, 1);
            return;
        }
        FollowTarget(obj, state);
    }
    if (state->range != 0.0f)
        ZapNearby(obj, state);
    UpdateArcs(obj, state);
}
