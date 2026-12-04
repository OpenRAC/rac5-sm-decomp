/*
 * Applies pending counts and advances three coupled update states.
 *
 * USA LEVEL_15 and LEVEL_21 at 0x127AD8. pinned with gnu-ee-trial (-quiet -O2
 * -G0) linked 296 of 284 body bytes at each placement, with 54 differing
 * words and the first at +0x50.
 *
 * Reopen with a branch structure that accounts for the amount load in the
 * zero-pending path and preserves the clamp store ordering.
 */
typedef struct {
    char pad_00[0x30];
    int pending;
    float amount;
    float velocity;
} UpdateState;

extern UpdateState D_002F2D20[3];
extern void func_0F7200(int index, int count);
extern void func_1275B8(int index);

void func_127AD8(void)
{
    int index;
    UpdateState *state = D_002F2D20;

    for (index = 0; index < 3; ++index, ++state) {
        if (state->pending != 0) {
            float step;

            func_0F7200(index, state->pending);
            step = (float)state->pending * 0.5f;
            state->velocity += step;
            if (state->velocity > 0.0f)
                state->velocity = 0.0f;
            state->amount += step;
            if (state->amount > 1.0f)
                state->amount = 1.0f;
        }

        state->velocity = (state->velocity + state->amount * 0.16666667f) * 0.84648168f;
        state->amount = state->velocity + state->amount * 0.84648168f;
        state->velocity -= state->amount * 0.16666667f;
        func_1275B8(index);
        state->pending = 0;
    }
}
