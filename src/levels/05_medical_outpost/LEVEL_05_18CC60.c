/* Advance opacity and update the attached colors before teardown. */
typedef struct O07C670 O07C670;

typedef struct {
    char pad00[0x5C];
    unsigned int color;
} FadingModel;

typedef struct {
    char pad00[0x68];
    unsigned int color;
} FadingPart;

typedef struct {
    FadingModel *models[6];
    FadingPart *parts[2];
} FadeTargets;

typedef struct {
    char pad00[0x54];
    FadeTargets *targets;
    char pad58[0x18];
    float opacity;
} FadeState;

extern void func_079CF8(O07C670 *object, int notify);

void func_18CC60(O07C670 *object)
{
    FadeState *state = (FadeState *)object;
    float opacity = state->opacity + (1.0f / 120.0f);
    FadeTargets *targets = state->targets;
    unsigned int i;
    unsigned int color;

    state->opacity = opacity;
    if (opacity > 1.0f) {
        state->opacity = 1.0f;
    }
    color = ((unsigned int)(int)(state->opacity * 255.0f) << 24) | 0x00FFFFFFU;
    for (i = 0; i < 6; ++i) {
        targets->models[i]->color = color;
    }
    for (i = 0; i < 2; ++i) {
        targets->parts[i]->color = color;
    }
    if (state->opacity == 1.0f) {
        func_079CF8(object, 1);
    }
}
