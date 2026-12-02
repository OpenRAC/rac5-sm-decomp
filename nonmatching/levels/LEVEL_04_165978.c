/* USA LEVEL_04 0x165978 and LEVEL_08 0x16C708, pinned / gnu-ee-trial, -O2 -G0.
 * 884/872 linked bytes at both placements, with first differences +0x08 and +0x04.
 * Recover player-base, actor configuration and parameter lifetimes before requesting shared bindings. */

typedef struct Object Object;

typedef struct {
    Object *owner;
} Config;

typedef struct {
    float time;
    float (*transform)[16];
} Transition;

typedef struct {
    unsigned char prefix[0x29];
    unsigned char phase;
} Pickup;

typedef struct {
    float time;
    unsigned char pad_04[0x78];
    int mode_7C;
    unsigned char pad_80[0x4C];
    unsigned int counter;
    unsigned char pad_D0;
    unsigned char phase;
    unsigned char pad_D2[2];
    Object *target;
    unsigned char pad_D8[0x10];
    Transition transition;
    unsigned char pad_F0[4];
    unsigned char position_control[0x28];
    Pickup pickup;
    unsigned char pad_146[0x2A];
    unsigned char control_170[0x28];
    unsigned char control_198[1];
} State;

struct Object {
    unsigned char pad_00[0x30];
    float position[3];
    unsigned char pad_3C[9];
    unsigned char transition;
    unsigned char pad_46[0xE];
    Config *config;
    State *state;
    unsigned char pad_5C[0x14];
    float timer;
};

typedef struct {
    Object *object;
} Candidate;

typedef struct {
    unsigned char prefix[0x18];
    unsigned int maximum;
} Params;

typedef struct {
    unsigned char prefix[0x96C];
    float current;
    float limit;
} Player;

extern Player D_0024F950;
extern Params D_00237D50;
extern unsigned int D_00237D68;
extern unsigned char D_002444B0[];
extern float D_002444E0[];

extern void func_031F90(Object *, int);
extern void func_1D5B78(Object *);
extern void func_1E2248(State *, Object *, Object *, Params *, int);
extern int func_1A4788(Object *, Object *, Transition *, float *);
extern void func_031D58(State *, Object *, void *, float, float);
extern void func_1F4D08(void *, int);
extern void func_1F4930(void *);
extern void func_032680(State *, Object *, void *);
extern Candidate *func_1E2428(State *, Object *, Object *, Params *, int);
extern void func_07B2A8(void *, float *, int, int);
extern int func_08B220(int);
extern void func_1E2020(State *, Object *, Object *, Params *, int, Candidate *);
extern void func_0B6F68(int, unsigned char, float, float);
extern int func_1D5BB8(Object *, Object *);
extern void func_166140(Object *);
extern int func_1D5C38(Object *, Object *, void (*)(Object *), unsigned int);
extern void func_1E72C8(void *, Object *, Object *, float);

void func_165978(Object *object)
{
    Config *config;
    State *state;
    Candidate *candidate = 0;

    object->timer -= 1.0f;
    if (D_0024F950.current == 0.0f) {
        func_031F90(object, 0);
        return;
    }

    config = object->config;
    state = object->state;
    func_1D5B78(config->owner);
    func_1E2248(state, object, config->owner, &D_00237D50, 0);
    if (object->transition != 0) {
        if (!func_1A4788(object, state->target, &state->transition, D_002444E0)) {
            func_031D58(state, object, D_002444B0, 0.0f, 0.0f);
            func_031F90(object, 0);
            return;
        }
        object->transition = 0;
    } else {
        state->transition.time -= 1.0f;
    }

    func_1F4D08(state->control_198, 1);
    func_1F4930(state->control_170);
    func_032680(state, object, D_002444B0);
    if (state->phase != 3 && state->mode_7C == 0) {
        candidate = func_1E2428(state, object, config->owner, &D_00237D50, 0);
        if (candidate) {
            float pos[3];
            pos[0] = candidate->object->position[0];
            pos[1] = candidate->object->position[1] + 0.1f;
            pos[2] = candidate->object->position[2];
            func_07B2A8(state->position_control, pos, 2, 1000);
        }
    }
    if (func_08B220(16) & 0xC000)
        func_1E2020(state, object, config->owner, &D_00237D50, 1, candidate);
    else
        func_1E2020(state, object, config->owner, &D_00237D50, 0, 0);

    if (state->mode_7C)
        func_0B6F68(1, 0x5A, (float)D_00237D50.maximum, 0.0f);
    else {
        const unsigned int *amount = &D_00237D68;
        if (state->counter <= *amount)
            amount = &state->counter;
        func_0B6F68(0, 0x5A, (float)D_00237D50.maximum, (float)*amount);
    }
    func_031F90(object, 0);
    if (D_0024F950.current < D_0024F950.limit)
        func_1D5BB8(config->owner, object);
    func_1D5C38(config->owner, object, func_166140, state->pickup.phase);
    func_1E72C8(&state->pickup, object, config->owner, state->time);
}
