/* Reconstructed from the USA multiplayer object render callback. */
struct EffectVector {
    float x, y, z, w;
};

struct EffectState {
    char pad_00[0x40];
    float strength;
};

struct EffectObject {
    float transform[4][4];
    char pad_40[0x18];
    struct EffectState *state;
};

struct RenderContext;

extern struct EffectVector D_001BD610;
extern unsigned int D_001BD620;
extern unsigned int D_001BD624;
extern float D_001BD628;
extern unsigned int D_001A4444;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern void func_104778(struct EffectVector *position, float transform[4][4],
                        struct EffectVector *offset);
extern struct RenderContext *func_089EA8(unsigned int view, int mode);
extern void func_08C7B0(struct RenderContext *context, struct EffectVector *position,
                        unsigned int parameters, unsigned int color, int mode,
                        float width, float height, float cosine, float sine);

static __inline__ float random_between(float lower, float upper)
{
    float span = upper - lower;
    return lower + span * ((float)rand() * 0.0000000004656612873077392578125f);
}

void func_1348F0(struct EffectObject *object)
{
    struct EffectState *state = object->state;
    struct EffectVector position;
    float width, secondary_width;
    float base_width;
    float angle, cosine, sine;
    float angle_step;
    unsigned int parameters;
    unsigned int view;

    if (state->strength == 0.0f) {
        return;
    }

    func_104778(&position, object->transform, &D_001BD610);
    base_width = state->strength * 0.1f;
    width = random_between(base_width, base_width + 0.1f);
    secondary_width = width + 0.4f;
    angle = D_001BD628;
    parameters = D_001BD620;
    D_001A4444 = ~0u;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    for (view = 0; view < 2; ++view) {
        if ((D_001A4444 & (1u << view)) != 0) {
            func_08C7B0(func_089EA8(view, 0), &position, parameters, 0x800040FFu, 0,
                        secondary_width, secondary_width, cosine, sine);
        }
    }

    angle = -D_001BD628;
    parameters = D_001BD624;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    for (view = 0; view < 2; ++view) {
        if ((D_001A4444 & (1u << view)) != 0) {
            func_08C7B0(func_089EA8(view, 0), &position, parameters, ~0u, 0,
                        width, width, cosine, sine);
        }
    }

    angle_step = random_between(-0.10000000894069672f, 0.10000000894069672f);
    D_001BD628 += angle_step + 0.5f;
    if (D_001BD628 > 3.14159274101257324f) {
        D_001BD628 = -3.14159274101257324f;
    }
}

/* The GNU EE division-padding route with -O2 -G0 links a 792-byte body.
 * Each 820-byte retail placement differs by 194 words, first at +0x00.
 * Reopen with a measured source form for the saved angle and view-mask
 * bases. The signed-mask alternative isolates the per-view bit test.
 */
