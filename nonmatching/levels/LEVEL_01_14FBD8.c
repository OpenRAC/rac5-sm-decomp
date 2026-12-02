/* Draws two effects at a transformed point and advances their shared phase. */
typedef struct {
    float f[4];
} Vec4;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float v[4];
} Vector;

typedef struct {
    char pad00[0x40];
    float amount;
} CallbackState;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    CallbackState *state;
} CallbackObject;

struct View;

extern Vector D_002072C0;
extern unsigned int D_002072D0;
extern unsigned int D_002072D4;
extern float D_002072D8;
extern unsigned int D_001F6474;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern void func_126100(Vec4 *out, Matrix *matrix, Vector *point);
/* DRAW_GetRenderContext carries its result as an integer address. */
extern int func_099328(int player, int view);
extern void func_09B4A8(struct View *view, Vec4 *point, unsigned int settings,
                        unsigned int color, int mode, float width, float height,
                        float cosine, float sine);

void func_14FBD8(CallbackObject *object)
{
    CallbackState *state = object->state;
    Vec4 point;
    float radius;
    float variation;
    float outer;
    float inner;
    float phase;
    float cosine;
    float sine;
    float step;
    unsigned int settings;
    unsigned int player;

    if (state->amount == 0.0f)
        return;

    func_126100(&point, &object->matrix, &D_002072C0);
    radius = state->amount * 0.1f;
    variation = (radius + 0.1f) - radius;
    variation *= (float)rand() * 0.0000000004656612873077392578125f;
    phase = D_002072D8;
    settings = D_002072D0;
    D_001F6474 = ~0U;
    inner = radius + variation;
    outer = inner + 0.4f;
    cosine = cosf(phase);
    sine = sqrtf(1.0f - cosine * cosine);
    if (phase < 0.0f)
        sine = -sine;
    for (player = 0; player < 1; ++player) {
        if (D_001F6474 & (1U << player))
            func_09B4A8((struct View *)func_099328(player, 0), &point, settings, 0x800040FFU, 0,
                        outer, outer, cosine, sine);
    }

    phase = -D_002072D8;
    settings = D_002072D4;
    cosine = cosf(phase);
    sine = sqrtf(1.0f - cosine * cosine);
    if (phase < 0.0f)
        sine = -sine;
    for (player = 0; player < 1; ++player) {
        if (D_001F6474 & (1U << player))
            func_09B4A8((struct View *)func_099328(player, 0), &point, settings, 0xFFFFFFFFU, 0,
                        inner, inner, cosine, sine);
    }

    step = (float)rand() * 0.0000000004656612873077392578125f;
    step = (step * 0.20000001788139343f - 0.10000000894069672f) + 0.5f;
    D_002072D8 += step;
    if (D_002072D8 > 3.14159274101257324f)
        D_002072D8 = -3.14159274101257324f;
}
