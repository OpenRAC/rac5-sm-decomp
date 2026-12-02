/* LEVEL_09 0x15EAB8. Handles hit events and threshold-based state transitions. */

typedef struct Obj Obj;
struct O07C670;
struct Owner;
struct Slot;

typedef struct {
    char pad_00[0x15A];
    unsigned char pending;
} GroupState;

typedef struct State {
    char pad_00[0x58];
    struct Slot *slots;
} Group;

typedef struct {
    char pad_00[0x2C];
    Group *group;
} Descriptor;

typedef struct {
    char pad_00[0x2C];
    float remaining;
    char pad_30[4];
    float clock;
    unsigned char variant;
} TimerState;

struct Obj {
    char pad_00[0x54];
    Descriptor *desc;
    TimerState *state;
    char pad_5C[8];
    unsigned int flags;
};

extern void func_079108(struct O07C670 *o, int value);
extern void func_0165D8(struct Owner *o, int on, Group *group, unsigned char variant);
extern void func_15EC30(Obj *o, unsigned char code);

int func_15EAB8(Obj *o, int event, int hit_class, float *position,
                void *contact, void *source, float damage)
{
    TimerState *state = o->state;
    Descriptor *desc = o->desc;

    if (event == 10) {
        func_079108((struct O07C670 *)o, 1);
        return 3;
    }

    ((GroupState *)desc->group->slots)->pending = 1;
    state->remaining -= damage;
    if (event == 6 && 0.0f < state->remaining) {
        func_0165D8((struct Owner *)o, 1, desc->group, state->variant);
    } else if (event == 7) {
        func_0165D8((struct Owner *)o, 0, desc->group, state->variant);
    }

    if (state->remaining <= 0.0f) {
        func_0165D8((struct Owner *)o, 0, desc->group, state->variant);
        if (event == 11) {
            func_079108((struct O07C670 *)o, 1);
        } else {
            o->flags |= 8;
            func_15EC30(o, 12);
        }
        return 3;
    }

    if (hit_class && 3.0f <= state->clock) {
        func_15EC30(o, 11);
        state->clock = 0.0f;
    }
    return 2;
}
