/* USA LEVEL_04.REL 0x1DDE88, 284 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * 244/284 bytes, 70 differing words, first word +0x0.
 * Recover the address-selected clamp temporaries and the positive and negative decay branches.
 */
typedef struct {
    char pad00[0x100];
    float rate;
} State;

typedef struct {
    float axis[3];
    char pad0C[0x24];
    float position[3];
    char pad3C[0x1C];
    State *state;
} Obj;

typedef struct {
    float unused;
    float step;
    float decay;
    float limit;
} Settings;

void func_1DDE88(Obj *obj, int forward, int backward, const Settings *settings)
{
    State *state = obj->state;
    float rate;

    if (forward) {
        if (backward) {
            if (state->rate > 0.0f) {
                state->rate -= settings->decay;
                if (state->rate < 0.0f)
                    state->rate = 0.0f;
            } else if (state->rate < 0.0f) {
                state->rate += settings->decay;
                if (state->rate > 0.0f)
                    state->rate = 0.0f;
            }
        } else {
            float candidate = state->rate + settings->step;
            state->rate = candidate < settings->limit ? candidate : settings->limit;
        }
    } else if (backward) {
        float candidate = state->rate - settings->step;
        float limit = -settings->limit;
        state->rate = limit < candidate ? candidate : limit;
    }

    rate = state->rate;
    obj->position[0] += obj->axis[0] * rate;
    obj->position[2] += obj->axis[2] * rate;
}
