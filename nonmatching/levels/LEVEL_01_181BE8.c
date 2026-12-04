/*
 * USA LEVEL_01.REL:0x181BE8, pinned -O2 -G0.
 * 380/384 linked bytes, 70 differing words,
 * first difference at +0x8.
 * Reopen when evidence can trace the indirect hit callback dispatcher and
 * establish the rendering loop cursor.
 */

typedef struct {
    float u, v;
} TexCoord;

typedef struct {
    char pad00[0x28];
    TexCoord delta;
    char pad30[8];
} Material;

typedef struct {
    char pad00[0x228];
    Material *materials;
    unsigned int count;
} Model;

typedef struct RenderState RenderState;
typedef int (*RenderCallback)(void *, void *, const int *, void *,
                              const float *, const float *);

struct RenderState {
    char pad00[0xFEC];
    RenderCallback callback;
};

typedef struct {
    RenderState *render;
    char pad04[0x25C];
    float value;
    float step;
    float phase;
    TexCoord coordinates[1];
} Effect;

extern float floorf(float value);
extern int func_181230(void *object, void *unused_a1, const int *event,
                       void *unused_a3, const float *point, const float *direction);

void func_181BE8(Effect *effect, const Model *model)
{
    float value = effect->value + effect->step;
    float minimum = 0.0f;
    float maximum = 1.0f;
    const float *selected = &value;
    unsigned int i;
    float phase;

    if (value < minimum)
        selected = &minimum;
    else if (maximum < value)
        selected = &maximum;
    effect->value = *selected;

    for (i = 0; i < model->count; i++) {
        const Material *material = &model->materials[i];
        TexCoord *coordinate = &effect->coordinates[i];
        float u = coordinate->u + material->delta.u;
        float v;

        coordinate->u = u - floorf(u);
        v = coordinate->v + material->delta.v;
        coordinate->v = v - floorf(v);
    }

    if (0.25f <= effect->value)
        effect->render->callback = func_181230;
    else
        effect->render->callback = 0;

    phase = effect->phase + effect->phase;
    effect->phase = (phase + 0.5f - __builtin_fabsf(0.5f - phase)) * 0.5f;
}
