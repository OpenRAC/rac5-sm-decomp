/* USA LEVEL_02.REL 0x1B6650. Unaccepted reconstruction.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link 364/368 bytes, 49 differing words.
 * First differing word +0x3C.
 * Reopen when evidence supports this next step.
 * Recover the result and selected-slot lifetimes at the join after the target refresh.
 */
/* Refreshes the tracked target and selects the next actor state. */
typedef struct {
    char pad00[0x60];
    void *targets;
    void *assignments;
    unsigned char assignment;
    unsigned char target;
    unsigned char flags;
} TargetState;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[9];
    unsigned char state;
    char pad46[0xE];
    TargetState *target_state;
    char pad58[0x18];
    float timer;
} Actor;

extern int func_1B6550(Actor *actor);
extern int func_1B79C8(Actor *actor);
extern void func_167A78(void *assignments, unsigned char index);
extern void func_1679C8(int assignments, int index, int target);
extern void func_1D9698(void *targets, unsigned int target);
extern int func_031B88(void *state, void *actor, int assignments, int flags,
                       float weight, float scale, int update);
extern void *func_01ACC0(void);

int func_1B6650(Actor *actor)
{
    TargetState *state = actor->target_state;
    unsigned char old = state->target;
    int result;

    if (!func_1B6550(actor) && !func_1B79C8(actor))
        return 1;

    if (old != state->target) {
        func_167A78(state->assignments, state->assignment);
        func_1679C8((int)(unsigned long)state->assignments, state->assignment,
                    state->target);
    }
    func_1D9698(state->targets, state->target);
    result = func_031B88(state, actor, (int)(unsigned long)state->assignments,
                         state->flags, 0.9f, 1.5f, 1);
    if (result == 0) {
        Actor *reference = func_01ACC0();
        float dx = actor->position[0] - reference->position[0];
        float dz = actor->position[2] - reference->position[2];
        float distance = dx * dx + dz * dz;

        if (actor->state == 8) {
            if (distance <= 36.0f)
                return 9;
            return 8;
        }
        if (64.0f <= distance)
            return 7;
        return 10;
    }
    if (result == 2 && actor->timer <= 0.0f)
        return 13;
    return 14;
}
