/* USA LEVEL_16:0x154CA8. Update a class instance after a hit.
 *
 * Revisit the lifetime of the event selector and the two unlink paths. Check
 * the exact named rand call in the recovery branch.
 * The default link emits 752 of 776 bytes, with 191 differing words from +0x8.
 */
typedef struct Object Object;
typedef struct State State;

typedef struct Slot {
    char pad0[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct Owner {
    char pad0[0x58];
    Slot *slots;
} Owner;

typedef struct Config {
    Owner *owner;
} Config;

struct State {
    State *next;
    char pad4[0x10];
    State **back;
    char pad18[0x10];
    float impulse[4];
    char pad38[0x28];
    float active_time;
    char pad64[4];
    int recovery;
    unsigned char slot_index;
    char pad6D[2];
    unsigned char reaction;
};

struct Object {
    char pad0[0x45];
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
};

extern int rand(void);
extern void func_0155D8(Object *object, int enabled, Owner *owner, unsigned char slot);
extern void func_013F70(float *impulse, Object *object, const float *point,
                        const float *normal, Object *source);
extern void func_14B0E0(Owner *owner, unsigned int slot);
extern void func_155FF8(Object *object, int mode);
extern void func_113708(Object *source, int mode);
extern void func_06FCA8(Object *object, unsigned int idx, float x, int a, int b, float y);

static __inline__ void Unlink(State *state)
{
    if (state->back) {
        *state->back = state->next;
        if (state->next)
            state->next->back = state->back;
        state->back = 0;
    }
}

int func_154CA8(Object *object, int event, int element, const float *point,
                const float *normal, Object *source, float damage)
{
    Config *config = object->config;
    State *state = object->state;
    unsigned char mode = object->mode;

    if ((mode == 22 || mode == 7) && event != 7)
        return 1;
    if (event == 6) {
        if (0.0f < state->active_time)
            func_0155D8(object, 1, config->owner, state->slot_index);
    } else if (event == 7) {
        func_0155D8(object, 0, config->owner, state->slot_index);
    } else if (event == 10) {
        goto release;
    }

    config->owner->slots[state->slot_index].flags &= ~4;
    state->active_time -= damage;
    func_013F70(state->impulse, object, point, normal, source);
    state->impulse[3] = 0.0f;
    if (state->active_time <= 0.0f) {
        func_0155D8(object, 0, config->owner, state->slot_index);
        if (event == 11) {
release:
            Unlink(state);
            func_14B0E0(config->owner, state->slot_index);
        } else {
            Unlink(object->state);
            func_155FF8(object, 22);
        }
        func_113708(source, 1);
        return 3;
    }

    if (state->recovery)
        return 2;
    state->recovery = 15;
    mode = object->mode;
    if (mode == 21) {
        if (element)
            func_06FCA8(object, 12, 0.125f, 0, 1, state->impulse[3]);
        return 2;
    }

    if ((unsigned char)(mode - 15) < 2 || mode == 20) {
        float sample = (float)rand() * 4.656612873077392578125e-10f;
        state->reaction = sample * 3.0f + state->impulse[3] == state->impulse[3] ? 17 : 15;
    } else if (mode == 7) {
        state->reaction = 13;
    } else {
        state->reaction = mode;
    }
    if (element)
        func_155FF8(object, 21);
    return 2;
}
