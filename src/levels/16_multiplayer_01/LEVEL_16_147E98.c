/* RAC5 role
 * Symbol: func_147E98
 * Name: StartArcToTarget
 * Kind: descriptive
 * Subsystem: Weapons / ElectroBall
 * Confidence: high
 * Behavior: Starts an electric arc from an object to a target and hits the
 *   target. It does nothing when the target has no reaction callback or
 *   already has an arc. It takes the first of two arc handles of the object
 *   that is no longer valid, or else ends an arc in phase 2 and reuses its
 *   place; without a free place it returns. After the arc is created it calls
 *   the reaction of the target with element, hit class and damage of the
 *   attack.
 * Evidence: LEVEL_16:0x147438, the update callback of the ElectroBall class,
 *   calls it for nearby objects. func_147E60 checks a handle, func_147DD0
 *   resets an arc and func_147BB0 creates one. D_001CDC28 is the table of
 *   16-byte attack records and D_001E0630 scales records of kind 1 and 2. That
 *   the pointers passed to the callback are position and direction is inferred
 *   from their offsets.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x147E98; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x147E98 */
typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x20];
    int (*reaction)(Object *target, int element, int hit_class, Vec4 *position, Vec4 *direction, Object *source, float amount);
} ClassInfo;

typedef struct {
    int kind;
    unsigned int handles[2];
    char pad_0C[0x14];
    int attack;
} State;

struct Object {
    char pad_00[0x20];
    Vec4 direction;
    Vec4 position;
    ClassInfo *class_info;
    char pad_44[0x14];
    State *state;
};

typedef struct {
    char pad_00[0x68];
    int phase;
} Arc;

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} Damage;

extern Damage D_001CDC28[];
extern float D_001E0630;

extern int func_147E20(Object *target);
extern Arc *func_147E60(unsigned int handle);
extern void func_147DD0(unsigned int handle);
extern unsigned int func_147BB0(Vec4 *position, Object *target);

static __inline__ void React(Object *target, int attack, Vec4 *position, Vec4 *direction, Object *source)
{
    ClassInfo *class_info = target->class_info;
    Damage *damage;
    float amount;

    if (class_info->reaction == 0)
        return;
    damage = &D_001CDC28[attack];
    if (damage->kind == 0)
        amount = damage->amount;
    else if (damage->kind < 0)
        amount = damage->amount;
    else if (damage->kind < 3)
        amount = D_001E0630 * damage->amount;
    else
        amount = damage->amount;
    class_info->reaction(target, damage->element, damage->hit_class, position, direction, source, amount);
}

void func_147E98(Object *object, Object *target)
{
    State *state;
    Arc *arc;
    int slot;
    int finished;
    int i;

    if (target == 0)
        return;
    if (target->class_info->reaction == 0)
        return;
    state = object->state;
    if (func_147E20(target) != 0)
        return;
    slot = -1;
    finished = -1;
    for (i = 0; i < 2; i++) {
        arc = func_147E60(state->handles[i]);
        if (arc == 0) {
            slot = i;
            break;
        }
        if (arc->phase == 2)
            finished = i;
    }
    if (slot < 0) {
        if (finished >= 0) {
            func_147DD0(state->handles[finished]);
            slot = finished;
        }
    }
    if (slot < 0)
        return;
    state->handles[slot] = func_147BB0(&object->position, target);
    React(target, state->attack, &object->position, &object->direction, object);
}
