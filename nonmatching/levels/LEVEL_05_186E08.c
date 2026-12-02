/* USA LEVEL_05.REL 0x186E08, 420 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * 384/420 bytes, 103 differing words, first word +0x0.
 * Recover the original state-dispatch and early-return structure while keeping all three named rand sites.
 */
typedef struct {
    char pad00[0x44];
    unsigned char preferred_state;
    char pad45;
    unsigned char repeat_count;
    char pad47;
    unsigned char previous_state;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
} Obj;

extern int rand(void);

int func_186E08(Obj *obj)
{
    State *state = obj->state;
    int change = 0;
    int mode;

    if (obj->flags & 0x200000)
        change = (float)rand() * 4.65661231796588e-10f <= 50.0f;

    if (obj->mode == 5) {
        obj->mode = state->previous_state;
        state->previous_state = 0;
    }

    mode = obj->mode;
    obj->flags &= ~0x200000U;
    if (mode == 3)
        return 4;
    if (mode == 4 || mode == 10) {
        if (change)
            return 6;
        return (rand() >> 30) != 0 ? 4 : 10;
    }
    if (mode == 6)
        return change ? 8 : 6;
    if (mode == 7)
        return change ? 8 : mode;
    if (mode != 8 || !change)
        return obj->mode;

    if (state->preferred_state == 4)
        return 6;
    if (state->preferred_state == 6)
        return 7;
    if (state->preferred_state != 7)
        return obj->mode;

    if (++state->repeat_count == 3)
        return 9;
    return (rand() >> 30) != 0 ? 4 : 10;
}
