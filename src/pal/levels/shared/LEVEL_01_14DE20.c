/* RAC5 role
 * Symbol: func_14DE20
 * Name: AdvanceEffectRotation
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Advances the looping phase by about 0.24, the angle by one radian and the
 *   spin by two.
 * Evidence: func_14DDA0 passes the effect owner. Only the angle wraps with fmodf over a
 *   full turn. The spin units are unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x14F128
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float fmodf(float x, float y);

static __inline__ float Wrap(float a)
{
    a = fmodf(a, 6.2831854820251465f);
    if (a < 0.0f) {
        a = a + 6.2831854820251465f;
    }
    return a;
}

typedef struct {
    char pad00[0x98];
    float angle;
    float spin;
    float phase;
} Fx;

typedef struct {
    char pad00[0x58];
    Fx *fx;
} Obj;

void func_14DE20(Obj *o)
{
    Fx *fx = o->fx;

    fx->phase += (0.20000001788139343f * STEP);
    if (fx->phase < 0.0f) {
        fx->phase += 1.0f;
    } else if (fx->phase > 1.0f) {
        fx->phase -= 1.0f;
    }
    fx->angle = Wrap(fx->angle + 1.0f);
    fx->spin += 2.0f;
}
