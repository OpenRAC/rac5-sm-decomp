/* RAC5 role
 * Symbol: func_1CF2B8
 * Name: TMRobotTorsoBActivate
 * Kind: descriptive
 * Subsystem: Enemies / TMRobot
 * Confidence: high
 * Behavior: Activates a robot torso. It clears the state, installs a handler
 *   and refuses to start, with the result 0, when the hero is already inside
 *   the volume of the object, when the kind is 5 or higher, or when a required
 *   parameter is missing. It snaps the position to the ground, registers the
 *   object and either hangs it on its parent or waits for a linked object that
 *   has not reached phase 12, otherwise it starts at once. Last it sets a
 *   model scale of 1.1 and the speed for the current level, and returns 1.
 * Evidence: The class table names this slot TMRobotTorsoB::activate.
 *   func_018C98 gives the hero matrix, func_087C38 tests a point against a
 *   volume, func_142290 and func_1422A8 attach members, and D_00233780 is the
 *   table indexed by the level number, func_027EF8 and a column. The meaning
 *   of the single parameter fields is inferred from the tests.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1CF2B8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1CF2B8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 rows[3];
    Vec4 position;
} Matrix;

typedef struct Actor Actor;

typedef struct {
    char pad_00[0x60];
    unsigned char phase;
} LinkedState;

typedef struct {
    char pad_00[0x40];
    int model;
    char pad_44[0x14];
    LinkedState *state;
} LinkedActor;

typedef struct {
    char pad_00[0x28];
    float scale;
    char pad_2C[8];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
} Model;

typedef struct {
    char pad_00[0xDC];
    void (*handler)(Actor *actor);
} Callbacks;

typedef struct {
    int enabled;
    unsigned char group[0x2C];
    char *parent;
    char pad_34[4];
    int required;
    char pad_3C[0x10];
    LinkedActor *linked;
    int alternative;
    void *volume;
    char pad_58[3];
    unsigned char hidden;
} Parameters;

typedef struct {
    char pad_00[0x5C];
    int field_5C;
    char pad_60[0xC];
    float speed;
    int field_70;
    char pad_74[8];
} State;

struct Actor {
    char pad_00[0x30];
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char kind;
    char pad_46[2];
    Callbacks *callbacks;
    char pad_4C[8];
    Parameters *parameters;
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x10];
    unsigned int field_78;
};

typedef struct {
    float values[1][4][4];
} Tuning;

extern char *D_002201B4;
extern int D_00234170;
extern Tuning D_00233780;

extern void *memset(void *d, int value, unsigned int size);
extern void func_1D1328(Actor *actor);
extern int func_018C98(Matrix *hero, Matrix *previous, unsigned short *flags, unsigned char *state);
extern int func_087C38(const void *volume, const float *point);
extern int func_02F5D0(unsigned char *object, void *owner);
extern int func_013E70(int position, int mask, int mode, float height);
extern void func_013200(void *segment, void *source, int mode, int value);
extern void func_142290(void);
extern void func_1422A8(void);
extern void func_1D1E40(Actor *actor, float *value);
extern void func_1D1CD0(Actor *actor);
extern int func_027EF8(void);

static __inline__ float GetTuning(int column)
{
    return D_00233780.values[D_00234170 - 1][func_027EF8()][column];
}

static __inline__ int Resolve(LinkedActor **slot)
{
    LinkedActor *linked;

    if (*slot == 0)
        return 0;
    linked = (LinkedActor *)(D_002201B4 + (int)*slot);
    if (linked->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = linked;
    return 1;
}

static __inline__ void AttachWhenReady(LinkedActor **slot, Actor *actor, void (*start)(Actor *actor))
{
    if (Resolve(slot)) {
        if ((*slot)->state->phase < 12)
            ((void (*)(char *object, char *member, int value))func_1422A8)((char *)*slot, (char *)actor, (int)start);
    } else if (start != 0) {
        start(actor);
    }
}

int func_1CF2B8(Actor *actor)
{
    Matrix hero;
    State *state = actor->state;
    Parameters *parameters = actor->parameters;

    memset(state, 0, sizeof(State));
    actor->field_78 = (actor->field_78 & 0xFFF0FFFF) | 0x20000;
    actor->callbacks->handler = func_1D1328;
    state->field_5C = 0;
    state->field_70 = 0;
    if (parameters->volume != 0) {
        if (func_018C98(&hero, 0, 0, 0) != 0 && func_087C38(parameters->volume, &hero.position.x) != 0)
            return 0;
    }
    if (actor->kind >= 5)
        return 0;
    if (parameters->required == 0)
        return 0;
    if (func_02F5D0(parameters->group, actor) == 0)
        return 0;
    if (parameters->enabled == 0)
        return 0;
    if (parameters->hidden != 0) {
        if (actor->kind != 1)
            return 0;
        actor->flags |= 0x20;
    }
    func_013E70((int)&actor->position, 0, 1, 0.5f);
    actor->flags |= 0x1000;
    func_013200(state, actor, 1, 0x1010);
    if (parameters->parent != 0) {
        if (parameters->linked != 0)
            return 0;
        ((void (*)(char *object, char *member, int value))func_142290)(parameters->parent, (char *)actor, (int)func_1D1E40);
    } else {
        AttachWhenReady(&parameters->linked, actor, func_1D1CD0);
    }
    if (actor->kind == 4 && parameters->alternative == 0)
        return 0;
    actor->model->entries[actor->model_index].scale = 1.1f;
    actor->flags |= 0x1000000;
    state->speed = GetTuning(2);
    return 1;
}
