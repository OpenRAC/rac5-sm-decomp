/* RAC5 role
 * Symbol: func_16A3D0
 * Name: UpdateAttachedAttacker
 * Kind: inferred
 * Subsystem: Enemies / Attacks
 * Confidence: medium
 * Behavior: Publishes the position of the target, then checks whether the
 *   current animation has finished. When it has, action 0xB or 0xC is started
 *   depending on bit 3 of the target flags and the struck bit is cleared.
 *   Otherwise, while that flag bit is clear and the struck bit is not set, an
 *   animation time between 0.533 and 0.633 seconds together with a successful
 *   facing test calls a method of the target with the direction to it and sets
 *   the struck bit.
 * Evidence: func_014EC0 is the accepted facing, height and distance test;
 *   func_083378 reads the animation time and func_0833A0 compares it with the
 *   length. The identity of the attacker and the exact meaning of the target
 *   method and of the two action numbers are not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16A3D0; one complete USA placement
 */

/* LEVEL_02.REL:0x16A3D0 */
typedef struct Target Target;

typedef struct {
    char pad_00[0x20];
    int (*strike)(Target *self, int kind, int amount, float *from, float *direction, void *attacker, float scale);
} TargetMethods;

struct Target {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x04];
    TargetMethods *methods;
    char pad_44[0x20];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x1C];
    Target *target;
    char pad_20[0x39];
    unsigned char struck;
} State;

typedef struct {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x09];
    unsigned char slot;
    char pad_46[0x0E];
    State *state;
} Obj;

extern void func_01AB40(float *position);
extern int func_0833A0(void *obj, int track);
extern void func_1698B8(Obj *obj, int slot, int action);
extern float func_083378(void *obj);
extern int func_014EC0(Obj *obj, float height, float limit, float threshold);

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

void func_16A3D0(Obj *obj)
{
    State *state = obj->state;
    float direction[3];
    float time;
    int finished;

    func_01AB40(state->target->pos);
    finished = func_0833A0(obj, 0);
    if (state->target->flags & 8) {
        if (finished) {
            func_1698B8(obj, obj->slot, 0xB);
            state->struck &= ~1;
            return;
        }
    } else if (finished) {
        func_1698B8(obj, obj->slot, 0xC);
        state->struck &= ~1;
        return;
    }
    if (!(state->struck & 1) && !(state->target->flags & 8)) {
        time = func_083378(obj);
        if (time >= 0.53333336f && time <= 0.63333333f) {
            if (func_014EC0(obj, 1.2f, 2.25f, 0.8f)) {
                Sub3(direction, state->target->pos, obj->pos);
                state->target->methods->strike(state->target, 2, 1, obj->pos, direction, obj, 1.0f);
                state->struck |= 1;
            }
        }
    }
}
