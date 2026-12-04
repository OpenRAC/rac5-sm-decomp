/* Local USA REL link with pinned emits 1196 of 1112 bytes.
 * The first difference is +0x14.
 * Revisit the phase transition and accumulator live ranges around fmodf.
 */
/* Advances the fade and angle state, then queues one draw record. */

typedef struct {
    char pad00[0x68];
    unsigned int color;
} Actor;

typedef struct {
    Actor *owner;
    unsigned char mode;
    char pad05[3];
    float value;
} DrawInput;

typedef struct {
    char pad00[8];
    unsigned int color1, color2;
    char pad10[0xC];
    float angleRate;
    float riseRate, holdRate, fallRate;
} DrawSettings;

typedef struct {
    float dt, progress, angle;
    unsigned char phase;
} DrawState;

typedef struct {
    DrawInput input;
    const DrawSettings *settings;
    DrawState *state;
    unsigned int color1, color2;
} DrawRecord;

extern unsigned int D_001E3338, D_001E5488;
extern int D_001E5484;
extern DrawRecord D_00226120[];
extern float fmodf(float, float);

extern void func_076E98(void *channel, DrawRecord *record);
extern void func_096B38(int callbackAddress, int contextAddress, int flags, int channel);

static __inline__ float Advance(float *progress, float amount)
{
    const float one = 1.0f;
    *progress = *progress + amount;
    return *progress < one ? *progress : one;
}

static __inline__ unsigned int SetAlpha(unsigned int color, unsigned int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_075DD8(const DrawInput *input, const DrawSettings *settings, DrawState *state)
{
    unsigned int color1, color2;
    DrawRecord *record;
    float progress, angle;

    if (D_001E5488 < D_001E3338) {
        D_001E5488 = D_001E3338;
        D_001E5484 = 0;
    }
    color1 = settings->color1;
    color2 = settings->color2;

    if (state->phase == 0) {
        progress = Advance(&state->progress, settings->riseRate * state->dt);
        state->progress = progress;
        color1 = SetAlpha(settings->color1, (int)((float)(settings->color1 >> 24) * progress));
        color2 = SetAlpha(settings->color2, (int)((float)(settings->color2 >> 24) * progress));
        if (input->mode == 0)
            input->owner->color = SetAlpha(input->owner->color, 0);
        else if (input->mode == 1)
            input->owner->color = SetAlpha(input->owner->color, 255);
        if (state->progress == 1.0f) {
            state->progress = 0.0f;
            state->phase = 1;
        }
    } else if (state->phase == 1) {
        int alpha = 255;
        progress = Advance(&state->progress, settings->holdRate * state->dt);
        state->progress = progress;
        if (input->mode == 0)
            alpha = (int)(progress * 255.0f);
        else if (input->mode == 1)
            alpha = (int)(progress * -255.0f) + 255;
        input->owner->color = SetAlpha(input->owner->color, alpha);
        if (state->progress == 1.0f) {
            state->progress = 0.0f;
            state->phase = 2;
        }
    } else if (state->phase == 2) {
        int alpha1, alpha2;
        progress = Advance(&state->progress, settings->fallRate * state->dt);
        state->progress = progress;
        alpha1 = settings->color1 >> 24;
        alpha2 = settings->color2 >> 24;
        color1 = SetAlpha(settings->color1, alpha1 + (int)((float)-alpha1 * progress));
        color2 = SetAlpha(settings->color2, alpha2 + (int)((float)-alpha2 * progress));
        if (input->mode == 0)
            input->owner->color = SetAlpha(input->owner->color, 255);
        else if (input->mode == 1)
            input->owner->color = SetAlpha(input->owner->color, 0);
        if (state->progress == 1.0f)
            state->phase = 3;
    }

    state->angle = state->angle + settings->angleRate * state->dt;
    angle = fmodf(state->angle, 6.2831854820251465f);
    state->angle = angle < 0.0f ? angle + 6.2831854820251465f : angle;
    record = &D_00226120[D_001E5484];
    record->color1 = color1;
    record->color2 = color2;
    record->input = *input;
    record->settings = settings;
    record->state = state;
    func_096B38((int)func_076E98, (int)record, 0, 0);
    ++D_001E5484;
}
