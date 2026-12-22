/* RAC5 role
 * Symbol: func_075DD8
 * Name: UpdateColorFlash
 * Kind: descriptive
 * Subsystem: Graphics / Object effects
 * Confidence: medium
 * Behavior: Advances an object's color flash by the frame step and queues it
 *   for drawing. The first phase fades two colors in, the second fades the
 *   alpha of the object itself in or out by the target's mode, and the third
 *   fades the two colors out; each phase ends when its time reaches 1. It also
 *   turns an angle and keeps it between 0 and one full turn. The draw entry
 *   stores the target, the two colors and the state and goes to func_096B38
 *   with the callback func_076E98.
 * Evidence: func_096B38 takes a callback and a record in other accepted
 *   callers. The draw entries are 28-byte records in the table D_00226120,
 *   whose counter D_001E5484 restarts when the frame number D_001E3338 grows.
 *   The effect that uses the two colors is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x075DD8; one complete USA placement
 */

/* LEVEL_05.REL:0x075DD8 */
typedef struct {
    char pad00[0x68];
    unsigned int color;
} Drawable;

typedef struct {
    Drawable *object;
    unsigned char mode;
    char pad05[3];
    int extra;
} Target;

typedef struct {
    char pad00[8];
    unsigned int first;
    unsigned int second;
    char pad10[0xC];
    float spin;
    float in_rate;
    float swap_rate;
    float out_rate;
} Flash;

typedef struct {
    float step;
    float time;
    float angle;
    unsigned char phase;
} State;

typedef struct {
    Target target;
    Flash *flash;
    State *state;
    unsigned int first;
    unsigned int second;
} Draw;

extern unsigned int D_001E3338;
extern unsigned int D_001E5488;
extern int D_001E5484;
extern Draw D_00226120[];

extern float fmodf(float x, float y);
extern void func_076E98(void *camera, Draw *draw);
extern void func_096B38(void (*callback)(void *, Draw *), Draw *draw, unsigned int flags, unsigned int slot);

static __inline__ const float *Min(const float *a, const float *b)
{
    if (*b < *a)
        return b;
    return a;
}

static __inline__ void Advance(State *state, float rate)
{
    float one = 1.0f;

    state->time += rate * state->step;
    state->time = *Min(&one, &state->time);
}

static __inline__ unsigned int Fade(unsigned int color, float time)
{
    int alpha = color >> 24;

    return (color & 0xFFFFFF) | ((int)(alpha * time) << 24);
}

static __inline__ unsigned int FadeOut(unsigned int color, float time)
{
    int alpha = color >> 24;

    return (color & 0xFFFFFF) | (((int)(-alpha * time) + alpha) << 24);
}

static __inline__ void SetAlpha(Drawable *object, unsigned int alpha)
{
    object->color = (object->color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ float Wrap(float angle)
{
    angle = fmodf(angle, 6.2831854820251465f);
    if (angle < 0.0f)
        angle += 6.2831854820251465f;
    return angle;
}

static __inline__ void WrapAngle(float *angle)
{
    *angle = Wrap(*angle);
}

void func_075DD8(Target *target, Flash *flash, State *state)
{
    unsigned int first;
    unsigned int second;
    Draw *draw;

    if (D_001E5488 < D_001E3338) {
        D_001E5488 = D_001E3338;
        D_001E5484 = 0;
    }
    first = flash->first;
    second = flash->second;
    if (state->phase == 0) {
        Advance(state, flash->in_rate);
        first = Fade(flash->first, state->time);
        second = Fade(flash->second, state->time);
        if (target->mode == 0)
            SetAlpha(target->object, 0);
        else if (target->mode == 1)
            SetAlpha(target->object, 255);
        if (state->time == 1.0f) {
            state->time = 0.0f;
            state->phase = 1;
        }
    } else if (state->phase == 1) {
        int alpha;

        Advance(state, flash->swap_rate);
        alpha = 255;
        if (target->mode == 0)
            alpha = (int)(state->time * alpha);
        else if (target->mode == 1)
            alpha = (int)(state->time * -255.0f) + 255;
        SetAlpha(target->object, alpha);
        if (state->time == 1.0f) {
            state->time = 0.0f;
            state->phase = 2;
        }
    } else if (state->phase == 2) {
        Advance(state, flash->out_rate);
        first = FadeOut(flash->first, state->time);
        second = FadeOut(flash->second, state->time);
        if (target->mode == 0)
            SetAlpha(target->object, 255);
        else if (target->mode == 1)
            SetAlpha(target->object, 0);
        if (state->time == 1.0f)
            state->phase = 3;
    }
    state->angle += flash->spin * state->step;
    WrapAngle(&state->angle);
    draw = &D_00226120[D_001E5484];
    draw->first = first;
    draw->second = second;
    draw->target = *target;
    draw->flash = flash;
    draw->state = state;
    func_096B38(func_076E98, draw, 0, 0);
    D_001E5484++;
}
