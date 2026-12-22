/* RAC5 role
 * Symbol: func_177F88
 * Name: UpdateDayNight
 * Kind: recovered
 * Subsystem: Level script / Day and night
 * Confidence: high
 * Behavior: Update method of the day and night controller. In the two
 *   resting modes it counts a timer down and, when nothing holds it, requests
 *   the matching transition. In the two transition modes it walks through a
 *   table of four colours, sets the blended colour as the global colour
 *   multiplier, moves the light value down to 0 or up to 1, mixes the glow
 *   colours of its target between the night and day colours and sets the
 *   overlay alpha. After the fourth colour it requests the opposite resting
 *   mode.
 * Evidence: The class callback DayNightController::update points here.
 *   func_132158 blends two packed colours, g_RENDEREFFECT_COLORMUL_Color
 *   receives the result, func_017BB0 stores the overlay colour and func_1784E0
 *   changes the mode. Which resting mode is day is inferred from the direction
 *   of the light value.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x177F88; one complete USA placement
 */

/* LEVEL_08.REL:0x177F88 */
typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color3;

typedef struct {
    char pad00[0xC];
    Color3 low;
    char pad0F[9];
    Color3 high;
} Glow;

typedef struct {
    char pad00[0x54];
    Glow *glow;
} Target;

typedef struct {
    int unk00;
    Target *target;
    char pad08[8];
    Color3 night;
} Setup;

typedef struct {
    unsigned int color;
    char pad04[0xC];
    float light;
    char pad14[2];
    unsigned char hold;
    Color3 day;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    unsigned char step;
    char pad47[0xD];
    Setup *setup;
    State *state;
    char pad5C[0x14];
    float timer;
} Controller;

extern unsigned int D_0026A588[];
extern unsigned int D_0026A598[];
typedef struct {
    unsigned int value;
} EffectColor;

extern EffectColor g_RENDEREFFECT_COLORMUL_Color;

extern void func_017BB0(int layer, unsigned int color);
extern unsigned int func_132158(unsigned int a, unsigned int b, float t);
extern void func_1784E0(Controller *o, int mode);
extern void func_178870(Controller *o);

static inline const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static inline const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static inline const int *MaxInt(const int *a, const int *b)
{
    return *a > *b ? a : b;
}

static inline unsigned char Mix(int from, int to, float t)
{
    return (int)((to - from) * t) + from;
}

static inline void SetLight(Controller *o, float light)
{
    Setup *setup = o->setup;
    State *state = o->state;
    Glow *glow = setup->target->glow;

    glow->high.r = glow->low.r = Mix(setup->night.r, state->day.r, light);
    glow->high.g = glow->low.g = Mix(setup->night.g, state->day.g, light);
    glow->high.b = glow->low.b = Mix(setup->night.b, state->day.b, light);
}

void func_177F88(Controller *o)
{
    State *state = o->state;

    func_178870(o);
    switch (o->mode) {
    case 0:
        o->timer -= 1.0f;
        if (o->timer <= 0.0f && state->hold == 0)
            func_1784E0(o, 2);
        break;
    case 1:
        o->timer -= 1.0f;
        if (o->timer <= 0.0f && state->hold == 0)
            func_1784E0(o, 3);
        break;
    case 2:
        o->timer -= 0.04444444552063942f;
        if (o->timer <= 0.0f) {
            int step = o->step;

            o->step = step + 1;
            if (o->step == 4) {
                func_1784E0(o, 1);
                break;
            }
            state->color = D_0026A588[step];
            o->timer = 1.0f;
        }
        g_RENDEREFFECT_COLORMUL_Color.value = func_132158(D_0026A588[o->step], state->color, o->timer);
        {
            float light = state->light - 0.011111111380159855f;
            float dark = 0.0f;
            int alpha;
            int zero;

            state->light = *Max(&light, &dark);
            SetLight(o, state->light);
            alpha = (int)(state->light * 255.89999389648438f);
            zero = 0;
            func_017BB0(1, (*MaxInt(&alpha, &zero) << 24) | 0xFFFFFF);
        }
        break;
    case 3:
        o->timer -= 0.04444444552063942f;
        if (o->timer <= 0.0f) {
            int step = o->step;

            o->step = step + 1;
            if (o->step == 4) {
                func_1784E0(o, 0);
                break;
            }
            state->color = D_0026A598[step];
            o->timer = 1.0f;
        }
        g_RENDEREFFECT_COLORMUL_Color.value = func_132158(D_0026A598[o->step], state->color, o->timer);
        {
            float light = state->light + 0.011111111380159855f;
            float full = 1.0f;

            state->light = *Min(&light, &full);
            SetLight(o, state->light);
            func_017BB0(1, ((int)(state->light * 255.89999389648438f) << 24) | 0xFFFFFF);
        }
        break;
    }
}
