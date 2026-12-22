/* RAC5 role
 * Symbol: func_1BF738
 * Name: StrikeWithChainBeam
 * Kind: inferred
 * Subsystem: Weapons / Chained beam
 * Confidence: medium
 * Behavior: Strikes a target with a beam of a weapon object that can hold
 *   three beams at once. It returns 0 for targets that cannot be damaged,
 *   belong to an owner the shot may not hit, or are filtered by two flag
 *   tests, and when no beam is free. Otherwise it starts a beam from the
 *   weapon or from the end of an earlier beam to the target, applies an extra
 *   effect for one class of targets when the weapon is upgraded, and damages
 *   the target with an entry that depends on the weapon level. A first strike
 *   at level 3 or above then searches the surroundings of the new beam for one
 *   more target and calls itself for it. It returns whether the damage call
 *   answered 3.
 * Evidence: func_1701D0 creates a beam and returns a handle that func_170480
 *   turns into a record; the damage call uses the table D_0022DA58 like
 *   accepted LEVEL_01_138990; func_01CAA8 lists objects within a radius taken
 *   from D_0023D310. Which weapon this is has not been established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1BF738; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1BF738 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} Traits;

typedef struct {
    char pad00[0x10];
    Traits *traits;
    char pad14[0xC];
    int (*damage)(Obj *self, int element, int hitClass, Vec3 *pos, Vec3 *dir, Obj *source, float amount);
    char pad24[0x1B];
    unsigned char f3F;
} Class;

typedef struct {
    char pad00[0x59C];
    Obj *player;
} Owner;

typedef struct {
    Owner *owner;
    int f04;
    int beams[3];
    char pad14[0x1C];
    unsigned short level;
    unsigned short upgraded;
} State;

struct Obj {
    char pad00[0x20];
    Vec3 dir;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Class *class;
    char pad44[0x14];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x48];
    Vec3 end;
} Beam;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

extern DamageInfo D_0022DA58[];
extern float D_0023D310[];
extern float D_0023D33C;

extern int func_016658(Obj *obj);
extern int func_03C920(Owner *owner, Obj *obj);
extern int func_170440(Obj *obj);
extern Beam *func_170480(int handle);
extern int func_1701D0(Vec3 *from, Obj *target);
extern void *func_16FDC0(Obj *obj, int kind, float x, float y, float z, Owner *owner);
extern int func_016580(Owner *owner, int kind, Obj *target, int result);
extern int func_01CAA8(Obj **out, int max, Vec3 *pos, int a, int b, int c, int d, float radius);

static inline float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static inline int Damage(Obj *target, int kind, Vec3 *pos, Vec3 *dir, Obj *source)
{
    DamageInfo *info;

    if (target->class->damage == 0)
        return -1;
    info = &D_0022DA58[kind];
    return target->class->damage(target, info->element, info->hitClass, pos, dir, source, DamageOf(info));
}

static inline int FindFreeBeam(State *state)
{
    int slot = -1;
    int i;

    for (i = 0; i < 3; i++) {
        if (func_170480(state->beams[i]) == 0) {
            slot = i;
            break;
        }
    }
    return slot;
}

int func_1BF738(Obj *obj, Obj *target, signed char from)
{
    State *state;
    Vec3 *start;
    Obj *found[2];
    int slot;
    int result;
    unsigned int count;
    unsigned int i;

    if (target == 0 || target->class->damage == 0)
        return 0;
    if (func_016658(target) && !func_03C920(target->state->owner, obj))
        return 0;
    if (!(target->class->traits->flags & 2) && (target->flags & 6))
        return 0;
    if (func_170440(target))
        return 0;
    state = obj->state;
    slot = FindFreeBeam(state);
    if (slot >= 0) {
        start = &obj->pos;
        if (from >= 0) {
            Beam *last = func_170480(state->beams[from]);

            if (last == 0)
                return 0;
            start = &last->end;
        }
        state->beams[slot] = func_1701D0(start, target);
        if (state->upgraded && target->class->f3F == 1)
            func_16FDC0(target, state->level + 0x65, 90.0f, D_0023D33C, 3.0f, state->owner);
        result = Damage(target, state->level + 0x55, &obj->pos, &obj->dir, obj);
        func_016580(obj->state->owner, 8, target, result);
        if (from < 0 && state->level >= 3) {
            Beam *beam = func_170480(state->beams[slot]);

            if (beam) {
                count = func_01CAA8(found, 2, &beam->end, 0x169, 0x101, 2, 1, D_0023D310[state->level]);
                for (i = 0; i < count && (found[i] == target || found[i] == state->owner->player || found[i]->class->damage == 0); i++)
                    ;
                if (i < count)
                    func_1BF738(obj, found[i], -1);
            }
        }
        return result == 3;
    }
    return 0;
}
